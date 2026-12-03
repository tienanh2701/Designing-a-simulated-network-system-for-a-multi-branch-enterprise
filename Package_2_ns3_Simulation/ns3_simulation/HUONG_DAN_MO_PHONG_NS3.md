# Hướng dẫn Mô phỏng Data Plane & Digital Twin WAN trên `ns-3` (Dự án Chuỗi Nhà thuốc v2)

> **Tài liệu liên quan:**
> - Hướng dẫn chạy & danh mục ảnh giao nộp `ns-3`: [README_HUONG_DAN_NS3.md](../README_HUONG_DAN_NS3.md)
> - Thiết kế hệ thống v2 (Packet Tracer 9.0.0 — 57 thiết bị): `Thiet_ke_mang_doanh_nghiep_v2.md` *(nằm trong Package 1)*
> - File cấu hình WAN/Tunnel/QoS đối chiếu *(Package 1)*: `configs_v2/EDGE1.txt`, `configs_v2/EDGE2.txt`, `configs_v2/DR-R.txt`, `configs_v2/BR3-R.txt`

---

## 1. Kiến trúc Thực thi & Bộ tệp `ns-3` Trên Ubuntu VM

Thư mục `ns3_simulation/` được đóng gói gọn để biên dịch & chạy thật trên **máy ảo VMware Ubuntu đã cài `ns-3`**:

1. **Bộ mã nguồn C++17 chuẩn `ns-3.42+` (tương thích ngược `ns-3.35..3.46+`):**
   - [CMakeLists.txt](./CMakeLists.txt): Khai báo dự phòng 3 target executable (`pharma_wan_baseline`, `pharma_opt_scenario1_aqm_qos`, `pharma_opt_scenario2_tcp_wan`) liên kết 8 module chuẩn `${libcore}`, `${libnetwork}`, `${libinternet}`, `${libpoint-to-point}`, `${libapplications}`, `${libtraffic-control}`, `${libflow-monitor}`, `${libinternet-apps}`.
   - [pharma_wan_baseline.cc](./pharma_wan_baseline.cc): Đã được kiểm tra cú pháp C++17 chặt chẽ và vá tương thích `PfifoFastQueueDisc`, `PingHelper`/`V4PingHelper`, `BurstErrorModel`.
   - Cùng hai file tối ưu hóa thuộc Kịch bản 1 ([pharma_opt_scenario1_aqm_qos.cc](./pharma_opt_scenario1_aqm_qos.cc)) và Kịch bản 2 ([pharma_opt_scenario2_tcp_wan.cc](./pharma_opt_scenario2_tcp_wan.cc)).
2. **Tiện ích chạy tự động & vẽ biểu đồ từ kết quả `ns-3` thật:**
   - [run_all_ns3.sh](./run_all_ns3.sh): Script Bash (chuẩn Unix `LF`) tự dọn `scratch/ns3_simulation/` cũ, chép 3 file `.cc` vào `<ns-3>/scratch/`, build `optimized` và chạy toàn bộ 3 kịch bản vào `./results/`.
   - [plot_from_ns3_csv.py](./plot_from_ns3_csv.py): Đọc CSV do 3 chương trình C++ xuất ra để vẽ 3 biểu đồ PNG `300 DPI` chuẩn báo cáo; thư mục `./results_python_reference/` giữ sẵn bộ CSV/PNG mẫu tham chiếu ([baseline_metrics.csv](./results_python_reference/baseline_metrics.csv), [fig1_baseline_congestion_loss_brownout.png](./results_python_reference/fig1_baseline_congestion_loss_brownout.png)) để đối chiếu trực quan.

---

## 2. Thiết kế Mô hình Digital Twin WAN Thu gọn (10 Vai trò / 11 Nút `ns-3`)

**Nguyên tắc cốt lõi:** Không ánh xạ toàn bộ 57 thiết bị L2/CLI (Switch `2960`, VLAN truy cập nội bộ, AAA, DHCP Snooping) từ Packet Tracer vào `ns-3`. Chỉ trích xuất **đường nghẽn WAN trọng yếu** nơi xảy ra tranh chấp băng thông, phình hàng đợi (*Bufferbloat*), mất gói trên đường truyền dự phòng và hội tụ định tuyến.

