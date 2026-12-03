# HƯỚNG DẪN TRỌN GÓI CHO THÀNH VIÊN 2: MÔ PHỎNG DATA PLANE & TỐI ƯU THUẬT TOÁN TRÊN `ns-3` (3 KỊCH BẢN)

> **Phạm vi phụ trách của bạn:** Đưa mã nguồn C++17 `ns-3` trong gói này sang **máy ảo VMware Ubuntu đã cài `ns-3`**, biên dịch & chạy thật **3 kịch bản mô phỏng** (*Baseline*, *Tối ưu 1 AQM/QoS*, *Tối ưu 2 TCP WAN*), vẽ lại **3 biểu đồ PNG chuẩn từ kết quả `ns-3` thật**, và chụp ảnh terminal chứng minh gửi về để cập nhật **Chương 4 Báo cáo**.

---

## 1. Danh sách các file đã đóng gói trong thư mục này

| Đường dẫn bên trong `Package_2_ns3_Simulation/` | Vai trò | Lưu ý quan trọng |
| :--- | :--- | :--- |
| `ns3_simulation/run_all_ns3.sh` | **Script 1 chạm (Ubuntu Bash, chuẩn LF)** | **KHUYẾN NGHỊ:** Dọn xung đột, copy 3 file `.cc` thẳng vào `<ns-3>/scratch/`, build & chạy đủ 3 kịch bản + vẽ 3 PNG |
| `ns3_simulation/CMakeLists.txt` | File CMake dự phòng (dùng ngoài `scratch/`) | **KHÔNG** copy cả thư mục vào `<ns-3>/scratch/ns3_simulation/` (sẽ gây trùng `main()`) |
| `ns3_simulation/pharma_wan_baseline.cc` | **Mã nguồn C++ `ns-3` — Kịch bản 0 (Baseline, Đã vá)** | Chạy 23 lượt (`EXP A`, `EXP B`, `EXP C`) -> xuất `ns3_baseline_metrics.csv` + `flowmon_*.xml` |
| `ns3_simulation/pharma_opt_scenario1_aqm_qos.cc` | **Mã nguồn C++ `ns-3` — Kịch bản 1 (AQM & QoS, Đã vá)** | Chạy 35 cấu hình QoS/AQM -> xuất `opt1_aqm_qos_comparison.csv` |
| `ns3_simulation/pharma_opt_scenario2_tcp_wan.cc` | **Mã nguồn C++ `ns-3` — Kịch bản 2 (TCP WAN & MSS, Đã vá)** | Chạy 60 kịch bản (`mode=all`) + tự xuất `ns3_timeseries_*_ISP-B.csv` -> `ns3_opt2_tcp_wan_comparison.csv` |
| `ns3_simulation/plot_from_ns3_csv.py` | **Script vẽ 3 biểu đồ PNG từ file CSV `ns-3` thật** | Hỗ trợ `--csv-dir` (hoặc `--input-dir`); chạy tự động cuối `run_all_ns3.sh` |
| `ns3_simulation/HUONG_DAN_MO_PHONG_NS3.md` | Tài liệu kỹ thuật Baseline & topo Digital Twin WAN | Đọc hiểu ánh xạ topo 10 vai trò / 11 nút |
| `ns3_simulation/Thuyet_minh_Toi_uu_Kich_ban_1_AQM_QoS.md` | Phân tích chuyên sâu Kịch bản 1 (Hiện tại vs Mới) | Đọc chuẩn bị lý thuyết bảo vệ cho Kịch bản 1 |
| `ns3_simulation/Thuyet_minh_Toi_uu_Kich_ban_2_TCP_WAN.md` | Phân tích chuyên sâu Kịch bản 2 (Hiện tại vs Mới) | Đọc chuẩn bị lý thuyết bảo vệ cho Kịch bản 2 |
| `ns3_simulation/results/` | Thư mục chờ kết quả `ns-3` C++ thật từ Ubuntu VM | Chứa CSV, XML và 3 PNG thật sau khi bạn chạy (`README_RESULTS.txt`) |
| `ns3_simulation/results_python_reference/` | Lưu kết quả mẫu tham chiếu (PNG + CSV) để đối chiếu hình dáng đồ thị | Giữ tách riêng để **không bị nhầm** giữa kết quả mẫu cũ và kết quả `ns-3` C++ thật |
| `screenshots_to_capture/` | Thư mục lưu ảnh chụp terminal Ubuntu VM của bạn | Chụp 4–5 ảnh terminal chứng minh chạy thật trên `ns-3` |

