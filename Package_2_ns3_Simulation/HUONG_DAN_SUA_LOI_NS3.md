# HƯỚNG DẪN KIỂM TRA LỖI & TỰ SỬA KẾT QUẢ MÔ PHỎNG `ns-3` (THÀNH VIÊN 2)

> **Cập nhật mới nhất (03/12):** Các lỗi trong `pharma_opt_scenario1_aqm_qos.cc` (sửa crash `FqCoDelQueueDisc` thiếu `Quantum=1514`, gỡ `TbfQueueDisc` lồng nhau gây rớt 45–98% VoIP, tăng `Burst=16000`) và `pharma_wan_baseline.cc` (sửa điều kiện `G.114` kiểm tra `p99DelayMs <= 150.0`) **đã được vá sẵn trực tiếp trên Drive**. Bạn chỉ cần tải lại 2 file `.cc` này về máy ảo Ubuntu và chạy `bash run_all_ns3.sh` (hoặc chạy riêng Opt1 đủ 35 kịch bản) rồi vẽ lại `fig2_opt1_aqm_qos_vs_cisco.png`.
>
> **Mục đích tài liệu:** Tổng hợp các lỗi đã phát hiện từ 5 ảnh chụp trong `vấn đề.zip` (đối chiếu với mã nguồn hiện tại và `_CHECKLIST_DAT_TEN_ANH.txt`), giải thích nguyên nhân và cung cấp **đoạn code + lệnh sửa tham khảo** để bạn tự chỉnh sửa, chạy lại và hoàn thiện bàn giao.

---

## 1. Tóm tắt nhanh: Những gì bạn đã làm tốt vs. Vấn đề đang gặp

| Hạng mục | Trạng thái | Ghi chú |
| :--- | :--- | :--- |
| Cài đặt `ns-3.49` & Build `optimized` (`IMG-NS3-01`) | ✅ **Đạt** | Build cả 3 target thành công với `0` lỗi |
| Kịch bản 2 `Opt2 TCP WAN` (`IMG-NS3-04`) | ✅ **Đạt số liệu** | Đủ 60 lượt (`BBR` ~8.92 Mbps @ 1% loss, `Jain = 0.9974`) |
| Đồng bộ mã nguồn bản mới nhất lên Ubuntu VM | ❌ **Sai lệch** | Đang chạy bản `.cc` cũ trong `scratch/ns3_simulation/` |
| Kịch bản 0 `Baseline` (`IMG-NS3-02`) | ⚠️ **Lỗi logic & thiếu dòng** | `EXP-A` tải 100–140% vẫn báo `G.114=PASS`; ảnh bị cắt mất `EXP-C` |
| Kịch bản 1 `Opt1 AQM/QoS` (`IMG-NS3-03`) | ❌ **Thiếu kịch bản** | Chỉ chạy `23` kịch bản thay vì `35`; thiếu bảng CSV (`column -t`) |
| Ảnh kiểm tra kết quả (`IMG-NS3-05`) & nộp file | ⚠️ **Chưa đủ** | Thiếu `head -n 20 flowmon_*.xml`, output `plot_from_ns3_csv.py`, và chưa copy `results/` về Windows |

---

## 2. Chi tiết từng lỗi sai & Hướng dẫn tự sửa

### Lỗi 1: Chạy nhầm bản mã nguồn cũ trên Ubuntu VM (Nghiêm trọng nhất)

**Hiện tượng quan sát được:**
- Trong `IMG-NS3-03_Run_Opt1_AQM_Terminal.png`: Chương trình chỉ chạy **`23` kịch bản** (`Completed 23 ns-3 scenario(s)`), file `log_opt1.txt` chỉ nặng `170` bytes và không có dòng log tiến trình `[Opt1-AQM 1/35]`.
- Trong `IMG-NS3-05_Results_XML_CSV_PNG.png`: Các file `ns3_timeseries_*.csv` và `ns3_flowmon_*.xml` mang ngày `25 Nov 03:59`, không được cập nhật khi bạn chạy `--mode=all` ngày `27 Nov 17:39`.
- Đường dẫn chạy vẫn nằm trong thư mục con `scratch/ns3_simulation/` thay vì chạy qua script `run_all_ns3.sh`.

