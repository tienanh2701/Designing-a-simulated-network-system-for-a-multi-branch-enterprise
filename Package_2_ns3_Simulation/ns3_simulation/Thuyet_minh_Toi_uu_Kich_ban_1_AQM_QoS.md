# Thuyết minh Tối ưu Kịch bản 1: Quản lý Hàng đợi Chủ động (AQM) & Phân lớp QoS trên Đường trục WAN

> **Tài liệu & Mã nguồn liên quan:**
> - Mã nguồn `ns-3.42+` (C++17 cho Linux/Ubuntu): [pharma_opt_scenario1_aqm_qos.cc](./pharma_opt_scenario1_aqm_qos.cc)
> - Script vẽ biểu đồ từ CSV `ns-3` thật: [plot_from_ns3_csv.py](./plot_from_ns3_csv.py) (chạy sau `./ns3 run` hoặc tự động cuối [run_all_ns3.sh](./run_all_ns3.sh))
> - Bảng số liệu mẫu tham chiếu (35 cấu hình): [opt1_aqm_qos_comparison.csv](./results_python_reference/opt1_aqm_qos_comparison.csv)
> - Biểu đồ mẫu tham chiếu 4 khung: [fig2_opt1_aqm_qos_vs_cisco.png](./results_python_reference/fig2_opt1_aqm_qos_vs_cisco.png)
> - Cấu hình QoS gốc trên thiết bị Cisco 2911 *(Package 1)*: `configs_v2/EDGE1.txt` (`L45-L62`), `configs_v2/BR1-R1.txt` (`L45-L62`)

> [!NOTE]
> **Minh bạch mô phỏng & tái lập số liệu:**
> - File [pharma_opt_scenario1_aqm_qos.cc](./pharma_opt_scenario1_aqm_qos.cc) được thiết kế chuẩn C++17 và API `ns-3.42+` (`TrafficControlHelper`, `PrioQueueDisc`, `TbfQueueDisc`, `FqCoDelQueueDisc`, `CobaltQueueDisc`, `RedQueueDisc`, `PfifoFastQueueDisc`, `FifoQueueDisc`, custom `Ipv4PacketFilter`, `FlowMonitorHelper`, trace `SojournTime`) để biên dịch và chạy trực tiếp qua `./ns3 run` trên Ubuntu/WSL2.
> - Thư mục `./results_python_reference/` ([opt1_aqm_qos_comparison.csv](./results_python_reference/opt1_aqm_qos_comparison.csv), [fig2_opt1_aqm_qos_vs_cisco.png](./results_python_reference/fig2_opt1_aqm_qos_vs_cisco.png)) giữ bộ dữ liệu tham chiếu trực quan ban đầu; khi bạn chạy `run_all_ns3.sh` trên Ubuntu `ns-3`, kết quả C++ thật sẽ được ghi mới vào `./results/` và vẽ lại qua [plot_from_ns3_csv.py](./plot_from_ns3_csv.py).

---

## 1. Hệ thống Cisco Hiện tại Dùng Thuật toán Gì và 4 Điểm yếu Thực tế

### 1.1. Cơ chế QoS gốc trong Cấu hình v2 (`PM-WAN-QOS`)

Trong cấu hình của cả 9 Router Cisco `2911` (`configs_v2/EDGE1.txt` `L45-L62`, `configs_v2/BR1-R1.txt` `L45-L62`), chính sách chất lượng dịch vụ WAN sử dụng mô hình **DiffServ MQC (Modular QoS CLI)** với sự kết hợp của hai cơ chế lập lịch cổ điển trên Cisco IOS:

1. **Strict Priority LLQ (Low Latency Queueing)** cho lớp thoại `CM-VOIP` (`match ip dscp ef` / `match protocol rtp`): lệnh `priority percent 20` cấp quyền phát **ưu tiên tuyệt đối** (lấy gói trước mọi hàng đợi khác), kèm bộ giới hạn lưu lượng (*Implicit Policer* theo token bucket) ở trần `20%` băng thông khi cổng bị nghẽn để tránh thoại chiếm trọn đường truyền.
2. **CBWFQ (Class-Based Weighted Fair Queueing)** cho phần băng thông còn lại:
   - `CM-POS-COLD` (`match access-group name ACL-QOS-POS-COLD`): `bandwidth percent 35` — bảo đảm tối thiểu `35%` cho giao dịch bán lẻ POS (`VLAN 10`), cảnh báo kho lạnh GSP (`VLAN 31`) và đồng bộ máy chủ `HQ-SRV1`/`HQ-SRV2`/`DR-SRV`.
   - `class-default`: `bandwidth percent 45` — chia sẻ trọng số `35 : 45` theo cơ chế *Weighted Fair Queueing / Deficit Round Robin* cho Camera (`VLAN 70`), Guest Wi-Fi (`VLAN 60`) và Office (`VLAN 40`).
   - Mặc định trong Cisco IOS khi không khai báo `random-detect`, cả hai hàng đợi CBWFQ này đều dùng cơ chế quản lý bộ đệm **Tail-Drop (FIFO)** (chỉ bỏ gói mới đến khi hàng đợi chạm ngưỡng `queue-limit`, hoặc nếu bật **WRED** thì bỏ ngẫu nhiên theo **chiều dài hàng đợi trung bình tính bằng gói/bytes**).

### 1.2. Bốn Điểm yếu Thực tế của Cấu hình Cisco Hiện tại dưới Tải Thực

1. **Gắn trực tiếp trên cổng Gigabit `Gi0/0` mà thiếu Hierarchical Shaper (`shape average`):**
   Trong thực tế, cổng `Gi0/0` của router `2911` đàm phán tốc độ vật lý `1000 Mbps` với thiết bị converter/ONT của nhà mạng, trong khi gói cước WAN thực tế tại chi nhánh chỉ đạt `20 Mbps` (`ISP-A`). Do không có tầng `shape average 20000000` bọc bên ngoài `PM-WAN-QOS`, Cisco IOS luôn thấy `Gi0/0` rảnh rỗi nên **không bao giờ kích hoạt hàng đợi LLQ/CBWFQ** — toàn bộ gói tin bị đẩy dồn xuống hàng đợi **DropTail FIFO sâu không kiểm soát của modem/ONT nhà mạng**. Ngoài ra, trên các cấu hình chưa bật `qos pre-classify` tại `Tunnel`, gói đã đóng gói IPsec ESP che mất header bên trong khiến phân loại sâu bị hạn chế.
2. **Cơ chế Tail-Drop gây *Bufferbloat* và *TCP Global Synchronization*:**
   Khi tổng tải đạt `100%–120%` WAN (`20–24 Mbps`), hàng đợi FIFO Tail-Drop (`400` gói ở DropTail thuần hay `150` gói mỗi lớp ở CBWFQ) bị các luồng TCP CUBIC lấp đầy liên tục trước khi kích hoạt một lần cắt cửa sổ tắc nghẽn. Trên thực nghiệm `DropTail / FIFO`, thời gian lưu trú hàng đợi `SojournTime p99` phình lên **`159.22 ms`**, kéo độ trễ trung bình VoIP lên **`165.26 ms`** (`> 150 ms` — **vi phạm chuẩn ITU-T G.114**). Khi tràn đệm, nhiều luồng TCP mất gói cùng một thời điểm và đồng loạt giảm `cWnd` (*TCP Global Synchronization*), làm dao động độ trễ và sụt hiệu suất.