---

## 2. Giải thích Kiến trúc & Nội dung 3 Kịch bản để Bạn Tự tin Bảo vệ

### 2.1. Tại sao KHÔNG bê toàn bộ 57 thiết bị / cấu hình Cisco vào `ns-3`?
- **Cisco Packet Tracer** (Thành viên 1) đã làm rất tốt phần **Control Plane & Security** trên đủ 57 thiết bị (`VLAN`, `STP`, `LACP`, `HSRP`, `OSPF`, `eBGP`, `NAT`, `ACL`, `AAA`). Nhưng Packet Tracer **không mô phỏng được mặt phẳng dữ liệu tốc độ cao**: không đo được *Bufferbloat*, *SojournTime p99*, mất gói xác suất `1%–5%` trên 4G, *FQ-CoDel* hay *TCP BBR*.
- Nếu bê cả 57 thiết bị Switch `2960`/PC truy cập vào `ns-3` chỉ gây rối vô ích vì tắc nghẽn thực sự xảy ra tại **đường cổ chai WAN** (`20 Mbps` `ISP-A`, `10 Mbps` `ISP-B/4G`, `20 Mbps` `DCI1`).
- Vì vậy, `ns-3` sử dụng **Mô hình Digital Twin WAN thu gọn (10 vai trò / 11 nút)**:
  - Đầu nhánh (`BR-VoIP`, `BR-POS-COLD`, `BR-CAM-GUEST`) $\rightarrow$ `BR-GW` (`BR1-R1`/`BR3-R` cài `TrafficControlLayer`)
  - $\rightarrow$ `ISP-A` (`20 Mbps, 12 ms, OSPF cost 10`) $\rightarrow$ `EDGE1` $\rightarrow$ `HQ-SRV1` (`10.10.20.10`)
  - $\rightarrow$ `ISP-B/4G` (`10 Mbps, 30 ms, cost 50/200`) $\rightarrow$ `EDGE2`/`DR-R` (cùng `DCI1: 20 Mbps, 15 ms` & `DCI2: 10 Mbps, 20 ms`) $\rightarrow$ `DR-SRV` (`10.11.20.10`).

### 2.2. Kịch bản 0 — Baseline (`pharma_wan_baseline.cc`): Phơi bày 3 điểm nghẽn mà Cisco không thấy
1. **`EXP A` (Bufferbloat trên `ISP-A 20 Mbps`, hàng đợi `400p`):** Khi Camera + Guest Wi-Fi đẩy tải lên `100%–140%`, `FifoQueueDisc` (DropTail) và `PfifoFastQueueDisc` mặc định (không phân loại DSCP EF vào Band 0) làm độ trễ xếp hàng `Sojourn p99` phình quá `200 ms`, đẩy VoIP `p99` vượt xa ngưỡng `150 ms` của **ITU-T G.114** (**FAIL**).
2. **`EXP B` (Mất gói trên đường dự phòng `ISP-B/4G` `10 Mbps, RTT ~63 ms`):** Dùng `RateErrorModel` (ngẫu nhiên `0%..5%`) và `BurstErrorModel` (mất cụm `2..6` gói): chỉ cần `1%` mất gói, TCP CUBIC mặc định đã sụp khoảng ~`75–80%` thông lượng.
3. **`EXP C` (`Blackout` vs `Brownout` tại `t = 20s`):**
   - **Blackout (đứt cáp cứng):** Mất trắng `9 giây` (`t = 20..28s`) chờ `OSPF dead-interval 9s`, rồi tự chuyển qua `ISP-B` phục hồi bình thường.
   - **Brownout (suy hao ngầm: link vẫn UP, `Delay = 250 ms`, `Loss = 4%`):** Gói `OSPF Hello` vẫn đi lọt nên bộ đếm `dead 9s` **không kích hoạt** $\rightarrow$ OSPF "mù" hoàn toàn suốt `t = 20..59s`, VoIP trễ `>250 ms` và POS sụp thảm hại. *(Đây là cơ sở đề xuất lộ trình SD-WAN SLA-Aware ở Chương 4.)*