```mermaid
flowchart LR
    V["BR-VoIP (G.711 EF 0xb8)"] --> BRGW["BR-GW (QoS/QueueDisc)"]
    P["BR-POS-COLD (TCP MSS 1360)"] --> BRGW
    C["BR-CAM-GUEST (Bulk Saturate)"] --> BRGW
    BRGW -->|"ISP-A: 20 Mbps, 12 ms, cost 10"| ISPA["ISP-A (Underlay)"]
    BRGW -->|"ISP-B: 10 Mbps, 30 ms, cost 50/200"| ISPB["ISP-B (Backup/4G)"]
    ISPA --> EDGE1["EDGE1 (Hub 1, cost 10)"]
    ISPB --> EDGE2["EDGE2 (Hub 2, cost 50)"]
    ISPB --> DRR["DR-R (Hub 3, cost 200)"]
    EDGE1 ---|"DCI1: 20 Mbps, 15 ms, cost 20"| DRR
    EDGE2 ---|"DCI2: 10 Mbps, 20 ms, cost 25"| DRR
    EDGE1 --> HQSRV1["HQ-SRV1 (10.10.20.10)"]
    EDGE2 --> HQSRV1
    DRR --> DRSRV["DR-SRV (10.11.20.10)"]
```

| Thành phần Digital Twin | Ánh xạ từ Dự án v2 | Tham số kỹ thuật trong mô phỏng |
| :--- | :--- | :--- |
| `BR-VoIP`, `BR-POS-COLD`, `BR-CAM-GUEST` | Đầu cuối `VLAN 50`, `VLAN 10/31`, `VLAN 70/60` | Lan `1 Gbps, 0.5 ms`; `BR-VoIP` 5 cuộc gọi G.711 (`400 kbps, 200 B, DSCP EF 0xb8`); `BR-POS-COLD` `1.2–1.5 Mbps, MSS 1360 B, DSCP AF21 0x48`; `BR-CAM-GUEST` video I-frame burst + TCP nền |
| `BR-GW` | Router `BR1-R1`/`BR3-R` (`2911`) | Nút cài `TrafficControlLayer`: đối chứng `FifoQueueDisc` & `PfifoFastQueueDisc` (`MaxSize = 400p`) |
| `ISP-A` | Tuyến chính `Tunnel10x -> EDGE1` | Tổng trễ `12 ms` (`6 ms + 6 ms`), cổ chai `20 Mbps`, `MTU 1400`, tổng `OSPF cost = 10` |
| `ISP-B` | Tuyến dự phòng/4G `Tunnel20x/30x` | Tổng trễ `30 ms` (`15 ms + 15 ms`), cổ chai `10 Mbps`, `MTU 1400`, `cost 50` (`EDGE2`) / `cost 200` (`DR-R`) |
| `EDGE1`, `EDGE2`, `DR-R`, `HQ-SRV1`, `DR-SRV` | 3 tầng Hub & 2 máy chủ đích | `DCI1` (`20 Mbps, 15 ms, cost 20`), `DCI2` (`10 Mbps, 20 ms, cost 25`), `HQ-SRV1` (`10.10.20.10`), `DR-SRV` (`10.11.20.10`) |

---

## 3. Bộ dữ liệu Mẫu tham chiếu & Quy trình Chạy chuẩn `ns-3` C++

Thư mục `./results_python_reference/` lưu sẵn bộ kết quả tham chiếu ban đầu ([baseline_metrics.csv](./results_python_reference/baseline_metrics.csv), **143 dòng** gồm `EXP_A_BUFFERBLOAT`, `EXP_B_ERROR_MODEL`, `EXP_C_ROUTING_TIMELINE` và [fig1_baseline_congestion_loss_brownout.png](./results_python_reference/fig1_baseline_congestion_loss_brownout.png)).  
Khi chạy thật trên **Ubuntu VM**, bạn dùng trực tiếp script `./run_all_ns3.sh` (hoặc biên dịch bằng `./ns3` rồi chạy `python3 ./plot_from_ns3_csv.py --csv-dir ./results --out-dir ./results`) theo Mục 4 dưới đây để xuất dữ liệu C++ thật vào `./results/`.

---

## 4. Hướng dẫn Biên dịch & Chạy Mã nguồn C++17 trên `ns-3` (Ubuntu / VMware / WSL2)

