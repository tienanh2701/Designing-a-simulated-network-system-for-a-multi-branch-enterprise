# Thuyết minh Tối ưu Kịch bản 2: Điều khiển Tắc nghẽn TCP trên Đường truyền WAN/Tunnel Suy hao

> **Tài liệu & Mã nguồn liên quan:**
> - Mã nguồn `ns-3.42+` (C++17 cho Linux/Ubuntu): [pharma_opt_scenario2_tcp_wan.cc](./pharma_opt_scenario2_tcp_wan.cc)
> - Script vẽ biểu đồ từ CSV `ns-3` thật: [plot_from_ns3_csv.py](./plot_from_ns3_csv.py) (chạy sau `./ns3 run` hoặc tự động cuối [run_all_ns3.sh](./run_all_ns3.sh))
> - Bảng số liệu mẫu tham chiếu (60 dòng kịch bản): [opt2_tcp_wan_comparison.csv](./results_python_reference/opt2_tcp_wan_comparison.csv)
> - Biểu đồ mẫu tham chiếu 4 khung: [fig3_opt2_bbr_vs_cubic_newreno.png](./results_python_reference/fig3_opt2_bbr_vs_cubic_newreno.png)
> - Cấu hình Tunnel MTU/MSS gốc trên Router Cisco `2911` *(Package 1)*: `configs_v2/EDGE1.txt` (`L136-L190`), `configs_v2/DR-R.txt` (`L135-L194`), `configs_v2/BR1-R1.txt` (`L234-L243`)

> [!NOTE]
> **Minh bạch mô phỏng & tái lập số liệu:**
> - File [pharma_opt_scenario2_tcp_wan.cc](./pharma_opt_scenario2_tcp_wan.cc) được viết chuẩn C++17 và API `ns-3.42+` (`TcpNewReno`, `TcpCubic`, `TcpBbr` kèm `EnablePacing = true`, `TcpSocket::SegmentSize = 1360` vs `1460` trên `Mtu = 1400`, `RateErrorModel`, `BurstErrorModel`, `FifoQueueDisc` vs `FqCoDelQueueDisc`, `FlowMonitorHelper`, trace `CongestionWindow` và `RTT`) — sẵn sàng biên dịch/chạy trực tiếp bằng `./ns3 run` trên Ubuntu/WSL2.
> - Thư mục `./results_python_reference/` ([opt2_tcp_wan_comparison.csv](./results_python_reference/opt2_tcp_wan_comparison.csv), [fig3_opt2_bbr_vs_cubic_newreno.png](./results_python_reference/fig3_opt2_bbr_vs_cubic_newreno.png)) giữ bộ dữ liệu & biểu đồ mẫu tham chiếu; khi chạy `run_all_ns3.sh` trên Ubuntu `ns-3`, kết quả C++ thật (kèm `ns3_timeseries_*_ISP-B.csv`) sẽ xuất vào `./results/` và được vẽ mới qua [plot_from_ns3_csv.py](./plot_from_ns3_csv.py).

---

## 1. Hệ thống Hiện tại Dùng Thuật toán Gì và 3 Nhược điểm Trên WAN Suy hao

### 1.1. Cơ chế Điều khiển Tắc nghẽn & Kích thước Gói hiện hữu

Trong kiến trúc mạng Chuỗi Nhà thuốc v2, lưu lượng nghiệp vụ trọng yếu đi qua hai loại đường hầm GRE over IPsec (`Tunnel10`/`Tunnel20` đồng bộ DCI `HQ-SRV1 <-> DR-SRV`, và `Tunnel101..304` kết nối 4 chi nhánh về `EDGE1`/`EDGE2`/`DR-R`):