### 2.3. Kịch bản 1 — Tối ưu Hàng đợi AQM & QoS (`pharma_opt_scenario1_aqm_qos.cc`)
- **Hiện tại cấu hình Cisco (`PM-WAN-QOS`) đang dùng thuật toán gì & yếu ở đâu?**
  - Dùng **Strict Priority LLQ (`20%` VoIP)** + **CBWFQ (`35%` `CM-POS-COLD`, `45%` `class-default`)** kèm quản lý bộ đệm mặc định **Tail-Drop FIFO** (hoặc WRED tính theo số gói).
  - **4 nhược điểm thực tế:** (1) Gắn trực tiếp lên cổng `Gi0/0 1 Gbps` mà thiếu `shape average` `20 Mbps` khiến nghẽn rơi xuống modem nhà mạng; (2) `Tail-Drop` gây Bufferbloat (~`150+ ms`); (3) Lỗi `ACL-QOS-POS-COLD` cũ (`10.100.0.0/16`) làm Camera/Guest cướp lớp `35%`, còn sau khi sửa ACL (`CiscoFixed`) thì lưu lượng thu ngân **POS nhỏ (`450 B`) vẫn bị kẹt sau luồng voi ERP Sync (`1360 B`)** trong cùng `Band 1` (*Intra-class Head-of-Line Blocking*); (4) WRED chỉnh theo số gói phụ thuộc tốc độ link cố định.
- **Thuật toán mới đề xuất & lý do vượt trội:**
  - Kiến trúc **3 tầng**: **Hierarchical Shaper (`TbfQueueDisc 99% = 19.8 Mbps`)** $\rightarrow$ **`PrioQueueDisc` + `PharmaQosPacketFilter`** $\rightarrow$ **Band 0 `TbfQueueDisc 20%` (VoIP Policer)**, **Band 1 & Band 2 dùng `FqCoDelQueueDisc` (`RFC 8290`, `Target = 5 ms`, `Interval = 100 ms`)** (đối chứng thêm với `CobaltQueueDisc` = CoDel + BLUE và `RedQueueDisc`).
  - **Vì sao thắng tuyệt đối?** (a) `CoDel` đo trực tiếp thời gian lưu trú `SojournTime` theo mili-giây nên tự thích nghi mọi tốc độ WAN (`10M`/`20M`), triệt tiêu Bufferbloat; (b) `FQ-CoDel` băm 5-tuple vào `1024` sub-queue quay vòng **DRR** và **ưu tiên luồng thưa (`new_flows`)** giúp gói nhỏ POS/kho lạnh GSP vượt lên trước luồng voi ERP Sync & Camera/Guest!
  - Kịch bản quét đủ `35` tổ hợp: 6 phương án (`DropTail`, `CiscoBuggy`, `CiscoFixed`, `PrioRed`, `Cobalt`, `FqCoDel`) $\times$ 4 mức tải (`70–120%`), khảo sát `Target (2, 5, 10 ms)` và khảo sát `VoIP Policer (15%, 20%, 25%)` ở cao điểm `38` & `50` cuộc gọi.