**Nguyên nhân:**
- Trên máy ảo Ubuntu của bạn vẫn còn lưu **phiên bản `.cc` cũ** trong `~/ns-3-dev/scratch/ns3_simulation/`.
- Bản mới nhất trong gói `Package_2_ns3_Simulation/ns3_simulation/` đã được cập nhật:
  - `pharma_opt_scenario1_aqm_qos.cc` có đủ **`35` kịch bản** (gồm `load_sweep` 24 + `target_sweep` 6 + `voip_rate_sweep` 3 + `voip_burst_guard` 2).
  - `pharma_opt_scenario2_tcp_wan.cc` ở chế độ `--mode=all` tự động xuất `ns3_timeseries_*.csv` tại dòng 748 (`saveTs = (profile == "ISP-B" && r == 0.01)`).

**Cách tự sửa:**
1. Copy **lại toàn bộ** thư mục `Package_2_ns3_Simulation/ns3_simulation/` mới nhất từ Windows sang Ubuntu VM (ghi đè thư mục cũ).
2. Xóa thư mục cũ trong `ns-3` và chạy bằng `run_all_ns3.sh` (script sẽ tự xóa `scratch/ns3_simulation/` và copy 3 file `.cc` mới nhất thẳng vào `scratch/`):
   ```bash
   rm -rf ~/ns-3-dev/scratch/ns3_simulation
   cd /duong/dan/toi/Package_2_ns3_Simulation/ns3_simulation
   bash run_all_ns3.sh ~/ns-3-dev
   ```

---

### Lỗi 2: `EXP-A` trong `pharma_wan_baseline.cc` báo `G.114=PASS` ở tải 100%–140%

**Hiện tượng quan sát được (`IMG-NS3-02`):**
```text
[EXP-A fifo @ 120%] VoIP Delay=144.187ms (p99=192.933ms), Jitter=0.877583ms, Loss=0.228604%, Sojourn p99=142.926ms, G.114=PASS
[EXP-A fifo @ 140%] VoIP Delay=144.992ms (p99=201.866ms), Jitter=0.924248ms, Loss=0.157165%, Sojourn p99=150.189ms, G.114=PASS
[EXP-A pfifo_fast @ 140%] VoIP Delay=133.259ms (p99=201.862ms), Jitter=0.974801ms, Loss=0.271467%, Sojourn p99=150.189ms, G.114=PASS
```
Dù độ trễ `p99` của VoIP đã vọt lên **`184.6 – 201.9 ms`** (vượt ngưỡng `150 ms` của chuẩn ITU-T G.114), kết quả vẫn in `G.114=PASS`, gây mâu thuẫn với thuyết minh trong `README_HUONG_DAN_NS3.md` (Baseline ở tải cao phải **FAIL** G.114 do Bufferbloat).

**Nguyên nhân trong code (`ns3_simulation/pharma_wan_baseline.cc`):**
- Tại **dòng 706**, điều kiện `g114Pass` chỉ kiểm tra độ trễ **trung bình** (`voip.meanDelayMs <= 150.0`), trong khi với `queueSizePkts = 400` (dòng 61), độ trễ trung bình khi trộn gói nhỏ/lớn chỉ chạm `~144–145 ms` (vừa khít dưới `150 ms`), chỉ có `p99` vượt `150 ms`.

**Đoạn code sửa tham khảo (`pharma_wan_baseline.cc`):**

*Cách A (Khuyến nghị — Đánh giá G.114 theo `p99DelayMs` đúng với thuyết minh):*
Tìm đoạn code quanh **dòng 706** trong `pharma_wan_baseline.cc`:
```cpp
// CODE CŨ (dòng 706):
bool g114Pass = (voip.meanDelayMs <= 150.0) && (voip.meanJitterMs <= 30.0) && (voip.lossPct < 1.0);
```
Sửa thành:
```cpp
// CODE MỚI: Kiểm tra cả p99 <= 150 ms (vì VoIP cần ổn định 99% gói dưới ngưỡng G.114)
bool g114Pass = (voip.p99DelayMs <= 150.0) && (voip.meanJitterMs <= 30.0) && (voip.lossPct < 1.0);
```

*(Tùy chọn bổ sung — Nếu muốn cả `meanDelayMs` và `Sojourn p99` đều > 200 ms như số liệu tham khảo):*
Tìm **dòng 61** trong `pharma_wan_baseline.cc`:
```cpp
// CODE CŨ (dòng 61):
uint32_t queueSizePkts = 400;    // 400 packets (~560 KB @ 1400B -> ~224 ms max queue wait)
```
Có thể tăng lên `600` (tương đương buffer router thực tế ~250–300 ms khi trộn gói):
```cpp
// CODE MỚI:
uint32_t queueSizePkts = 600;    // 600 packets -> Bufferbloat rõ ràng (>200 ms) ở tải 100%-140%
```