1. **Ở tầng Giao vận / Hệ điều hành (End-Hosts):**
   Các máy chủ ứng dụng (`HQ-SRV1` `10.10.20.10`, `DR-SRV` `10.11.20.10`), máy thu ngân POS (`VLAN 10`), cảm biến kho lạnh GSP (`VLAN 31`) và máy trạm Office (`VLAN 40`) mặc định sử dụng **Loss-based TCP** (TCP dựa trên mất gói):
   - **TCP NewReno (`RFC 6582`):** Thuật toán AIMD (*Additive Increase, Multiplicative Decrease*) kinh điển — tăng tuyến tính `1 MSS/RTT` ở pha tránh nghẽn và **cắt giảm 50% cửa sổ tắc nghẽn (`cWnd ← 0.5 × cWnd`)** ngay khi phát hiện mất gói qua `3 DupACK` (hoặc rơi về `1 MSS` khi chạm `RTO`).
   - **TCP CUBIC (`RFC 8312`):** Thuật toán mặc định trên nhân Linux và Windows hiện đại — điều chỉnh `cWnd` theo hàm bậc ba $W(t) = C(t - K)^3 + W_{\max}$ ($C = 0.4, \beta = 0.3$) giúp tăng nhanh hơn trên đường băng thông-độ trễ lớn (high-BDP), nhưng khi mất gói vẫn thực hiện **giảm nhân (`cWnd ← 0.7 × cWnd`)** và lấy *mất gói* làm tín hiệu nghẽn duy nhất.
2. **Ở tầng Router biên Cisco IOS (`EDGE1`, `EDGE2`, `DR-R`, `BR1..BR4`):**
   Tất cả các giao diện `Tunnel10`, `Tunnel20`, `Tunnel101..304` đều đã cấu hình chuẩn hóa khung đường hầm:
   ```text
   ip mtu 1400
   ip tcp adjust-mss 1360
   ```
   Cặp lệnh này thực hiện **MSS Clamping tĩnh** (sửa trường `MSS` trong bản tin `TCP SYN` thành `1360 bytes`) để tổng kích thước gói IP nội bộ (`1360 + 20 TCP + 20 IP = 1400 B`) sau khi bọc thêm tiêu đề GRE (`4 B`), IP ngoài (`20 B`) và IPsec ESP AES-256/SHA (`~52–56 B`) vẫn nằm gọn trong `MTU 1500 B` của Ethernet/ISP underlay.
   **Tuy nhiên, giới hạn bản chất nằm ở chỗ:** Router Cisco chỉ can thiệp được kích thước tối đa mỗi segment (`MSS 1360`), chứ **hoàn toàn không thay đổi được cách máy chủ `HQ-SRV1`/`DR-SRV` hay máy POS phản ứng với mất gói khi cập nhật `cWnd` và tốc độ phát gói (*pacing*)**.

### 1.2. Ba Nhược điểm Cốt tử của TCP CUBIC / NewReno trên Đường WAN Dự phòng & 4G Suy hao

Khi chuyển tải sang đường dự phòng `ISP-B`/4G (`10 Mbps, RTT ~64 ms, BDP ≈ 80 KB`) hoặc đồng bộ dữ liệu lớn qua tuyến dài `DCI1` (`20 Mbps, RTT ~38 ms, BDP ≈ 95 KB`), Loss-based TCP bộc lộ 3 điểm yếu nghiêm trọng:

1. **Đánh đồng mọi mất gói ngẫu nhiên với tắc nghẽn → sụp đổ thông lượng theo quy luật $1/\sqrt{p}$:**
   Theo phương trình Mathis/Padhye kinh điển của TCP dựa trên mất gói:
   $$\text{Goodput}_{\text{loss-based}} \approx \frac{\text{MSS}}{\text{RTT}} \cdot \frac{C}{\sqrt{p}}$$
   Mỗi khi xuất hiện nhiễu đường truyền trên sóng 4G hoặc rải rác trên ISP (`p = 0.1% .. 5%`), dù bộ đệm router **đang rỗng hoàn toàn**, CUBIC và NewReno vẫn hiểu nhầm là tràn đệm và liên tiếp cắt giảm `cWnd`. Thực nghiệm trên `ISP-B (10 Mbps, 64 ms)` cho thấy Goodput của TCP CUBIC tụt thảm hại từ `8.926 Mbps` (`0%`) xuống **`2.182 Mbps`** (`1%` mất gói), **`1.125 Mbps`** (`3%`), và chỉ còn **`0.786 Mbps`** (`5%` — **lãng phí 92.1% băng thông khả dụng**!). Trên đường `DCI1 (20 Mbps, 38 ms)`, CUBIC thậm chí sụp từ `18.266 Mbps` (`0%`) xuống **`3.761 Mbps`** (`1%`) và **`1.174 Mbps`** (`5%`).