### 2.4. Kịch bản 2 — Tối ưu Kiểm soát Tắc nghẽn TCP & MSS (`pharma_opt_scenario2_tcp_wan.cc`)
- **Hiện tại dùng gì & nhược điểm gì?**
  - Máy chủ & đầu cuối dùng **Loss-based TCP (`NewReno RFC 6582` / `CUBIC RFC 8312`)**, còn Router Cisco chỉ cấu hình **MSS Clamping tĩnh** (`ip mtu 1400` + `ip tcp adjust-mss 1360`) chứ không thay đổi được cách `HQ-SRV1`/`DR-SRV` phản ứng `cWnd`.
  - **3 nhược điểm:** (1) Hiểu nhầm mất gói ngẫu nhiên trên 4G/WAN dự phòng là tắc nghẽn nên tụt Goodput theo $1/\sqrt{p}$; (2) Bơm đầy hàng đợi FIFO sâu làm `RTT` vọt `~250 ms`; (3) Quên kẹp `MSS 1360` trên `MTU 1400` khiến mỗi segment `1460 B` vỡ làm 2 mảnh IPv4, chịu khuếch đại mất gói **$2\times$** ($1 - (1-p)^2 \approx 2p$).
- **Giải pháp mới đề xuất & lý do vượt trội:**
  - Dùng **`TCP BBR` + `Packet Pacing` + kẹp chuẩn `MSS 1360` + `FQ-CoDel`**: `BBR` ước lượng độc lập hai tham số vật lý **$\widehat{BtlBw}$** (băng thông cổ chai trong `10 RTT`) và **$\widehat{RTprop}$** (RTT tối thiểu trong `10 s`), phát gói đều theo tốc độ đường ống nên **không tụt tốc khi gặp 1%–5% mất gói ngẫu nhiên/cụm**. Kết hợp `FQ-CoDel` ngăn BBR chiếm hết băng thông của CUBIC, đưa **Jain's Fairness Index $\approx 1.0$** (thay vì `~0.55–0.77` trên FIFO sâu!).

---

## 3. Hướng dẫn Build & Chạy Thật trên Máy ảo VMware Ubuntu (Đã vá toàn bộ lỗi biên dịch & runtime)

### 3.0. Tóm tắt các lỗi đã vá sẵn cho Thành viên 2
Nếu trước đây bạn chạy bản cũ trên Ubuntu bị báo lỗi biên dịch hoặc crash khi chạy, tất cả các nguyên nhân gốc đã được vá triệt để trong bản cập nhật này:
1. **Lỗi `multiple definition of 'main'` khi build `scratch/`:** Do bản hướng dẫn cũ copy cả 3 file `.cc` vào thư mục con `scratch/ns3_simulation/`, khiến CMake `scratch/CMakeLists.txt` gộp chung cả 3 hàm `main()` thành 1 file thực thi. **Cách đúng:** copy **trực tiếp 3 file `.cc` độc lập vào `<ns-3>/scratch/`** (và xóa thư mục `scratch/ns3_simulation/` cũ nếu có).
2. **Crash runtime `PfifoFastQueueDisc needs no packet filter` (`pharma_wan_baseline.cc`):** Đã bỏ dòng `PfifoFastIpv4PacketFilter` thừa và chuẩn hóa `QueueSizeValue`.
3. **Lỗi `PingHelper` trên `ns-3 <= 3.37` (`pharma_wan_baseline.cc`):** Đã thêm `#if __has_include("ns3/ping-helper.h")` tự tương thích cả `PingHelper` (`>= 3.38`) lẫn `V4PingHelper` (`<= 3.37`), cộng sửa `BurstErrorModel` dùng `PointerValue`.
4. **Crash `TbfQueueDisc::CheckConfig()` & `PharmaQosPacketFilter` (`pharma_opt_scenario1_aqm_qos.cc`):** Đã đưa `PharmaQosPacketFilter` vào `namespace ns3`, đổi `DynamicCast<Ipv4QueueDiscItem>`, bổ sung `QueueDiscClass` + `FifoQueueDisc` bắt buộc bên trong Band 0 `TbfQueueDisc`, và dùng `Config::SetDefaultFailSafe`.
5. **Crash `Could not connect callback ... SocketList/0` & ghi đè CSV (`pharma_opt_scenario2_tcp_wan.cc`):** Đã chuyển sang `Config::ConnectWithoutContextFailSafe` với `SocketList/*` + retry, `SetDefaultFailSafe` cho `EnablePacing`, và chỉnh `--mode=all` tự xuất luôn `ns3_timeseries_*_ISP-B.csv` (không bị `--mode=timeseries` ghi đè mất file 60 dòng `ns3_opt2_tcp_wan_comparison.csv`).