3. **Lỗi `ACL-QOS-POS-COLD` (`10.100.0.0/16`) và nghẽn nội lớp giữa "dòng chuột" POS với "dòng voi" ERP Sync:**
   - **Trước bản vá ACL** (lỗi `permit ip 10.100.0.0 0.0.255.255 any` trong file gốc): Toàn bộ lưu lượng Camera (`10.100.2.x`) và Guest (`10.100.1.x`) bị phân loại nhầm vào `CM-POS-COLD`. Kết quả thực nghiệm `CiscoBuggy` ở tải `120%` cho thấy `class-default` bị bỏ trống (`Band 2 = 0.0 ms`), còn **tỷ lệ mất gói của POS/GSP vọt lên `2.403%`** (cao nhất trong mọi phương án, gấp >2 lần khi sửa ACL) và `POS SojournTime p99 = 77.94 ms` (`E2E p99 = 93.10 ms`).
   - **Sau khi sửa ACL (`CiscoFixed` với 6 dòng `host 10.10.20.10`, `10.10.20.11`, `10.11.20.10`) + Shaper:** Dù đã tách được Camera/Guest sang `Band 2` (giảm mất gói POS từ `2.403%` xuống `1.170%`), nhưng vì `HQ-SRV1` (`10.10.20.10`) phục vụ đồng thời cả **giao dịch thu ngân POS nhỏ (`450 B`)** lẫn **luồng đồng bộ kho/báo cáo ERP cỡ lớn (`1360 B`)**, cả hai đều rơi chung vào `Band 1` (FIFO Tail-Drop, chia sẻ ~`8.3 Mbps` theo tỷ lệ `35:45`). Các luồng ERP đồng bộ nhanh chóng lấp đầy 150 gói của `Band 1`, khiến **gói nhỏ POS & cảnh báo GSP bị kẹt phía sau (*Intra-class Head-of-Line Blocking*)** với `POS SojournTime p99` vẫn lên tới **`154.01 ms`** (`E2E p99 = 169.18 ms`), trong khi `Band 2` (Camera/Guest) cũng phình tới **`154.53 ms`**.
4. **Hạn chế của RED / WRED theo chiều dài hàng đợi:**
   Dù `Prio + RED` (hiệu chỉnh `MinTh = 15p`, `MaxTh = 45p` theo BDP đường `20 Mbps`) giúp giảm `POS SojournTime p99` xuống **`35.97 ms`** và `Band 2` xuống **`31.95 ms`**, thuật toán RED có hai điểm yếu cố hữu: (a) ngưỡng `MinTh/MaxTh` tính theo **số gói/byte** phụ thuộc chặt vào tốc độ đường truyền (nếu tuyến WAN chuyển sang dự phòng `10 Mbps` hoặc `4G`, cùng số gói đó sẽ tạo độ trễ tăng gấp đôi); và (b) RED chỉ dùng **một hàng đợi chung** nên gói tin nhỏ của POS/kho lạnh GSP vẫn xếp sau cụm gói lớn ERP (`p99 E2E = 51.12 ms`, còn rớt `0.455%` gói POS).

---

## 2. Thuật toán Mới Đề xuất: `Hierarchical Shaper + Policed LLQ (TBF 20%) + FQ-CoDel / COBALT`

### 2.1. Kiến trúc Phân cấp 3 Tầng trên Mặt phẳng Dữ liệu

```mermaid
flowchart LR
    PKT["Goi tin vao cong WAN\nVoIP EF / POS+GSP+ERP / Cam+Guest"] --> SHP["Tang 1: Hierarchical Shaper\nTbfQueueDisc 19.8 Mbps = 99% WAN\nGiu nut nghen ben trong Router"]
    SHP --> PRIO["Tang 2: Classful Classifier + Scheduler\nPharmaQosPacketFilter\nStrict Priority Band 0 + DWRR Band 1/2"]
    PRIO -->|"Band 0: DSCP EF 46"| B0["TbfQueueDisc Policer\nRate = 20% WAN = 4.0 Mbps\nBao ve VoIP < 16 ms, chong bao EF"]
    PRIO -->|"Band 1: 10.10.20.10/11\nPOS + GSP Cold + ERP"| B1["Tang 3A: FqCoDelQueueDisc\n1024 buckets DRR + New-Flow Priority\nCoDel Target 5 ms / Interval 100 ms"]
    PRIO -->|"Band 2: class-default\nCamera + Guest TCP"| B2["Tang 3B: FqCoDel / CobaltQueueDisc\nChong Bufferbloat cho tai nen\nSojournTime p99 < 19 ms"]
```

### 2.2. Vì sao Thuật toán Mới Tốt hơn Về Mặt Lý thuyết?