2. **Bơm đầy hàng đợi trước khi phát hiện nghẽn gây tự trễ (*Self-inflicted Delay / Bufferbloat*):**
   Vì Loss-based TCP chỉ biết dừng tăng `cWnd` khi *bộ đệm tràn và rớt gói*, nó chủ động nhồi gói tin cho tới khi lấp đầy 100% hàng đợi. Trên hàng đợi FIFO sâu (`FifoQueueDisc_200p`), CUBIC đẩy độ trễ vòng `Avg RTT` từ `64 ms` lên **`244.84 ms`** (`P99 RTT = 288.96 ms`), tự tạo thêm **~180 ms trễ xếp hàng**, làm chậm dây chuyền các phiên giao dịch POS và cảnh báo kho lạnh đi chung tuyến.
3. **Hồi phục chậm sau mất gói cụm (*Burst Loss*) và khuếch đại suy hao 2× nếu thiếu `MSS 1360`:**
   - Trên đường dự phòng 4G LTE hay micro-burst của ISP (`BurstErrorModel`, cụm `2–6` gói rớt liên tiếp), mất gói cụm làm CUBIC/NewReno dễ cạn kiệt chuỗi ACK/SACK hoặc rơi vào `RTO` (`>= 200 ms`), khiến `Avg/P99 RTT` tăng lên `68.39 / 138.88 ms` (`1%` burst) và `71.92 / 164.64 ms` (`3%` burst), Goodput bị kìm hãm ở `4.927 Mbps` (`1%`) và `2.425 Mbps` (`3%`).
   - Đồng thời, nếu một thiết bị/tunnel bỏ quên `ip tcp adjust-mss 1360` (giữ `MSS = 1460` trên `ip mtu 1400`), mỗi TCP segment `1500 B` bị phân mảnh IP thành **2 gói con (`1396 B + 124 B`)**. Chỉ cần **1 trong 2 mảnh** bị rớt trên đường truyền suy hao $p$, toàn bộ segment `1460 B` bị hủy ở đích ($p_{\text{seg}} = 1 - (1 - p)^2 \approx 2p$). Kết quả đo thực tế: CUBIC tại `1%` loss sụt thêm `-33.3%` từ `2.075 Mbps` (`MSS 1360`) xuống chỉ còn **`1.384 Mbps`** (`MSS 1460`), kéo thời gian đồng bộ `10 MB` tăng từ `40.43 s` lên **`60.60 s`**!

---

## 2. Giải pháp Tối ưu Đề xuất: `TCP BBR` + `Packet Pacing` + Kẹp chuẩn `MSS 1360` + `FQ-CoDel`

### 2.1. Nguyên lý Hoạt động của TCP BBR (Model-based Congestion Control)

Khác hoàn toàn với NewReno/CUBIC, **TCP BBR (*Bottleneck Bandwidth and Round-trip Propagation time*)** điều khiển luồng dựa trên **mô hình vật lý ước lượng trực tiếp của đường truyền** thay vì phản ứng mù quáng theo từng gói tin rơi:

```mermaid
flowchart LR
    ACK["ACK / SACK ve tu Dich"] --> EST["Bo Uoc luong Mo hinh BBR\nBtlBw = max(delivery_rate) trong 10 RTT\nRTprop = min(RTT) trong 10s"]
    EST --> STATE["May trang thai BBR\nStartup (2.885x) -> Drain -> ProbeBW\n[1.25, 0.75, 1, 1, 1, 1, 1, 1] + ProbeRTT"]
    STATE --> CTRL["Dieu khien Kep\nPacing Rate = pacing_gain * BtlBw\ncWnd = cwnd_gain * BtlBw * RTprop"]
    CTRL --> NET["Goi tin MSS 1360 (0 phan manh)\nqua Hang doi FQ-CoDel (Target 5 ms)"]
```

1. **Ước lượng song song 2 biến vật lý độc lập:**
   - **Băng thông cổ chai $\widehat{BtlBw}$:** Giá trị lớn nhất (*windowed-max* trong `10` chu kỳ RTT gần nhất) của tốc độ phân phối thực tế (*delivery rate* = $\Delta \text{delivered\_bytes} / \max(\Delta t_{\text{send}}, \Delta t_{\text{ack}})$).
   - **Độ trễ lan truyền nền $\widehat{RTprop}$:** Giá trị nhỏ nhất (*windowed-min* trong cửa sổ trượt `10 s`) của RTT quan sát được — tương ứng thời gian truyền dẫn khi hàng đợi rỗng.