---

### Bước 3.1. Cách 1 (KHUYẾN NGHỊ — 1 lệnh duy nhất với `run_all_ns3.sh`)

> Script `run_all_ns3.sh` (chuẩn Unix `LF`) sẽ tự động tìm thư mục `ns-3`, xóa `scratch/ns3_simulation/` cũ nếu còn sót, copy 3 file `.cc` vào `scratch/`, hỗ trợ cả `./ns3` lẫn `./waf`, build `optimized`, chạy toàn bộ 3 kịch bản, lưu log vào `results/run_ns3_full.log` và gọi `plot_from_ns3_csv.py` vẽ đủ 3 biểu đồ PNG!

Mở Terminal trên Ubuntu VM và chạy:
```bash
# 1. Đảm bảo có đủ trình biên dịch & thư viện vẽ biểu đồ (chỉ cài 1 lần nếu thiếu)
python3 -c "import matplotlib, numpy" 2>/dev/null || sudo apt update && sudo apt install -y python3-matplotlib python3-numpy

# 2. Vào thư mục ns3_simulation trong Package_2_ns3_Simulation của bạn
cd ~/Desktop/Package_2_ns3_Simulation/ns3_simulation

# 3. Chạy 1 lệnh duy nhất (nếu ns-3 nằm ở đường dẫn khác, truyền làm tham số)
bash run_all_ns3.sh
# Hoặc chỉ rõ thư mục ns-3 của bạn:
# bash run_all_ns3.sh ~/ns-allinone-3.42/ns-3.42
```

* 👉 Khi phần build xong, mở xem log hoặc chạy riêng `./ns3 build` để **CHỤP ẢNH #1 (`IMG-NS3-01_Build_Success.png`)**; rồi dùng `grep`/`tail`/`cat` trên `./results/run_ns3_full.log` và `ls -lh ./results/` (bên trong `ns3_simulation/results/`) để chụp đủ **#2 → #5** rất nhàn!

---

### Bước 3.2. Cách 2 (Chạy thủ công từng bước — Nếu muốn quan sát từng màn hình chụp riêng)

```bash
# 1. XÓA thư mục gây lỗi cũ (nếu trước đây từng copy nhầm) và chép lẻ 3 file .cc vào scratch/
NS3_DIR=~/ns-allinone-3.42/ns-3.42
OUT_DIR=~/Desktop/Package_2_ns3_Simulation/ns3_simulation/results
mkdir -p "$OUT_DIR"

rm -rf "${NS3_DIR}/scratch/ns3_simulation"
cp ~/Desktop/Package_2_ns3_Simulation/ns3_simulation/pharma_*.cc "${NS3_DIR}/scratch/"

# 2. Configure & Build (chế độ optimized chạy nhanh gấp 5–10 lần)
cd "$NS3_DIR"
./ns3 configure --build-profile=optimized
./ns3 build pharma_wan_baseline pharma_opt_scenario1_aqm_qos pharma_opt_scenario2_tcp_wan
```
*(Nếu dùng `ns-3 <= 3.35` chạy `./waf`, thay `./ns3 configure ...` bằng `./waf configure -d optimized && ./waf build`.)*

**👉 CHỤP ẢNH #1 (`IMG-NS3-01_Build_Success.png`) ngay lúc build xong báo `0` lỗi!**

```bash
# --- 3. CHẠY KỊCH BẢN 0: BASELINE (23 lượt mô phỏng) ---
./ns3 run "pharma_wan_baseline --mode=all --outDir='${OUT_DIR}'" | tee "${OUT_DIR}/log_baseline.txt"
```
**👉 CHỤP ẢNH #2 (`IMG-NS3-02_Run_Baseline_Terminal.png`)** hiển thị đầy đủ `[EXP-A ...]`, `[EXP-B ...]`, `[EXP-C blackout]`, `[EXP-C brownout]` và `Completed ns-3 baseline simulation`.