> **Lưu ý quan trọng (Đã vá toàn bộ lỗi biên dịch & runtime):**
> - **KHÔNG** copy cả thư mục `ns3_simulation/` vào `<ns-3>/scratch/ns3_simulation/` (sẽ khiến CMake gom 3 file có `int main()` thành 1 binary gây lỗi `multiple definition of 'main'`). Hãy copy **lẻ 3 file `.cc` trực tiếp vào `<ns-3>/scratch/`** hoặc chạy trực tiếp script **`run_all_ns3.sh`**.
> - Cả 3 file `.cc` đã được vá `PfifoFastIpv4PacketFilter`, hỗ trợ song song `PingHelper`/`V4PingHelper`, `TbfQueueDisc` Band 0 `QueueDiscClass`, `PharmaQosPacketFilter` trong `namespace ns3`, `ConnectWithoutContextFailSafe(SocketList/*)`, và `SetDefaultFailSafe`.

### Cách 1: Chạy 1 chạm bằng `run_all_ns3.sh` (Khuyến nghị)
```bash
cd "/duong/dan/toi/ns3_simulation"
bash run_all_ns3.sh                  # Hoặc truyền đường dẫn: bash run_all_ns3.sh ~/ns-allinone-3.42/ns-3.42
```

### Cách 2: Copy lẻ & chạy thủ công từng kịch bản
```bash
NS3_DIR=~/ns-allinone-3.42/ns-3.42
OUT_DIR=/tmp/pharma_ns3_results
mkdir -p "$OUT_DIR"

rm -rf "${NS3_DIR}/scratch/ns3_simulation"
cp pharma_wan_baseline.cc pharma_opt_scenario1_aqm_qos.cc pharma_opt_scenario2_tcp_wan.cc "${NS3_DIR}/scratch/"

cd "$NS3_DIR"
./ns3 configure --build-profile=optimized
./ns3 build pharma_wan_baseline pharma_opt_scenario1_aqm_qos pharma_opt_scenario2_tcp_wan

./ns3 run "pharma_wan_baseline --mode=all --outDir='${OUT_DIR}'"
./ns3 run "pharma_opt_scenario1_aqm_qos --scheme=All --outDir='${OUT_DIR}'"
./ns3 run "pharma_opt_scenario2_tcp_wan --mode=all --outDir='${OUT_DIR}'"
```
*(Sau khi có 3 CSV trong `${OUT_DIR}`, chạy `python3 plot_from_ns3_csv.py --csv-dir "${OUT_DIR}" --out-dir "${OUT_DIR}"` để vẽ đủ 3 biểu đồ PNG 300 DPI.)*

Các file `FlowMonitor` XML (`flowmon_*.xml`) và thống kê `SojournTime` từ `ns-3` sẽ được xuất trực tiếp vào thư mục `--outDir`.

---

## 5. Tổng hợp Kết quả Baseline Đã Kiểm chứng (`baseline_metrics.csv`)

### 5.1. Thí nghiệm A — Tắc nghẽn hàng đợi & Bufferbloat trên `ISP-A` (`20 Mbps`, `MaxSize = 400p`)

| Hàng đợi | Tải nền (%) | VoIP Delay Mean (ms) | VoIP Delay p99 (ms) | VoIP Jitter p95 (ms) | VoIP Loss (%) | Queue Sojourn p99 (ms) | POS Loss (%) | Chuẩn ITU-T G.114 |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| `FifoQueueDisc` | `50%` | `17.30` | `52.78` | `24.64` | `0.00%` | `40.80` | `0.0%` | **PASS** |
| `FifoQueueDisc` | `80%` | `30.87` | `83.02` | `29.12` | `0.00%` | `70.11` | `0.0%` | **PASS** |
| `FifoQueueDisc` | `100%` | `149.88` | `217.98` | `27.44` | `0.00%` | `205.24` | `0.46%` | **FAIL** |
| `FifoQueueDisc` | `120%` | `160.43` | `220.97` | `27.50` | `0.23%` | `208.80` | `1.26%` | **FAIL** |
| `FifoQueueDisc` | `140%` | `153.36` | `224.38` | `33.60` | `0.97%` | `212.34` | `0.92%` | **FAIL** |
| `PfifoFastQueueDisc` | `120%` | `160.55` | `220.86` | `27.44` | `0.13%` | `208.69` | `1.21%` | **FAIL** |
| `PfifoFastQueueDisc` | `140%` | `153.50` | `224.38` | `34.18` | `0.95%` | `212.38` | `0.99%` | **FAIL** |