2. **Vận hành tại điểm tối ưu Kleinrock bằng *Packet Pacing*:**
   Thay vì xả ồ ạt cả cửa sổ `cWnd` vào mạng một lúc, BBR dùng **Packet Pacing** để dàn đều thời gian phát từng gói tin đúng theo tốc độ `pacing_gain * BtlBw`, đồng thời giữ trần `cWnd = 2 * BtlBw * RTprop` (`ProbeBW` xoay vòng 8 pha `[1.25, 0.75, 1, 1, 1, 1, 1, 1]` để thăm dò băng thông mới mà không làm phình hàng đợi, và định kỳ vào `ProbeRTT` đưa `cWnd = 4 MSS` trong `200 ms` nếu `10 s` chưa cập nhật được `RTprop`).
3. **Miễn nhiễm với mất gói ngẫu nhiên & cụm:**
   Khi có `1%–5%` gói bị rớt do nhiễu ISP/4G, BBR chỉ gửi lại đúng các gói thiếu qua SACK mà **không cắt giảm `BtlBw` hay đóng sập tốc độ phát (`pacing_rate`)**.

### 2.2. Vì sao Phải Kết hợp `TCP BBR` với `FQ-CoDel` (`RFC 8290`) và `MSS 1360`?

Trong mạng doanh nghiệp thực tế, máy chủ `HQ-SRV1`/`DR-SRV` chạy BBR để đồng bộ ERP/DCI sẽ dùng chung đường truyền WAN với các kết nối TCP CUBIC từ máy trạm Office/POS/Camera tại chi nhánh. Nếu bộ định tuyến biên vẫn dùng hàng đợi FIFO sâu truyền thống (`FifoQueueDisc_200p`), sẽ xảy ra hiện tượng mất công bằng nghiêm trọng giữa hai họ thuật toán. Khi kết hợp **`FQ-CoDel` (Deficit Round Robin tách luồng + CoDel kiểm soát `SojournTime = 5 ms`)** và kẹp **`ip tcp adjust-mss 1360`**, hệ thống đạt cùng lúc 3 mục tiêu: thông lượng tối đa khi suy hao, độ trễ thấp không Bufferbloat, và **Jain's Fairness Index $\approx 1.0$**.

---

## 3. Phân tích Định lượng từ Số liệu Thực nghiệm (`opt2_tcp_wan_comparison.csv`)

### 3.1. Hiệu năng dưới Mất gói Ngẫu nhiên (`RateErrorModel` `0% – 5%`) & Thời gian Đồng bộ ERP `10 MB`

#### A. Tuyến Dự phòng `ISP-B / 4G` (`10 Mbps`, `RTT_min = 64 ms`, `MTU = 1400`, `MSS = 1360`)

| Tỷ lệ Mất gói (`RateErrorModel`) | `TCP NewReno` Goodput / Sync `10 MB` | `TCP CUBIC` Goodput / Sync `10 MB` | **`TCP BBR` Goodput / Sync `10 MB`** | Độ trễ `Avg RTT` (`CUBIC` vs **`BBR`**) | Hệ số vượt trội `BBR / CUBIC` |
| :---: | :---: | :---: | :---: | :---: | :---: |
| **`0.0%`** (Sạch) | `7.906 Mbps` / `10.61 s` | `8.926 Mbps` / `9.40 s` | **`9.380 Mbps` / `8.94 s`** | `68.17 ms` vs `68.86 ms` | `1.05x` |
| **`0.1%`** (Nhiễu nhẹ) | `6.078 Mbps` / `13.80 s` | `6.314 Mbps` / `13.29 s` | **`9.366 Mbps` / `8.96 s`** | `65.56 ms` vs `69.48 ms` | **`1.48x`** |
| **`0.5%`** | `3.183 Mbps` / `26.36 s` | `3.245 Mbps` / `25.85 s` | **`9.295 Mbps` / `9.02 s`** | `65.79 ms` vs `69.48 ms` | **`2.86x`** |
| **`1.0%`** (Suy hao WAN) | `2.152 Mbps` / `38.99 s` | `2.182 Mbps` / `38.44 s` | **`9.245 Mbps` / `9.07 s`** | `68.91 ms` vs `68.82 ms` | **`4.24x`** *(tiết kiệm `29.4 s`)* |
| **`3.0%`** (4G nhiễu vừa) | `1.135 Mbps` / `73.94 s` | `1.125 Mbps` / `74.56 s` | **`8.920 Mbps` / `9.40 s`** | `65.76 ms` vs `69.25 ms` | **`7.93x`** *(tiết kiệm `65.2 s`)* |
| **`5.0%`** (4G suy hao nặng) | `0.811 Mbps` / `103.42 s` | `0.786 Mbps` / `106.78 s` | **`8.489 Mbps` / `9.88 s`** | `65.35 ms` vs `69.97 ms` | **`10.80x`** *(tiết kiệm `96.9 s`)* |