```bash
# --- 4. CHẠY KỊCH BẢN 1: TỐI ƯU AQM & QoS (35 lượt mô phỏng) ---
./ns3 run "pharma_opt_scenario1_aqm_qos --scheme=All --outDir='${OUT_DIR}'" | tee "${OUT_DIR}/log_opt1.txt"
column -t -s, "${OUT_DIR}/opt1_aqm_qos_comparison.csv" | head -n 15
```
**👉 CHỤP ẢNH #3 (`IMG-NS3-03_Run_Opt1_AQM_Terminal.png`)** hiển thị dòng `Completed 35 ns-3 scenario(s). Results saved to ...` + bảng số liệu CSV đầu.

```bash
# --- 5. CHẠY KỊCH BẢN 2: TỐI ƯU TCP WAN & MSS (60 lượt + tự xuất TimeSeries 1% loss) ---
./ns3 run "pharma_opt_scenario2_tcp_wan --mode=all --outDir='${OUT_DIR}'" | tee "${OUT_DIR}/log_opt2_all.txt"
```
**👉 CHỤP ẢNH #4 (`IMG-NS3-04_Run_Opt2_TCP_Terminal.png`)** hiển thị bảng `[ns-3] Completed 60 runs` + `Goodput | RTT | 10MB_Sync | Jain`.

```bash
# --- 6. VẼ 3 BIỂU ĐỒ PNG BÁO CÁO TRỰC TIẾP TỪ FILE CSV NS-3 THẬT ---
python3 ~/Desktop/Package_2_ns3_Simulation/ns3_simulation/plot_from_ns3_csv.py \
  --csv-dir "${OUT_DIR}" \
  --out-dir "${OUT_DIR}"

ls -lh "${OUT_DIR}/"
head -n 20 "${OUT_DIR}/flowmon_bufferbloat_fifo_load120.xml"
```
**👉 CHỤP ẢNH #5 (`IMG-NS3-05_Results_XML_CSV_PNG.png`)** hiển thị đủ `.csv`, `.xml` (`flowmon_*.xml`), `ns3_timeseries_*.csv` và 3 file `.png` vừa sinh ra.

> **Mẹo test nhanh 3 giây từng file trước khi chạy `--mode=all`:**
> - `./ns3 run "pharma_wan_baseline --mode=bufferbloat --loadPct=120 --outDir='${OUT_DIR}'"`
> - `./ns3 run "pharma_opt_scenario1_aqm_qos --scheme=FqCoDel --loadPct=120 --outDir='${OUT_DIR}'"`
> - `./ns3 run "pharma_opt_scenario2_tcp_wan --mode=single --tcpAlgo=Bbr --outDir='${OUT_DIR}'"`

---

## 4. Danh mục Ảnh & File Kết quả Cần Bàn giao lại cho Nhóm

Sau khi chạy xong trên Ubuntu VM, bạn gửi lại cho thành viên phụ trách tổng hợp báo cáo **toàn bộ 2 gói kết quả sau**:

### 4.1. Thư mục `results/` chứa Dữ liệu `ns-3` Thật (để thay vào Chương 4 báo cáo)
- `ns3_baseline_metrics.csv` (Baseline) + các file `flowmon_*.xml`
- `opt1_aqm_qos_comparison.csv` (Kịch bản 1)
- `ns3_opt2_tcp_wan_comparison.csv` (Kịch bản 2) + 3 file `ns3_timeseries_*.csv` & `ns3_flowmon_*.xml`
- **3 Biểu đồ PNG mới vẽ từ số liệu C++ thật (`plot_from_ns3_csv.py`):**
  1. `fig1_baseline_congestion_loss_brownout.png` $\rightarrow$ Chèn thành **Hình 4.2** trong Chương 4
  2. `fig2_opt1_aqm_qos_vs_cisco.png` $\rightarrow$ Chèn thành **Hình 4.3** trong Chương 4
  3. `fig3_opt2_bbr_vs_cubic_newreno.png` $\rightarrow$ Chèn thành **Hình 4.4** trong Chương 4