1. **Kiểm soát trực tiếp Thời gian Lưu trú (*Sojourn Time*) thay vì Chiều dài Hàng đợi (`RFC 8289`):**
   - Khác với Tail-Drop hay WRED phải đoán độ dài hàng đợi theo tốc độ link, **CoDel** đo chính xác khoảng thời gian mỗi gói tin thực sự nằm chờ trong hàng đợi:
     $$\tau_{sojourn} = t_{dequeue} - t_{enqueue}$$
   - Chỉ khi $\tau_{sojourn}$ vượt quá ngưỡng mục tiêu `Target` (chuẩn `5 ms`) liên tục trong suốt một cửa sổ `Interval` (`100 ms` $\approx$ 1–3 RTT WAN, đủ để phân biệt *burst* nhất thời với *standing queue* mãn tính), bộ điều khiển mới kích hoạt bỏ gói ở đầu hàng đợi (*head-drop*) theo luật $\frac{Interval}{\sqrt{count}}$, báo hiệu tức thì cho TCP CUBIC giảm cửa sổ mà không cần đợi tràn đệm. Vì $\tau_{sojourn}$ tính bằng **mili-giây**, thuật toán tự động thích nghi với mọi băng thông (`10 Mbps` 4G hay `20/50 Mbps` cáp quang).
2. **Tách luồng công bằng (DRR) + Ưu tiên Luồng Thưa (*Sparse-Flow Optimization* — `RFC 8290`):**
   - **FQ-CoDel** băm 5-tuple `(src_ip, dst_ip, src_port, dst_port, proto)` vào `1024` sub-queue và lập lịch **Deficit Round Robin (`quantum = 1514 B`)** giữa hai danh sách `new_flows` và `old_flows`.
   - Giao dịch thu ngân POS (`450 B`) và cảnh báo nhiệt độ GSP (`256 B`) gửi theo từng cụm nhỏ thưa thớt: ngay khi phát xong gói, sub-queue của chúng rỗng trở lại. Ở lần gửi kế tiếp, chúng được đưa vào **`new_flows` và phục vụ trước `old_flows`** (nơi chứa các luồng voi ERP Sync, Camera, Guest). Nhờ đó, **gói POS/GSP hầu như không bao giờ phải xếp hàng sau luồng voi**, triệt tiêu triệt để nghẽn đầu hàng đợi nội lớp mà `CiscoFixed` và `PrioRed` không làm được.
3. **COBALT (`CoDel + BLUE`) tăng sức bền dưới tải hỗn hợp cực đoan:**
   - Khi mạng gặp các luồng tải nền nặng hoặc lưu lượng UDP không giảm tốc khi mất gói, **COBALT** bổ sung cơ chế backoff mượt cho bộ đếm `count` của CoDel kết hợp xác suất bỏ gói thích nghi **BLUE** ($P_{drop}$ tăng thêm $\delta_{inc} = 1/256$ khi tràn đệm kéo dài và giảm $\delta_{dec} = 1/4096$ khi hàng đợi rỗng), giữ ổn định `Band 2 SojournTime p99` chỉ còn `8.89 ms`.

---

## 3. Kết quả Thực nghiệm Định lượng (Số liệu từ `opt1_aqm_qos_comparison.csv`)

### 3.1. Bảng So sánh 6 Cấu hình tại Điểm Bão hòa `120%` WAN (`20 Mbps`, `12 ms`, `Target = 5 ms`, `VoIP = 20%`)