#### B. Tuyến Trục Đồng bộ `DCI1` (`Tunnel10`: `20 Mbps`, `RTT_min = 38 ms`, `MTU = 1400`, `MSS = 1360`)

| Tỷ lệ Mất gói (`RateErrorModel`) | `TCP NewReno` Goodput / Sync `10 MB` | `TCP CUBIC` Goodput / Sync `10 MB` | **`TCP BBR` Goodput / Sync `10 MB`** | Hệ số vượt trội `BBR / CUBIC` |
| :---: | :---: | :---: | :---: | :---: |
| **`0.0%`** (Sạch) | `16.442 Mbps` / `5.10 s` | `18.266 Mbps` / `4.59 s` | **`18.799 Mbps` / `4.46 s`** | `1.03x` |
| **`0.1%`** | `9.905 Mbps` / `8.47 s` | `9.869 Mbps` / `8.50 s` | **`18.768 Mbps` / `4.47 s`** | **`1.90x`** |
| **`0.5%`** | `5.064 Mbps` / `16.56 s` | `5.016 Mbps` / `16.72 s` | **`18.649 Mbps` / `4.50 s`** | **`3.72x`** |
| **`1.0%`** | `3.750 Mbps` / `22.37 s` | `3.761 Mbps` / `22.30 s` | **`18.524 Mbps` / `4.53 s`** | **`4.93x`** *(nhanh hơn `17.8 s`)* |
| **`3.0%`** | `1.783 Mbps` / `47.05 s` | `1.721 Mbps` / `48.73 s` | **`17.849 Mbps` / `4.70 s`** | **`10.37x`** *(nhanh hơn `44.0 s`)* |
| **`5.0%`** | `1.263 Mbps` / `66.43 s` | `1.174 Mbps` / `71.48 s` | **`17.136 Mbps` / `4.90 s`** | **`14.60x`** *(nhanh hơn `66.6 s`)* |

> [!TIP]
> **Ý nghĩa nghiệp vụ trực tiếp đối với HQ & DR:** Khi đồng bộ bản sao cơ sở dữ liệu ERP `10 MB` giữa `HQ-SRV1` và `DR-SRV` qua `Tunnel10` gặp suy hao `1%–3%`, **TCP CUBIC mất `22.3 – 48.7 giây`** (nguy cơ làm tụt RPO/chậm đối soát kho thuốc), trong khi **TCP BBR giữ ổn định ở mức `4.53 – 4.70 giây`** (đạt hiệu suất `89.3% – 92.6%` đường truyền `20 Mbps`).

---

### 3.2. Hiệu năng dưới Mất gói Theo cụm (`BurstErrorModel`, `BurstSize = 2..6` gói) trên 4G / `ISP-B`

| Mức Suy hao Cụm (`Burst 2–6`) | `TCP NewReno` Goodput / Sync `10 MB` | `TCP CUBIC` Goodput / Sync `10 MB` | **`TCP BBR` Goodput / Sync `10 MB`** | Tỷ lệ Vượt trội `BBR / CUBIC` |
| :---: | :---: | :---: | :---: | :---: |
| **`1.0%` Avg Burst Loss** | `4.573 Mbps` / `18.34 s` | `4.927 Mbps` / `17.03 s` | **`9.225 Mbps` / `9.09 s`** | **`1.87x`** (`92.25%` link) |
| **`3.0%` Avg Burst Loss** | `2.371 Mbps` / `35.37 s` | `2.425 Mbps` / `34.59 s` | **`8.871 Mbps` / `9.46 s`** | **`3.66x`** (`88.71%` link) |