- **Nhận xét:** Ngay khi tải nền Camera + Guest chạm `100%–140%`, hàng đợi FIFO `400p` bị bão hòa làm `SojournTime p99` vọt từ `40.8 ms` lên **`205.2–212.3 ms`**, đẩy độ trễ VoIP `p99` lên **`218.0–224.4 ms`** (vượt xa ngưỡng `150 ms` của **ITU-T G.114**), Jitter `p95` chạm **`33.6–34.2 ms`** (`> 30 ms` tại `140%`), và POS mất gói tới **`1.26%`**. Đáng chú ý, `PfifoFastQueueDisc` mặc định của Linux không có bộ lọc DSCP tùy chỉnh (`DSCP EF 0xb8` ánh xạ vào Band 1 chung với `0x00`) nên vẫn sụp đổ tương tự `FIFO`.

### 5.2. Thí nghiệm B — Suy giảm Goodput TCP dưới `RateErrorModel` & `BurstErrorModel` (`ISP-B 10 Mbps, RTT 63 ms, MSS 1360`)

| Tỷ lệ lỗi cấu hình | Goodput `RateErrorModel` (Mbps) | Tỷ lệ mất thực tế (Random) | Goodput `BurstErrorModel` (`Burst 2..6`) (Mbps) | Tỷ lệ mất thực tế (Burst) |
| :---: | :---: | :---: | :---: | :---: |
| `0.0%` | `9.714` | `0.00%` | — | — |
| `0.1%` | `6.824` | `0.11%` | `9.315` | `0.13%` |
| `0.5%` | `2.739` | `0.57%` | `5.807` | `0.47%` |
| `1.0%` | `2.032` | `0.99%` | `3.860` | `0.90%` |
| `2.0%` | `1.178` | `2.09%` | `1.943` | `2.09%` |
| `3.0%` | `0.937` | `2.77%` | `1.730` | `3.10%` |
| `5.0%` | `0.508` | `5.06%` | `0.847` | `4.72%` |

- **Nhận xét:** Do TCP CUBIC/NewReno hiểu nhầm mọi mất gói ngẫu nhiên trên đường dự phòng 4G/ISP-B là dấu hiệu tràn bộ đệm, chỉ ở mức mất gói **`1.0%`** Goodput đã sụt **`79.1%`** (`9.714 -> 2.032 Mbps`), và tại **`5.0%`** chỉ còn **`0.508 Mbps`** (`5.2%` dung lượng đường truyền).

### 5.3. Thí nghiệm C — Sự cố tại `t = 20s`: Lỗi cứng `Blackout` vs Suy hao ngầm `Brownout`

- **Trước sự cố (`t = 0..19s` trên `ISP-A`):** VoIP Delay trung bình `13.9 ms`, Loss `0.0%`, POS Goodput đạt trọn vẹn `1.50 Mbps`.
- **Lỗi cứng `Blackout` (`t = 20s` link `ISP-A` đứt hoàn toàn):** Do OSPF dùng `hello-interval 3s / dead-interval 9s`, nhánh mất trắng lưu lượng suốt **`9 giây`** (`t = 20..28s`, POS Goodput `0.00 Mbps`, Loss `100%`). Từ `t = 29s` trở đi, OSPF hội tụ sang `EDGE2` qua `ISP-B` (`cost 50`), đưa VoIP Delay về **`33.3 ms`** (`t >= 30s`), Loss `0.0%`, POS Goodput phục hồi hoàn toàn về **`1.48 Mbps`** (`t >= 30s`, trung bình từ `t = 29s` là `1.43 Mbps`).
- **Suy hao ngầm `Brownout` (`t = 20s` link `ISP-A` giữ UP, `Delay = 250 ms`, `Loss = 4%`):** Gói `OSPF Hello` vẫn đi qua bình thường khiến bộ đếm `dead-interval 9s` **không bao giờ kích hoạt**. OSPF truyền thống hoàn toàn **"mù"**, tiếp tục ghim 100% lưu lượng trên `ISP-A` lỗi suốt `40 giây` (`t = 20..59s`): VoIP Delay vọt lên **`251.9 ms`** (vi phạm chuẩn `150 ms`), VoIP mất **`~4%`** gói, và POS Goodput sụp xuống chỉ còn **`0.10 Mbps`** trong khi đường dự phòng `ISP-B` đang rảnh hoàn toàn.