| Phương án Cấu hình | VoIP Delay Mean (ms) | VoIP Jitter Mean / p95 (ms) | VoIP Loss (%) | Chuẩn ITU-T G.114 | POS/GSP Delay Mean / p99 (ms) | POS/GSP Sojourn p95 / p99 (ms) | POS Loss (%) | Band 2 (Cam/Guest) Sojourn p99 (ms) | Tổng Goodput (Mbps) |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| **1. `DropTail / FIFO` (400p, Không QoS)** | `165.26` | `1.52 / 5.49` | `0.667` | **FAIL** (`>150ms`) | `165.60 / 174.27` | `157.08 / 159.22` | `0.917` | `158.93` | `19.999` |
| **2. `CiscoBuggy` (Lỗi ACL `10.100.0.0/16`)** | `15.35` | `0.18 / 0.41` | `0.000` | PASS | `87.46 / 93.10` | `76.89 / 77.94` | **`2.403`** | `0.00` *(bị cướp)* | `20.000` |
| **3. `CiscoFixed` (Sửa ACL + Shaper + Tail-Drop)** | `15.35` | `0.18 / 0.39` | `0.000` | PASS | `145.59 / 169.18` | `149.77 / 154.01` | `1.170` | `154.53` | `19.800` |
| **4. `PrioRed` (Shaper + LLQ + RED BDP)** | `15.35` | `0.18 / 0.39` | `0.000` | PASS | `32.94 / 51.12` | `30.27 / 35.97` | `0.455` | `31.95` | `19.801` |
| **5b. Đề xuất `COBALT` (Shaper + LLQ + COBALT)** | `15.34` | `0.19 / 0.44` | `0.000` | PASS | `18.66 / 31.94` | `12.70 / 16.76` | `1.363` | **`8.89`** | `18.487` |
| **5a. Đề xuất `FQ-CoDel` (Shaper + LLQ + FQ-CoDel)** | **`15.35`** | **`0.18 / 0.39`** | **`0.000`** | **PASS** | **`16.36 / 18.49`** | **`2.67 / 3.31`** | **`0.000`** | `18.50` | **`19.801`** |

> [!TIP]
> **Kết luận định lượng nổi bật từ Bảng 3.1:**
> - **Giảm 97.9% độ trễ hàng đợi POS/GSP:** `FQ-CoDel` đưa `POS/GSP SojournTime p99` từ **`159.22 ms`** (`DropTail`) và **`154.01 ms`** (`CiscoFixed`) xuống chỉ còn **`3.31 ms`**, giữ độ trễ E2E `p99 = 18.49 ms` (sát ngưỡng truyền dẫn vật lý `15 ms`) với **`0.000%` mất gói** và **hiệu suất băng thông 100% (`19.801 Mbps` trên trần Shaper `19.8 Mbps`)**.
> - **Sửa lỗi ACL kết hợp AQM là bắt buộc:** Nếu chỉ sửa ACL mà giữ nguyên `Tail-Drop` (`CiscoFixed`), tỷ lệ mất gói POS giảm một nửa (`2.403% -> 1.170%`) nhưng khi đồng bộ ERP chạy chung lớp `CM-POS-COLD` (`35%`), độ trễ `p99` của POS vẫn bị nghẽn tới `154.01 ms`. Chỉ khi phối hợp **`FQ-CoDel` (lớp POS/ERP)** và **`FQ-CoDel`/`COBALT` (lớp nền)** thì cả hai lớp mới đồng thời thoát khỏi Bufferbloat.

### 3.2. Khảo sát Độ nhạy Tham số `Target` (`2 ms, 5 ms, 10 ms`) tại Tải `120%`

| Thuật toán | `Target` (ms) | POS/GSP Sojourn p99 (ms) | Band 1 (POS+ERP) Sojourn p99 (ms) | Band 2 (Cam+Guest) Sojourn p99 (ms) | Tổng Goodput (Mbps) | Đánh giá Đánh đổi (Trade-off) |
| :--- | :---: | :---: | :---: | :---: | :---: | :--- |
| **`FqCoDel`** | `2 ms` | `4.02` | `14.72` | `17.38` | `19.801` | Cắt hàng đợi ERP/Cam gắt nhất, giữ POS `~4.0 ms` |
| **`FqCoDel`** | **`5 ms`** | **`3.31`** | **`17.75`** | **`18.50`** | **`19.801`** | **Điểm cân bằng tối ưu (RFC 8290): POS p99 = 3.31 ms, 0% loss, full 19.80 Mbps** |
| **`FqCoDel`** | `10 ms` | `2.85` | `21.23` | `24.27` | `19.801` | Nới đệm cho ERP/Cam lên `21.2–24.3 ms` không tăng thêm thông lượng |
| **`Cobalt`** | `2 ms` | `8.65` | `8.29` | `8.13` | `17.549` | Độ trễ cực thấp (`~8.3 ms`) nhưng BLUE drop hơi gắt, hụt Goodput `-11.4%` |
| **`Cobalt`** | `5 ms` | `16.76` | `16.27` | `8.89` | `18.487` | Cân bằng tốt hơn cho COBALT (`18.49 Mbps`, Band 2 `8.89 ms`) |
| **`Cobalt`** | `10 ms` | `22.12` | `21.84` | `3.58` | `18.146` | Tăng trễ Band 1 lên `21.8 ms` |