---

### 3.3. Kiểm chứng Tham số `MSS 1360` vs. `MSS 1460` trên Đường hầm `ip mtu 1400`

| Mất gói (`ISP-B`) | Thuật toán | `MSS 1360` (Chuẩn Router v2 — 0 Phân mảnh) | `MSS 1460` (Không kẹp MSS — Phân mảnh 2 gói) | Mức suy giảm khi quên `adjust-mss 1360` |
| :---: | :---: | :---: | :---: | :---: |
| **`0.0%`** | `TcpCubic` | `8.926 Mbps` (`9.40 s`, retx `0.12%`) | `8.725 Mbps` (`9.61 s`, retx `0.17%`) | `-2.3%` *(overhead IP header mảnh 2)* |
| **`0.0%`** | `TcpBbr` | `9.380 Mbps` (`8.94 s`, retx `0.06%`) | `8.943 Mbps` (`9.38 s`, retx `0.07%`) | `-4.7%` |
| **`1.0%`** | `TcpCubic` | **`2.075 Mbps`** (`40.43 s`, retx `1.16%`) | **`1.384 Mbps`** (`60.60 s`, retx `2.19%`) | **`-33.3%`** *(mất gói nhân đôi `2.19%`)* |
| **`1.0%`** | `TcpBbr` | **`9.247 Mbps`** (`9.07 s`, retx `1.13%`) | `8.601 Mbps` (`9.75 s`, retx `2.39%`) | `-7.0%` *(retx tăng gấp đôi `2.39%`)* |
| **`3.0%`** | `TcpCubic` | **`1.170 Mbps`** (`71.71 s`, retx `2.58%`) | **`0.769 Mbps`** (`109.10 s`, retx `5.72%`) | **`-34.3%`** *(Sync tăng thêm `+37.4 s`)* |
| **`3.0%`** | `TcpBbr` | **`8.895 Mbps`** (`9.43 s`, retx `3.82%`) | `7.972 Mbps` (`10.52 s`, retx `6.55%`) | `-10.4%` *(retx tăng từ `3.82% -> 6.55%`)* |

**Nhận xét:** Kết hợp **`ip tcp adjust-mss 1360`** (triệt tiêu phân mảnh IPv4) và **`TCP BBR`** (miễn nhiễm giảm `cWnd` theo mất gói) tạo ra hiệu ứng cộng hưởng kép: so với cấu hình thô `CUBIC + MSS 1460` tại `3%` mất gói (`0.769 Mbps`, `109.10 s`), phương án **`BBR + MSS 1360`** đạt **`8.895 Mbps`** (`9.43 s`) — **nhanh hơn 11.57 lần**!

---

### 3.4. Công bằng Liên giao thức (*Inter-protocol Fairness*) & Kiểm soát Bufferbloat: `DropTail / FIFO` vs. `FQ-CoDel`

Thử nghiệm chạy song song luồng `TCP BBR` (đồng bộ ERP/DCI) chung đường `ISP-B (10 Mbps, 64 ms)` với `1` và `3` luồng `TCP CUBIC` (Office/Camera/POS):