### 4.2. Thư mục `screenshots_to_capture/` (Ảnh Terminal Ubuntu chứng minh chạy thật)
1. `IMG-NS3-01_Build_Success.png` — Biên dịch 3 target C++ thành công (`0` errors)
2. `IMG-NS3-02_Run_Baseline_Terminal.png` — Chạy xong Kịch bản Baseline in tóm tắt `EXP-A`, `EXP-B`, `EXP-C`
3. `IMG-NS3-03_Run_Opt1_AQM_Terminal.png` — Chạy xong 35 cấu hình Kịch bản 1 + in mẫu CSV
4. `IMG-NS3-04_Run_Opt2_TCP_Terminal.png` — Chạy xong 60 lượt Kịch bản 2 + bảng tóm tắt `Goodput | RTT | Jain`
5. `IMG-NS3-05_Results_XML_CSV_PNG.png` — `ls -lh results/` thấy đủ CSV, XML `FlowMonitor`, `TimeSeries` và 3 file PNG mới + đoạn đầu 1 file `flowmon_*.xml`.

---

## 5. Mẹo Trả lời Nhanh Khi Hội đồng Hỏi Bạn (Thành viên `ns-3`)

1. **Tại sao có cả `plot_from_ns3_csv.py` và thư mục `results_python_reference/`?** $\rightarrow$ Mã nguồn C++ `.cc` dùng API nhân `ns-3` thật là **bản chạy chuẩn trên Ubuntu để lấy số liệu báo cáo**; các script Python DES viết tạm lúc phát triển trên Windows đã được gỡ khỏi gói chia sẻ để tránh nhầm lẫn, chỉ giữ lại `plot_from_ns3_csv.py` (để vẽ PNG từ CSV do `ns-3` C++ xuất ra) và `results_python_reference/` (để đối chiếu trực quan).
2. **Tại sao `PfifoFastQueueDisc` mặc định của Linux/ns-3 vẫn sụp đổ dù VoIP có `DSCP EF`?** $\rightarrow$ Vì bảng `priomap` mặc định của `PfifoFast` dựa trên **TOS RFC 1349 cũ** (4 bit `(tos >> 1) & 0xf`) chứ không giải mã **DSCP 6-bit (`RFC 4594`)**: giá trị `0xb8` (EF) rơi vào `Band 1` chung với `0x00` (Camera/Guest)! Cần có bộ lọc tùy chỉnh `PharmaQosPacketFilter` (giống `CM-VOIP` trên Cisco).
3. **Sửa lỗi `ACL-QOS-POS-COLD` rồi (`CiscoFixed`) sao POS vẫn trễ cao ở tải `120%`?** $\rightarrow$ Vì `HQ-SRV1` (`10.10.20.10`) phục vụ **cả** giao dịch thu ngân POS nhỏ (`450 B`) lẫn đồng bộ lô ERP lớn (`1360 B`) cùng chui vào `Band 1` (`CBWFQ 35%` Tail-Drop), gây **nghẽn đầu hàng đợi nội lớp (*Intra-class HoL Blocking*)**. Chỉ có **`FQ-CoDel` (`RFC 8290`)** tách 5-tuple DRR + ưu tiên *Sparse Flow* (`new_flows`) mới tách hẳn POS khỏi ERP Sync!
4. **Tại sao dùng `TCP BBR` lại phải đi kèm `FQ-CoDel` và `MSS 1360`?** $\rightarrow$ Nếu chạy `BBR` trên `FIFO` sâu chung với `CUBIC`, hai thuật toán tranh chấp mất công bằng (`Jain ~0.55–0.77`, `RTT ~250 ms`); ghép với **`FQ-CoDel`** đưa `Jain` lên **`~0.99+`** và giảm 70% RTT. Còn `MSS 1360` trên `MTU 1400` triệt tiêu phân mảnh IPv4 gây khuếch đại suy hao $2\times$ trên đường hầm GRE/IPsec.