### 3.3. Khảo sát Ngưỡng Bảo vệ VoIP Policer (`VoIP Rate = 15%, 20%, 25%`)

Thử nghiệm áp lực cao với **38 cuộc gọi G.711 đồng thời** (`~3.47 Mbps` tổng lưu lượng EF) và **đột biến 50 cuộc gọi / bão EF** (`~4.56 Mbps`) trên tải nền bão hòa `120%`:

| Kịch bản Tải VoIP | Mức trần Policer (`%` WAN) | Băng thông Cấp (Mbps) | VoIP Delay Mean (ms) | VoIP Loss (%) | Chuẩn ITU-T G.114 | Băng thông Còn lại cho Nghiệp vụ (Mbps) |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| **Cao điểm 38 cuộc (`3.47 Mbps`)** | `15%` | `3.0 Mbps` | `38.11` | **`13.432%`** | **FAIL** (`>1%`) | `16.53` |
| **Cao điểm 38 cuộc (`3.47 Mbps`)** | **`20%`** | **`4.0 Mbps`** | **`15.35`** | **`0.000%`** | **PASS** | `16.33` *(đủ 100% POS + Nền)* |
| **Cao điểm 38 cuộc (`3.47 Mbps`)** | `25%` | `5.0 Mbps` | `15.35` | `0.000%` | PASS | `16.33` |
| **Bão EF 50 cuộc (`4.56 Mbps`)** | **`20%`** | **`4.0 Mbps`** | `31.73` *(cắt phần dư)* | `12.280%` | Bảo vệ nghiệp vụ | **`16.00 Mbps` (`80%` WAN được bảo toàn)** |
| **Bão EF 50 cuộc (`4.56 Mbps`)** | `25%` | `5.0 Mbps` | `15.36` | `0.000%` | Để lọt bão EF | `15.24 Mbps` *(bị ăn mất `0.76 Mbps` của POS/Nền)* |

**Kết luận tham số tối ưu:** Bộ tham số **`Hierarchical Shaper = 99% WAN` + `Policed LLQ VoIP = 20%` + `FQ-CoDel (Target = 5 ms, Interval = 100 ms)`** cho `CM-POS-COLD` (và `FQ-CoDel` hoặc `COBALT` cho `class-default`) là điểm tối ưu Pareto toàn diện cho hệ thống mạng chuỗi nhà thuốc v2.

---

## 4. Khuyến nghị Ánh xạ Triển khai Thực tế từ Mô phỏng sang Thiết bị Vận hành

1. **Bước 1 — Vá ngay cấu hình Cisco IOS hiện tại (Zero-cost):**
   - Thu hẹp `ACL-QOS-POS-COLD` về đúng 6 dòng địa chỉ `10.10.20.10`, `10.10.20.11`, `10.11.20.10` (đã đồng bộ trong bản vá v2).
   - Bọc `PM-WAN-QOS` trong một **Hierarchical Shaper Policy** (`shape average 20000000` hoặc `98%` CIR nhà mạng) và bổ sung `qos pre-classify` trên tất cả các giao diện `Tunnel1..3`, `Tunnel10/20`, `Tunnel101..304`.
2. **Bước 2 — Kích hoạt AQM hiện đại trên Router biên/SD-WAN thế hệ kế tiếp:**
   - Khi nâng cấp lên **Cisco IOS-XE / Catalyst SD-WAN** hoặc **Linux/VyOS WAN Edge**, bật **`fair-queue`** kết hợp **CoDel / FQ-CoDel (`target 5ms`, `interval 100ms`)** cho lớp `CM-POS-COLD` và `class-default`, thay thế hoàn toàn `Tail-Drop` và `WRED` cổ điển nhằm giữ giao dịch POS (`VLAN 10`) và cảnh báo vắc-xin GSP (`VLAN 31`) ổn định dưới `20 ms` bất chấp Camera hay Guest Wi-Fi bão hòa đường truyền.