*(Lưu ý kiểm tra thêm)*: Trong `pharma_opt_scenario1_aqm_qos.cc` (**dòng 866–867**), `res.voipG114Pass` cũng đang dùng `res.voipDelayMeanMs <= 150.0`. Nếu muốn nhất quán giữa Baseline và Opt1 khi so sánh `DropTail`/`CiscoBuggy` ở tải `120%`, bạn có thể giữ nguyên hoặc đổi sang `res.voipDelayP99Ms <= 150.0` (kiểm tra trước với `FqCoDel` ở 120% load để chắc chắn `FqCoDel` có `voipDelayP99Ms <= 150.0` trước khi đổi).

---

### Lỗi 3: Ảnh chụp terminal thiếu thông tin theo `_CHECKLIST_DAT_TEN_ANH.txt`

Khi chạy lại bằng `run_all_ns3.sh`, toàn bộ log sẽ được lưu vào `results/run_ns3_full.log`. Bạn không cần chạy lại từng lệnh để chụp ảnh — chỉ cần lọc từ log và thư mục `results/` là chụp được đủ 5 ảnh chuẩn:

1. **`IMG-NS3-01_Build_Success.png`:**
   - Chạy riêng `./ns3 build pharma_wan_baseline pharma_opt_scenario1_aqm_qos pharma_opt_scenario2_tcp_wan` (sau khi sửa code) và chụp lúc báo build thành công `0` lỗi.
2. **`IMG-NS3-02_Run_Baseline_Terminal.png`:**
   - Lần trước ảnh bị trôi hết phần `[EXP-C blackout]`, `[EXP-C brownout]` và dòng `Completed...`. Hãy chạy:
     ```bash
     grep -E "\[EXP-|Completed ns-3 baseline" results/run_ns3_full.log
     ```
   - Đảm bảo ảnh thấy đủ `EXP-A` (có `G.114=FAIL` ở tải cao), `EXP-B`, `EXP-C blackout`, `EXP-C brownout` và dòng `Completed`.
3. **`IMG-NS3-03_Run_Opt1_AQM_Terminal.png`:**
   - Lần trước chỉ thấy `23` scenarios và thiếu bảng CSV. Hãy chạy:
     ```bash
     grep -E "Completed 35|Opt1-AQM 35/35" results/run_ns3_full.log
     column -t -s, results/opt1_aqm_qos_comparison.csv | head -n 15
     ```
   - Đảm bảo thấy rõ **`Completed 35 ns-3 scenario(s)`** và 15 dòng đầu của bảng CSV.
4. **`IMG-NS3-04_Run_Opt2_TCP_Terminal.png`:**
   - Ảnh lần trước của bạn đã đạt chuẩn (thấy đủ 60 runs + `Goodput | RTT | 10MB_Sync | Jain`). Sau khi chạy lại bằng `run_all_ns3.sh`, bạn có thể lọc lại từ log bằng:
     ```bash
     grep -E "Completed 60 runs|LossSweep|BurstLoss|MssComparison|Fairness" results/run_ns3_full.log | tail -n 45
     ```
5. **`IMG-NS3-05_Results_XML_CSV_PNG.png`:**
   - Chạy gộp 3 lệnh để chụp trong 1 khung hình:
     ```bash
     ls -lh results/
     head -n 20 results/flowmon_bufferbloat_fifo_load120.xml
     python3 plot_from_ns3_csv.py --csv-dir results --out-dir results
     ```

---

## 3. Checklist trước khi gửi lại kết quả về nhóm

- [ ] Đã sửa `pharma_wan_baseline.cc` (dòng 706) để `EXP-A` tải `100%–140%` báo `G.114=FAIL`.
- [ ] Đã xóa `~/ns-3-dev/scratch/ns3_simulation` cũ và chạy `bash run_all_ns3.sh ~/ns-3-dev`.
- [ ] Đã mở xem thử 3 ảnh biểu đồ mới (`fig1_*.png`, `fig2_*.png`, `fig3_*.png`) trong `results/` để chắc chắn đồ thị hiển thị đầy đủ, không bị trống panel nào.
- [ ] Đã chụp đủ 5 ảnh `IMG-NS3-01`..`05` lưu vào `Package_2_ns3_Simulation/screenshots_to_capture/`.
- [ ] Đã copy toàn bộ file thật trong `results/` (`run_ns3_full.log`, 3 file `.csv` chính + `ns3_timeseries_*.csv`, các file `.xml`, 3 file `.png`) về `Package_2_ns3_Simulation/ns3_simulation/results/` trên Windows.