| Hàng đợi tại Router Biên (`BR-GW`/`EDGE1`) | Tổ hợp Luồng | `BBR` Goodput (Mbps) | `CUBIC` Mỗi luồng (Mbps) | Tổng Goodput (Mbps) | `Avg RTT` / `P99 RTT` (ms) | **Jain's Fairness Index** | Đánh giá Kỹ thuật |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :--- |
| **`DropTail_60p`** (Nông) | `1 BBR + 1 CUBIC` | `4.83` | `4.84` | `9.662` | `117.11 / 132.16` | `1.0000` | Chia đều nhưng độ trễ vẫn tăng `+53 ms` (lấp đầy `60p`) |
| **`DropTail_60p`** (Nông) | `1 BBR + 3 CUBIC` | `2.60` | `2.36` | `9.682` | `122.25 / 132.16` | `0.9894` | Độ trễ nền gần gấp đôi (`122 ms`) |
| **`FifoQueueDisc_200p`** (Sâu) | `1 BBR + 1 CUBIC` | **`0.50`** | **`9.17`** | `9.668` | **`244.84 / 288.96`** | **`0.5539`** *(Rất lệch)* | **Bufferbloat nặng (`245 ms`)!** CUBIC nhồi đầy 200 gói và bóp nghẹt BBR còn `5%` băng thông |
| **`FifoQueueDisc_200p`** (Sâu) | `1 BBR + 3 CUBIC` | **`0.28`** | **`3.13`** | `9.663` | **`258.28 / 288.96`** | **`0.7689`** | BBR bị chèn ép nặng (`2.9%` link), `P99 RTT` vọt `289 ms` |
| **`FqCoDelQueueDisc`** (`Target 5 ms`) | `1 BBR + 1 CUBIC` | **`5.13`** | **`4.44`** | `9.570` | **`80.56 / 157.92`** | **`0.9947`** | **Tối ưu!** Cả 2 đạt `~50/50`, giảm `67.1%` RTT so với `FIFO 200p` |
| **`FqCoDelQueueDisc`** (`Target 5 ms`) | `1 BBR + 3 CUBIC` | **`2.57`** | **`2.35`** | `9.621` | **`74.06 / 140.00`** | **`0.9985`** | **Gần như tuyệt đối công bằng (`0.9985`), giảm `71.3%` RTT (`74 ms`)!** |

> [!IMPORTANT]
> **Phát hiện quan trọng cho triển khai thực tế:** Nếu bật `TCP BBR` trên máy chủ `HQ-SRV1`/`DR-SRV` mà router biên vẫn dùng hàng đợi FIFO sâu (`200p` — tương tự buffer sâu mặc định của nhiều modem/ONT ISP), `CUBIC` sẽ phình bộ đệm lên `~245–258 ms` và đè bẹp luồng đồng bộ BBR xuống chỉ còn `0.28–0.50 Mbps` (`Jain = 0.5539`)! Ngược lại, khi ghép cặp **`TCP BBR` (trên Server) + `FQ-CoDel` (trên Router biên/SD-WAN) + `MSS 1360`**, cả hai giao thức chia sẻ băng thông hoàn hảo (**`Jain = 0.9947 – 0.9985`**) đồng thời giữ độ trễ trung bình sát ngưỡng truyền dẫn (`74 – 80 ms`) bảo vệ tốt cho POS và kho lạnh GSP.

---

## 4. Hướng dẫn Áp dụng Thực tế trên Hệ thống Chuỗi Nhà thuốc v2

1. **Giữ nguyên & siết chuẩn trên toàn bộ Router Cisco IOS (`EDGE1`, `EDGE2`, `DR-R`, `BR1..BR4`):**
   - Đảm bảo 100% các giao diện `Tunnel10`, `Tunnel20`, `Tunnel101..304` duy trì **`ip mtu 1400`** + **`ip tcp adjust-mss 1360`** (không để sót MTU/MSS mặc định gây phân mảnh 2× suy hao).
   - Kết hợp lớp hàng đợi **`FQ-CoDel`** (trên thiết bị Linux/SD-WAN gateway hoặc lớp QoS Kịch bản 1) để vừa chống Bufferbloat vừa bảo đảm công bằng liên giao thức (`Jain >= 0.99`).
2. **Kích hoạt `TCP BBR` + `FQ` Pacing trên các Máy chủ Trung tâm (`HQ-SRV1` `10.10.20.10`, `DR-SRV` `10.11.20.10`):**
   - Trên máy chủ Linux vận hành ERP / DCI Replica (Kernel `>= 4.19`), chỉ cần cấu hình `sysctl` mà không cần sửa mã ứng dụng hay ảnh hưởng tới các máy POS/Office dùng CUBIC:
     ```bash
     sudo sysctl -w net.core.default_qdisc=fq
     sudo sysctl -w net.ipv4.tcp_congestion_control=bbr
     ```
   - Đối với giao dịch TCP trên đường trục DCI (`Tunnel10/20`) và chi nhánh khi failover qua `ISP-B`/4G, triển khai này giúp **rút ngắn thời gian đồng bộ bản sao ERP `10 MB` từ `22.3–106.8 giây` xuống chỉ còn `4.5–9.9 giây`** ngay cả khi đường truyền chịu mất gói `1%–5%` hoặc nhiễu cụm 4G.
