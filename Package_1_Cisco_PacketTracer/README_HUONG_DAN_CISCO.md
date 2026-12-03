# HƯỚNG DẪN TRỌN GÓI CHO THÀNH VIÊN 1: CISCO PACKET TRACER (CONTROL PLANE, ĐỊNH TUYẾN & BẢO MẬT)

> **Phạm vi phụ trách của bạn:** Dựng mới từ đầu mô hình **57 thiết bị / 64 liên kết** bằng `build_pharma_v2.js` (bản `v2.1` đã tích hợp sẵn toàn bộ **9 Hotfixes PT 9.0.0**) trên **Cisco Packet Tracer 9.0.0**, bấm chạy kiểm chứng **12 kịch bản (`T1..T12`)**, chụp đầy đủ **ảnh chụp màn hình nghiệm thu** gửi lại để ghép vào **Chương 4 Báo cáo** (`Bảng 4.2`).

---

## 1. Danh sách các file đã tinh gọn trong thư mục này

| Tệp / Thư mục | Vai trò | Khi nào dùng |
| :--- | :--- | :--- |
| `Pharma_Enterprise_Network_v2.pkt` | **File topology gốc sạch (57 thiết bị / 64 dây / 9 Hotfixes PT 9.0.0)** | **File CHÍNH** dùng để mở chạy test và chụp 15 ảnh. **KHÔNG `Ctrl+S` sau khi chạy bài sự cố!** |
| `build_pharma_v2.js` | Script dựng mới từ trang trắng (`v2.1`, chuẩn ES5) | Chỉ dùng nếu muốn dựng lại file `.pkt` mới hoàn toàn từ đầu |
| `auto_verify_part1_pt.js` | **Auto-Verify Phần 1** (`PRE + T8, T10, T11, T12, T1, T2`) $\rightarrow$ `verify_part1_report.txt` | Chạy kiểm chứng nhóm bài tĩnh + failover nhẹ (~1–2 phút, đã có tự chờ OSPF & retry ping) |
| `auto_verify_part2_pt.js` | **Auto-Verify Phần 2** (`T3, T4, T5, T6, T9, T7`) $\rightarrow$ `verify_part2_report.txt` | Chạy kiểm chứng nhóm failover nặng & DR (~1.5–3 phút, phải mở từ `.pkt` sạch) |
| `Huong_dan_kiem_thu_12_kich_ban_v2.md` | Kịch bản từng câu lệnh CLI chi tiết cho 12 bài `T1..T12` + Bảng tick | Tra cứu lệnh CLI & tiêu chuẩn pass từng bài khi chụp ảnh thủ công |
| `PT_cau_hinh_chi_tiet_v2.txt` | Toàn văn CLI 24 thiết bị mạng + cấu hình 5 máy chủ | Tra cứu nhanh mật khẩu, IP, ACL, cấu hình từng thiết bị |
| `PT_ke_hoach_IP_va_thiet_bi_v2.xlsx` | Bảng quy hoạch Excel 7 sheet (IP, VLAN, cổng cắm dây) | Tra cứu sơ đồ cổng đấu nối & công thức chia IP chi nhánh |
| `Thiet_ke_mang_doanh_nghiep_v2.md` | Tài liệu tóm tắt kiến trúc thiết kế v2 | Đọc nắm bức tranh tổng thể |
| `Thuyet_minh_chi_tiet_he_thong_va_tham_khao_thuc_te_v2.md` | Giải thích từng thiết bị trong 57 thiết bị & nguồn tham khảo thực tế | Chuẩn bị slide & trả lời vấn đáp trước hội đồng |
| `configs_v2/` (`24` file `.txt`) | Cấu hình Cisco IOS chuẩn hóa tách rời từng Router/Switch | Đối chiếu cấu hình từng máy khi kiểm tra lỗi |
| `screenshots_to_capture/` | Thư mục đích lưu **15 ảnh minh chứng** + `_CHECKLIST_DAT_TEN_ANH.txt` | Lưu đủ 15 ảnh theo đúng tên quy ước để ghép Chương 4 Báo cáo |

---

## 2. Giải thích Hệ thống để Bạn Nắm Vững & Bảo vệ trước Hội đồng

### 2.1. Thực tế tham khảo từ đâu? (Trả lời câu hỏi *"Thiết kế lấy từ đâu?"*)
- **Minh bạch học thuật:** Không có doanh nghiệp/chuỗi nhà thuốc thực tế nào (FPT Long Châu, Pharmacity, CVS...) công khai sơ đồ mạng chi tiết hay file cấu hình router nội bộ lên Internet.
- Do đó, mô hình này được thiết kế chuẩn theo phương pháp **Top-Down Network Design**, tổng hợp từ **4 nguồn chuẩn công khai**:
  1. **Cisco Validated Designs (CVD):** *Enterprise Campus 3.0 / ECNM* (tách khối Campus, Edge, SP, Management), *Collapsed Core 2-Tier* (`CORE1/2`), *Cisco SAFE*, *Unified Branch S/M/L* (`BR3` Small, `BR2` Medium, `BR1` Large), *Retail & PCI Profile*.
  2. **Pháp lý ngành Dược:** **Thông tư 02/2018/TT-BYT (GPP)** — bắt buộc máy thu ngân/bán lẻ liên thông dữ liệu Dược Quốc gia (`moh.gov.vn`); **Thông tư 36/2018/TT-BYT (GSP)** & **WHO TRS 961 Annex 9** — bắt buộc kho lạnh vắc-xin `+2..+8°C` có cảm biến tự ghi 24/7 và cảnh báo tức thì.
  3. **Bảo mật quốc tế:** **PCI-DSS v4.0** (tách `POS` khỏi văn phòng & Wi-Fi khách), **NIST SP 800-41r1** (tách `DMZ` đặt web `shop.pharma.vn`), **NIST SP 800-82r3** (tách OT/IoT/Camera).
  4. **Chuẩn giao thức mở:** `OSPFv2/v3`, `eBGP`, `IEEE 802.1Q`, `LACP 802.3ad`, `Rapid-PVST+`, `GRE over IPsec AES-256`, `SSHv2`, `TACACS+`.

### 2.2. Tại sao cần 9 VLAN chi nhánh & ~168 địa chỉ IP?
- **9 VLAN chuẩn hóa trên mỗi chi nhánh** (cộng thêm `VLAN 15 DMZ` và `VLAN 20 SERVER` tại HQ/DR):
  - `VLAN 10 (POS)`: Thu ngân/đơn thuốc (cô lập khỏi Internet, chỉ đi tới Server ERP `10.10.20.10` / `10.11.20.10`).
  - `VLAN 31 (COLD)`: Cảm biến kho lạnh GSP (tách riêng khỏi IoT thường vì yêu cầu pháp lý 24/7).
  - `VLAN 30 (IOT)` & `VLAN 80 (KIOSK)`: Thiết bị IoT cửa hàng & Kiosk tra cứu công cộng.
  - `VLAN 40 (OFFICE)`: PC dược sĩ trưởng, quản trị, kế toán (có Local DIA ra Internet trực tiếp).
  - `VLAN 50 (VOIP)`: Điện thoại IP 7960 (`voice vlan 50`, ưu tiên QoS `EF`).
  - `VLAN 60 (GUEST)`: Wi-Fi khách hàng (`Pharma-Guest`, chỉ ra Internet/DMZ, chặn 100% dải nội bộ).
  - `VLAN 70 (CAM)`: Camera an ninh & đầu ghi NVR (tránh nghẽn lưu lượng vào POS).
  - `VLAN 99 (MGMT)`: Lớp quản trị SSH/NTP/Syslog/SNMP và OSPF nội bộ giữa các thiết bị cặp.
- **Tại sao tới ~168 IP?** Vì hệ thống dùng **dải IP thật không trùng lặp** trên toàn bộ 7 phân khu (`57` thiết bị): mỗi router/switch có `Loopback0` quản trị (`10.255.x.x`), mỗi SVI HSRP tốn **3 IP** (Router1 + Router2 + Virtual IP `.1`), mỗi liên kết Point-to-Point tốn 1 subnet `/30` (`18` cặp `/30` cho WAN Public `203.0.113.x`, `198.51.100.x`, eBGP `192.0.2.x`, lõi HQ `10.254.0.x`, `14` đường hầm GRE `172.16.x.x`), cộng thêm IP tĩnh của 5 Server và IP cấp động cho 28 đầu cuối đại diện.

### 2.3. Giải phẫu nhanh 7 Phân khu (`57` thiết bị / `64` liên kết)
1. **Internet / ISP (`3` thiết bị):** `ISP-A` (`AS 100`), `ISP-B` (`AS 200`) peering **eBGP** với nhau tại `192.0.2.0/30` và `INET-SRV` (`8.8.8.8` — giả lập Public DNS + `moh.gov.vn` + web ngoài).
2. **Trụ sở chính HQ (`17` thiết bị, `AS 65001`):**
   - **Biên Dual-Hub:** `EDGE1` (Hub 1 nối `ISP-A`, `Tunnel101..104` `cost 10`) và `EDGE2` (Hub 2 nối `ISP-B`, `Tunnel201..204` `cost 50`) cùng chạy eBGP quảng bá khối Public PI `45.120.88.0/28` + Static NAT DMZ.
   - **Lõi Collapsed Core:** `CORE1` & `CORE2` (`3650-24PS`) ghép `LACP Po1`, đồng bộ HSRP Active trùng STP Root Bridge theo 2 nhóm VLAN (`115/100` track uplink) và chạy song song **IPv6 + `OSPFv3`**.
   - **Access & Server:** `ACC-SW1` (Office/VoIP), `ACC-SW2` (IoT/Guest/Cam), `SRV-SW` (Server/DMZ) bật `DHCP Snooping`, `DAI`, `Port-Security`, `BPDU Guard`; kèm `HQ-SRV1` (ERP/DHCP/DNS/TFTP), `HQ-SRV2` (AAA TACACS+/NTP/Syslog/Cold), `DMZ-WEB` (`shop.pharma.vn`).
3. **Site DR (`3` thiết bị, `AS 65002`):** `DR-R` (Dual-ISP, Hub 3 `Tunnel301..304` `cost 200`, nối HQ qua **Dual-DCI** `Tunnel10/20` `cost 20/25`), `DR-SW` và `DR-SRV` (`10.11.20.10`, ERP Replica + Backup DHCP dải `.40+` + Backup DNS).
4. **`BR1` Flagship Hạng L (`10` thiết bị, `Area 11`, `10.100.0.0/22`):** `BR1-R1/R2` (HSRP track WAN) + `BR1-SW1/2` ghép `LACP Po1` (mô hình vòng chữ U).
5. **`BR2` Chuẩn Hạng M (`7` thiết bị, `Area 12`, `10.100.4.0/22`):** `BR2-R1/R2` (HSRP track WAN) + `BR2-SW` tối ưu chi phí.
6. **`BR3` Nhỏ Hạng S (`7` thiết bị, `Area 13`, `10.100.8.0/22`):** `BR3-R` Dual-WAN + Local DHCP 8 pool (bán offline khi đứt 2 ISP) + Local DIA.
7. **`BR4` Kế thừa M&A (`10` thiết bị, `Area 14` + Legacy `192.168.40.0/23`):** Kết hợp nhánh mới (`BR4-GW`, `BR4-SW`) và kho dược cũ (`BR4-LEG-R 1941` + `BR4-LEG-SW 2950-24` chạy `PVST` & `RIPv2`) qua ranh giới L3 `VLAN 49` (`192.168.49.0/30`).

### 2.4. Những lỗi trước đây gặp phải — nay ĐÃ TÍCH HỢP SẴN vào `build_pharma_v2.js` (`v2.1`)
Các bản xuất `.pkt` cũ trước đây vừa thiếu 5 điểm audit v2 vừa chứa **4 nhóm lệnh không được Packet Tracer 9.0.0 hỗ trợ** (làm rớt toàn bộ OSPF trên GRE Tunnel, mất default route `0.0.0.0/0` và gãy `BR4-GW` RIPv2↔OSPF). Nay toàn bộ **9 bản sửa (`v2.1`)** đã được đưa thẳng vào file dựng gốc **`build_pharma_v2.js`** (và `configs_v2/`):
1. **`SRV-SW Fa0/1` (`ip dhcp snooping trust`):** Cho phép `HQ-SRV1` cấp DHCP cho toàn bộ HQ và BR1/BR2.
2. **`BR4-SW` cắm đúng 2 dây:** `BR4-OFF1 -> Fa0/11` (`VLAN 40`), `BR4-AP-GUEST -> Fa0/15` (`VLAN 60`).
3. **`BR4-GW` (`192.168.49.0/30` Area 14):** Đảm bảo tuyến hồi đáp TACACS+/NTP/Syslog về `BR4-LEG-R`.
4. **`ACL-QOS-POS-COLD` trên 9 Router `2911`:** Thu hẹp về 3 máy chủ (`10.10.20.10`, `10.10.20.11`, `10.11.20.10`, 6 dòng).
5. **`DR-SRV` DNS + `HQ-SRV2` 49 TACACS MGMT clients** + tự verify/retry cấp DHCP cho 18 đầu cuối & cấp nguồn lại 2 IP Phone `7960` (tự động thực thi trong `build_pharma_v2.js`!).
6. **Mở khóa OSPF trên 14 GRE Tunnels:** Bỏ `passive-interface default` + `no passive-interface Tunnel...` (PT 9.0.0 không nhận `Tunnel`), chuyển sang đặt `passive-interface` tường minh trên các cổng non-OSPF.
7. **Default Route WAN + Ưu tiên Hub 1 > Hub 2 > Hub 3:** Đặt static `0.0.0.0/0` + OSPF `default-information originate` (vì PT 9.0.0 BGP không có `default-originate`, OSPF không nhận `metric` sau `default-information originate`), kèm **`ip ospf cost 50`** trên `EDGE2 Gi0/1-2` và `CORE1/2 Gi1/0/2`.
8. **Chuẩn hóa `BR4-GW` RIPv2 ↔ OSPF:** Đổi sang đúng cú pháp PT 9.0.0 `redistribute rip metric 20 subnets` (bỏ `distribute-list 49 out rip`) và mở RIP trên `Gi0/2.49`.
9. **Làm sạch `CM-VOIP` (`no match protocol rtp`), `ensurePrivilegedExecForBuild()` & `OUT_PKT_PATH`:** Không còn gửi nhầm `end` ở User EXEC gây treo dịch tên miền khi build, và tự lưu đúng vào `Package_1_Cisco_PacketTracer/Pharma_Enterprise_Network_v2.pkt`.

---

## 3. Quy trình Thao tác Chuẩn cho AI / Người Vận Hành (Chống Lỗi & Chống Crash PT 9.0.0)

> **Trạng thái hiện tại:** File **`Pharma_Enterprise_Network_v2.pkt`** đã sẵn sàng (đã có 57 thiết bị, 64 dây, 24 cấu hình CLI, 5 Server, 5 TabletPC Wi-Fi và nguồn 2 IP Phone 7960).
> **Sản phẩm bắt buộc cho Báo cáo Chương 4:** **15 ảnh chụp màn hình** lưu trong `screenshots_to_capture/` (có thể đi thẳng sang **Bước 4 / Mục 5** để chụp ảnh, hoặc chạy thêm **Bước 3** để xuất log kiểm chứng tự động chia 2 phần).

### Quy tắc BẮT BUỘC trước mọi thao tác (tránh 100% lỗi lệch kết quả & treo PT)
1. **Bảo vệ bản `.pkt` sạch:** Chỉ nhấn `Ctrl+S` sau khi hoàn tất Bước 2 (kéo thiết bị & xóa sạch `main.js`). **TUYỆT ĐỐI KHÔNG bấm `Ctrl+S` sau khi chạy `auto_verify_part1_pt.js`, `auto_verify_part2_pt.js` hoặc các bài tắt nguồn ở Nhóm B.**
2. **Luôn mở phiên PT sạch giữa các pha nặng:** Sau mỗi lần chạy bài có **tắt nguồn thiết bị** (`T2` tắt `EDGE1`, `T3` tắt `CORE1`, `T7` tắt 4 node HQ, hoặc chạy xong `Part 1`/`Part 2`), bắt buộc **Đóng hẳn Packet Tracer $\rightarrow$ chọn `No` (KHÔNG lưu)** $\rightarrow$ mở lại `Pharma_Enterprise_Network_v2.pkt` sạch. *(Lý do: trên PT 9.0.0, bật lại nguồn `EDGE1` bằng script/GUI trên cùng phiên dễ bị treo GRE Tunnel khiến OSPF tụt về `2/7`.)*
3. **Chuẩn chờ hội tụ sau khi mở `.pkt`:** Ngay sau khi mở `Pharma_Enterprise_Network_v2.pkt`, luôn bấm **`Alt + D` (`Fast Forward Time`) 3–4 lần** (chờ ~3–5 giây thực giữa mỗi cú bấm nếu máy tải nặng) để đèn link chuyển xanh, Wi-Fi nối sóng và OSPF qua 14 GRE Tunnel lên đủ **`7/7 FULL`** trên `EDGE1`/`EDGE2`. *(Lưu ý: 1 chấm cam trên dây nối `CORE2 <-> SRV-SW` hoặc `ACC-SW` là trạng thái Blocking bình thường của STP chống loop Layer 2.)*
4. **Dọn sạch Script Module:** Nếu mở cửa sổ `Extensions -> Scripting -> Edit File Script Module`, luôn đảm bảo bấm **`Stop`** $\rightarrow$ xóa `main.js` (`-`) trước khi lưu bản `.pkt` sạch.

---

### Bước 1 (Bỏ qua nếu đã có `Pharma_Enterprise_Network_v2.pkt` — Chỉ dùng khi dựng lại từ trang trắng)
1. Mở **Cisco Packet Tracer 9.0.0** ở màn hình trắng (`File` $\rightarrow$ `New`).
2. Vào **`Extensions` $\rightarrow$ `Scripting` $\rightarrow$ `Edit File Script Module`** $\rightarrow$ tab `Script Engine` (`main.js`) $\rightarrow$ dán toàn bộ **`build_pharma_v2.js`** $\rightarrow$ bấm **`Run File`**.
3. Chờ ~25–35 giây tới khi popup **`Hoan tat dung Topology v2.1`** hiện ra $\rightarrow$ bấm **`OK`** $\rightarrow$ bấm **`Stop`** $\rightarrow$ xóa `main.js` (`-`) $\rightarrow$ nhấn **`Ctrl+S`** lưu đè vào `Package_1_Cisco_PacketTracer/Pharma_Enterprise_Network_v2.pkt`.

---

### Bước 2 (Chỉ làm 1 lần nếu file `.pkt` chưa có 5 TabletPC & nguồn 2 IP Phone 7960)
*(Nếu mở `Pharma_Enterprise_Network_v2.pkt` đã thấy đủ 5 TabletPC nối sóng Wi-Fi đứt nét và 2 đèn IP Phone xanh lá thì **bỏ qua Bước 2**, sang thẳng **Bước 3** hoặc **Bước 4**!)*

#### Thao tác 2A: Cắm cục nguồn (`IP_PHONE_POWER_ADAPTER`) cho 2 Điện thoại IP `7960`
1. Mở **`HQ-PHONE1`** (vùng **HQ**, dưới `ACC-SW1`) $\rightarrow$ tab **`Physical`** $\rightarrow$ kéo **`IP_PHONE_POWER_ADAPTER`** từ khung `MODULES` góc dưới trái thả vào lỗ cắm nguồn tròn trên thân máy.
2. Làm tương tự cho **`BR1-PHONE1`** (vùng **BR1**, dưới `BR1-SW1`).

#### Thao tác 2B: Kéo 5 `TabletPC-PT` vào 5 Phân khu và Đặt Đúng Tên (`Display Name`) + `SSID`
1. Chọn **`End Devices` $\rightarrow$ `End Devices` $\rightarrow$ `Tablet` (`TabletPC-PT`)**, kéo 5 chiếc thả ngay dưới 5 AP.
2. Nhấp từng chiếc $\rightarrow$ tab **`Config`**: đặt **`Display Name`** (mục `Global Settings`) và điền **`SSID`** (mục `Wireless0`, giữ `DHCP`) chính xác 100% theo bảng:

| STT | Phân khu | Đặt dưới AP | `Display Name` (Chính xác 100%) | `SSID` (`Config -> Wireless0`) | Dải IP DHCP (`VLAN 60`) |
| :-: | :--- | :--- | :--- | :--- | :--- |
| **1** | **HQ** | `HQ-AP-GUEST` | **`HQ-GUEST-TAB`** | `Pharma-Guest-HQ` | `10.10.60.20+` |
| **2** | **BR1** | `BR1-AP-GUEST` | **`BR1-GUEST-TAB`** | `Pharma-Guest-BR1` | `10.100.1.139+` |
| **3** | **BR2** | `BR2-AP-GUEST` | **`BR2-GUEST-TAB`** | `Pharma-Guest-BR2` | `10.100.5.139+` |
| **4** | **BR3** | `BR3-AP-GUEST` | **`BR3-GUEST-TAB`** | `Pharma-Guest-BR3` | `10.100.9.139+` |
| **5** | **BR4** | `BR4-AP-GUEST` | **`BR4-GUEST-TAB`** | `Pharma-Guest-BR4` | `10.100.13.139+` |

3. Bấm **`Alt+D` 3 lần** kiểm tra 5 đường sóng Wi-Fi đứt nét & 2 dây IP Phone xanh lá $\rightarrow$ đảm bảo `main.js` đã trống $\rightarrow$ nhấn **`Ctrl+S`** để khóa bản `.pkt` gốc sạch.

---

### Bước 3 (Tùy chọn kiểm chứng tự động — ĐÃ CHIA NHỎ 2 PHẦN ĐỂ KHÔNG CRASH)

> **Lưu ý cho AI:** Phải chạy **tách 2 phiên Packet Tracer độc lập** (đóng không Save giữa Phần 1 và Phần 2). Nếu chờ quá **5 phút** không thấy popup, đóng PT và mở lại `.pkt` sạch để chạy lại.

#### Pha 3A — Chạy Phần 1 (`auto_verify_part1_pt.js`: `PRE, T8, T10, T11, T12, T1, T2`)
1. Mở mới **`Pharma_Enterprise_Network_v2.pkt`** sạch $\rightarrow$ bấm **`Alt+D` 3–4 lần** (chờ ~4 giây).
2. Vào **`Extensions` $\rightarrow$ `Scripting` $\rightarrow$ `Edit File Script Module`** $\rightarrow$ tab `Script Engine` (`main.js`) $\rightarrow$ dán toàn bộ **`auto_verify_part1_pt.js`** $\rightarrow$ bấm **`Run File`**.
3. **Chờ 45 giây – 2.5 phút** (script tự chờ OSPF đủ `7/7`, chụp `IMG-PT-00_Toan_canh_57_thiet_bi.png`, chạy `PRE, T8, T10, T11, T12, T1, T2` và ghi `verify_part1_report.txt`).
4. Khi popup **`Ket qua Auto-Verify Phan 1`** hiện ra: chụp ảnh popup (dùng cho ảnh `02`) $\rightarrow$ bấm **`OK`** $\rightarrow$ bấm **`Stop`** $\rightarrow$ **Đóng hẳn Packet Tracer và chọn `No` (KHÔNG lưu!)**.

#### Pha 3B — Chạy Phần 2 (`auto_verify_part2_pt.js`: `T3, T4, T5, T6, T9, T7`)
1. Mở mới lại **`Pharma_Enterprise_Network_v2.pkt`** sạch $\rightarrow$ bấm **`Alt+D` 3–4 lần** (chờ ~4 giây).
2. Vào **`Extensions` $\rightarrow$ `Scripting` $\rightarrow$ `Edit File Script Module`** $\rightarrow$ dán toàn bộ **`auto_verify_part2_pt.js`** $\rightarrow$ bấm **`Run File`**.
3. **Chờ 1.5 – 3.5 phút** (script tự chờ OSPF đủ `7/7`, chạy nhóm failover nặng `T3, T4, T5, T6, T9, T7` và ghi `verify_part2_report.txt`).
4. Khi popup **`Ket qua Auto-Verify Phan 2`** hiện ra: bấm **`OK`** $\rightarrow$ bấm **`Stop`** $\rightarrow$ **Đóng hẳn Packet Tracer và chọn `No` (KHÔNG lưu!)**.

---

### Bước 4 (Công việc CHÍNH cho Báo cáo): Chụp đủ 15 Ảnh Minh chứng theo Mục 5
- Mở lại **`Pharma_Enterprise_Network_v2.pkt`** sạch $\rightarrow$ bấm **`Alt+D` 3–4 lần** $\rightarrow$ thực hiện tuần tự **Nhóm A (7 ảnh tĩnh)** rồi **Nhóm B (8 ảnh sự cố)** theo đúng quy tắc chờ & reset ở **Mục 5** bên dưới.

---

## 4. Hướng dẫn Tiền kiểm & Chạy 12 Kịch bản (`T1..T12`)

### 4.1. Thông tin đăng nhập thiết bị (khi mở CLI kiểm tra)
- **Console / Enable:** `admin` / `Admin@2026`, `enable` / `Cisco@2026`
- **SSHv2 qua TACACS+ (`HQ-SRV2`):** `netadmin` / `PharmaNet@2026` (fallback cục bộ khi sập `HQ-SRV2`: `admin` / `Admin@2026`)
- **Pre-Shared Key IPsec (chỉ để tra cứu):** `Pharma@2026` | **SNMP:** `PharmaRO` / `PharmaRW`

### 4.2. Quy tắc vàng khi thao tác Packet Tracer 9.0.0 để không sai kết quả
1. **Tiền kiểm (`Pre-flight Check`) trước `T1`:** Đảm bảo 5 AP Wi-Fi đều nối sóng tới 5 TabletPC, `HQ-OFF-PC1` nhận IP `10.10.40.20+`, `BR4-OFF1` nhận `10.100.13.11+`, `BR4-GUEST-TAB` nhận `10.100.13.139+`, `EDGE1` `show ip bgp summary` có state là số/Established, `CORE1` `show ip ospf neighbor` thấy đủ neighbors.
2. **Luôn chạy `ping -n 4` hoặc ping lại lần 2:** Gói ping đầu tiên có thể báo `Request timed out` do ARP/DAI hoặc dựng pha IKEv1/IPsec SA theo nhu cầu (*on-demand*).
3. **Bấm `Alt+D` (`Fast Forward Time`) `2–4` lần sau mọi thao tác ngắt cáp/tắt nguồn:** Vì PT 9.0.0 dùng bộ đếm OSPF mặc định trên Tunnel (`hello 10s / dead 40s`), bấm `Alt+D` **3–4 lần** giúp vượt qua 40s và hội tụ sang đường dự phòng ngay.
4. **CẢNH BÁO ĐẶC BIỆT Ở `T5`:** Khi test sập Switch `BR1-SW1`, hãy **tắt nguồn (Power OFF) `BR1-SW1`** trong tab `Physical` hoặc test đứt 1 cáp LACP bằng `shutdown Fa0/23`. **TUYỆT ĐỐI KHÔNG gõ `shutdown` lên `interface Port-channel1`** vì sẽ gây *Split-Brain L2* làm hai Router `BR1-R1` và `BR1-R2` đều lên Active!
5. **Khôi phục sạch sau từng bài test:** Mỗi bài test `T1..T12` trong `Huong_dan_kiem_thu_12_kich_ban_v2.md` đều có mục **Khôi phục** ở cuối. Hãy bật lại nguồn / `no shutdown` + bấm `Alt+D` x2 rồi mới qua test tiếp theo!

### 4.3. Tóm tắt nhanh 12 Kịch bản (`Chi tiết lệnh xem file Huong_dan_kiem_thu_12_kich_ban_v2.md`)
| Mã | Tên kịch bản | Thiết bị tác động | Điểm kiểm chứng cốt lõi |
| :---: | :--- | :--- | :--- |
| **`T1`** | Đứt WAN chính `BR3-R` | `BR3-R`: `shut Gi0/0` | `Tunnel1` rớt, `tracert 10.10.20.10` & `show ip route 0.0.0.0` đi thẳng `Tunnel2 -> EDGE2` (`172.16.2.9`, không vòng qua `DR-R`) |
| **`T2`** | Hỏng Hub 1 `EDGE1` | Power OFF `EDGE1` | `EDGE2` tiếp quản toàn bộ chi nhánh, `INET-SRV` vẫn vào được `http://shop.pharma.vn` (`45.120.88.10`) |
| **`T3`** | Hỏng Switch lõi `CORE1` | Power OFF `CORE1` | `CORE2` `show standby brief` lên **Active cả 8 VLAN**; `HQ-OFF-PC1` & `HQ-IOT-GW` ping `10.10.20.10` & `8.8.8.8` OK |
| **`T4`** | Hỏng WAN Active `BR1-R1` | `BR1-R1`: `shut Gi0/0` | `BR1-R1` HSRP rớt priority `105 -> 95`; `BR1-R2` chiếm `Active` cả **9 VLAN** tức thì |
| **`T5`** | Hỏng Switch `BR1-SW1` | Power OFF `BR1-SW1` (hoặc `shut Fa0/23`) | Cụm `BR1-SW2` (`BR1-OFF1`, Wi-Fi) vẫn chạy xuyên qua `BR1-R2` về `10.10.20.10` & `8.8.8.8` |
| **`T6`** | Mất cả 2 WAN `BR3-R` (Offline) | `BR3-R`: `shut Gi0/0-1` | `BR3-POS1`/`OFF1` `ipconfig /renew` vẫn nhận IP từ Local DHCP `BR3-R` (`show ip dhcp binding`) |
| **`T7`** | Sập toàn bộ Site HQ (`DC Disaster`) | Power OFF `EDGE1/2, CORE1/2` | Cả 4 nhánh chạy về Hub 3 `DR-R` (`Tunnel3`, `10.11.20.10`); `BR2-POS1` `renew` nhận dải `.40–.59` + DNS `DR-SRV` |
| **`T8`** | Kế thừa M&A `BR4` (`RIPv2 <-> OSPF`) | Không ngắt cáp (bình thường) | `CORE1/DR-R` có đủ `192.168.40.0/24`, `.41.0/24` và **`O IA 192.168.49.0/30`**; `BR4-LEG-PC1` ping 2 chiều HQ/DR/INET |
| **`T9`** | Không Blackhole & Spoke-Transit | `BR1-R1` & `BR1-R2`: `shut Gi0/0` | `CORE1/EDGE1` `show ip route 10.100.0.0` báo `% Network not in table`, `tracert` dừng tại `CORE1` |
| **`T10`** | Bảo mật Phân vùng, Split-DNS & DMZ | Bình thường (tất cả ON) | Guest chặn `10.10.20.10` + mở được `8.8.8.8` & `http://10.10.15.10`; `BR4` đúng VLAN sau vá dây; Split-DNS |
| **`T11`** | Dual-Stack IPv6 & `OSPFv3` Core HQ | Bình thường (`CORE1` ON) | `CORE1/2` `show ipv6 ospf neighbor` = `FULL`; `HQ-ADMIN-PC` ping `2001:DB8:10:20::10` & `::255::12` |
| **`T12`** | Quản trị FCAPS, L2, VoIP `7960` & QoS | Bình thường (`HQ-SRV2` ON) | `ssh -l netadmin 10.255.0.1` & `10.255.4.2`, Telnet FAIL, Control Plane VoIP (`VLAN 50` + `helper`), `ACL-QOS-POS-COLD` 6 dòng *(Data Plane VoIP đẩy sang `ns-3`)* |

---

## 5. HƯỚNG DẪN CẦM TAY CHỈ VIỆC CHỤP 15 ẢNH MINH CHỨNG (CHƯƠNG 4 BÁO CÁO)

Lưu toàn bộ ảnh chụp (`Win + Shift + S`, định dạng `.png` hoặc `.jpg` rõ nét) vào thư mục **`screenshots_to_capture/`** theo **đúng tên file** dưới đây.
*(Mẹo: Khi mở CLI của bất kỳ Router/Switch nào, nếu máy hỏi tài khoản thì gõ: Username: **`admin`**, Password: **`Admin@2026`**, sau đó gõ **`enable`**, Password: **`Cisco@2026`**).*

### 5.1. Nhóm A — 7 Ảnh Chụp Ngay ở Trạng Thái Bình Thường (KHÔNG Cần Tắt Thiết Bị / Ngắt Cổng)

> **Chuẩn bị trước khi chụp Nhóm A:** Mở **`Pharma_Enterprise_Network_v2.pkt`** sạch $\rightarrow$ bấm **`Alt+D` 3–4 lần** (chờ ~4 giây) $\rightarrow$ kiểm tra nhanh `EDGE1` `show ip ospf neighbor` thấy đủ **`7/7 FULL`** rồi chụp liên tiếp cả 7 ảnh sau trong cùng 1 phiên PT:

| STT | Tên file ảnh cần lưu | Cửa sổ cần mở & Câu lệnh gõ chính xác để chụp | Chi tiết PHẢI thấy rõ trong ảnh |
| :-: | :--- | :--- | :--- |
| **01** | `IMG-PT-00_Toan_canh_57_thiet_bi.png` | *(Đã có sẵn trong `screenshots_to_capture/` hoặc tự xuất khi chạy `auto_verify_part1_pt.js`!)* Thu zoom màn hình Logical Workspace chụp lại nếu vừa chỉnh bố cục. | Đủ 7 khung phân vùng màu, 57 thiết bị, 5 vạch sóng Wi-Fi đứt nét, đèn link xanh lá đồng bộ. |
| **02** | `IMG-PT-PATCH_Ket_qua_va_5_hotfix.png` | Mở ghép cửa sổ **CLI của `SRV-SW`** gõ `show ip dhcp snooping` cạnh bảng kết quả **`auto_verify_part1_pt.js`** (hoặc file `verify_part1_report.txt` / `verify_part2_report.txt`). | Trên `SRV-SW` thấy dòng `FastEthernet0/1` có **`Trusted = yes`** và bảng tổng kết kiểm thử tự động đạt chuẩn. |
| **03** | `IMG-PT-PRE_BGP_OSPF_AAA_San_sang.png` | Mở ghép 3 cửa sổ cạnh nhau:<br>1. **`EDGE1` (CLI):** gõ `show ip bgp summary`<br>2. **`CORE1` (CLI):** gõ `show ip ospf neighbor`<br>3. **`HQ-SRV2`:** mở tab `Services` $\rightarrow$ `AAA` | `EDGE1` có phiên BGP `203.0.113.1` trạng thái số (`Established`), `CORE1` thấy các neighbor `FULL`, `HQ-SRV2` thấy danh sách Clients TACACS+ (`49` mục). |
| **11** | `IMG-PT-T08_BR4_Legacy_RIP_OSPF.png` | Mở ghép 2 cửa sổ:<br>1. **`CORE1` (CLI):** gõ `show ip route`<br>2. **`BR4-LEG-PC1` (`Desktop -> Command Prompt`):** gõ `ping 10.10.20.10` và `ping 10.11.20.10` | Trên `CORE1` thấy đủ 3 tuyến `192.168.40.0/24`, `192.168.41.0/24`, **`192.168.49.0/30`**; trên `BR4-LEG-PC1` thấy `Reply from 10.10.20.10` & `10.11.20.10`. |
| **13** | `IMG-PT-T10_Security_SplitDNS_BR4.png` | Mở ghép 3 cửa sổ `Command Prompt`:<br>1. **`BR4-GUEST-TAB`:** gõ `ipconfig`, `ping -n 2 10.10.20.10` và `ping -n 2 8.8.8.8`<br>2. **`HQ-OFF-PC1`:** gõ `nslookup shop.pharma.vn`<br>3. **`INET-SRV`:** gõ `nslookup shop.pharma.vn` | `BR4-GUEST-TAB` có IP `10.100.13.139+`, ping `10.10.20.10` báo **`Request timed out`**, ping `8.8.8.8` báo **`Reply`**; `nslookup` nội bộ ra **`10.10.15.10`** còn từ `INET-SRV` ra **`45.120.88.10`**. |
| **14** | `IMG-PT-T11_IPv6_OSPFv3_DualStack.png` | Mở ghép 2 cửa sổ:<br>1. **`CORE1` (CLI):** gõ `show ipv6 ospf neighbor` và `show ipv6 route ospf`<br>2. **`HQ-ADMIN-PC` (`Command Prompt`):** gõ `ping 2001:DB8:10:20::10` và `ping 2001:DB8:10:255::12` | `CORE1` thấy neighbor OSPFv3 **`FULL`** và tuyến `2001:DB8:10:255::12/128`; `HQ-ADMIN-PC` ping IPv6 nhận **`Reply`** cả 2 đích. |
| **15** | `IMG-PT-T12_FCAPS_AAA_Phone7960_QoS.png` | Mở ghép 4 cửa sổ:<br>1. **`HQ-ADMIN-PC` (`Command Prompt`):** gõ `ssh -l netadmin 10.255.4.2` (Password: `PharmaNet@2026`)<br>2. **`EDGE1` (CLI):** gõ `show access-lists ACL-QOS-POS-COLD`<br>3. **`ACC-SW1` (CLI):** gõ `show vlan brief` *(hoặc mở `HQ-PHONE1` nếu đã lên IP)*<br>4. **`HQ-SRV2`:** mở tab `Services` $\rightarrow$ `SYSLOG` | Đăng nhập SSH thành công vào `BR4-LEG-R#`, `ACL-QOS-POS-COLD` có đúng **6 dòng**, `ACC-SW1` có **`VLAN 50 VOIP`** gán `Fa0/11` *(hiệu năng thoại Data Plane chứng minh bên `ns-3`)*, bảng `SYSLOG` có log. |

---

### 5.2. Nhóm B — 8 Ảnh Giả Lập Sự Cố (`T1..T7`, `T9`) — Quy Tắc Chờ & Reset Giữa Từng Ảnh

> **Quy tắc BẮT BUỘC cho AI / Người vận hành khi chụp Nhóm B:**
> - **Các ảnh chỉ `shutdown` cổng (`04, 07, 08, 09, 12`):** Làm cột **(1) Gây lỗi** $\rightarrow$ bấm **`Alt+D` x4** (chờ ~4 giây) $\rightarrow$ gõ lệnh cột **(2)** (nếu ping gói đầu timeout ARP thì chạy lại ping 1 lần) $\rightarrow$ chụp ảnh $\rightarrow$ làm cột **(3) `no shutdown` + `Alt+D` x3–4**.
> - **Các ảnh tắt nguồn thiết bị (`05: T02`, `06: T03`, `10: T07`):** Sau khi chụp ảnh xong, **KHÔNG bật lại nguồn để chạy tiếp trên cùng phiên PT** — hãy **Đóng hẳn Packet Tracer (chọn `No` — KHÔNG lưu) $\rightarrow$ mở lại `Pharma_Enterprise_Network_v2.pkt` sạch $\rightarrow$ bấm `Alt+D` x3–4** rồi mới chụp ảnh tiếp theo! *(Làm theo thứ tự: `04 -> 07 -> 08 -> 09 -> 12` trước trên 1 phiên sạch, sau đó làm 3 ảnh tắt nguồn `05 -> 06 -> 10`, mỗi ảnh 1 phiên `.pkt` sạch là nhanh và ít lỗi nhất.)*

| STT | Tên file ảnh cần lưu | (1) Thao tác giả lập sự cố (+ bấm `Alt+D` x4) | (2) Cửa sổ mở & Lệnh gõ để chụp ảnh | (3) Khôi phục / Reset sau khi chụp |
| :-: | :--- | :--- | :--- | :--- |
| **04** | `IMG-PT-T01_BR3_Failover_EDGE2.png` | Mở **CLI `BR3-R`** gõ:<br>`conf t`<br>`int Gi0/0`<br>`shutdown`<br>`end`<br>*(Bấm `Alt+D` 4 lần, chờ ~4s)* | 1. **`BR3-R` (CLI):** gõ `show ip ospf neighbor` và `show ip route 0.0.0.0`<br>2. **`BR3-OFF1` (`Command Prompt`):** gõ `tracert 10.10.20.10` và `ping 10.10.20.10` | Trên **CLI `BR3-R`** gõ:<br>`conf t`<br>`int Gi0/0`<br>`no shutdown`<br>`end`<br>*(Bấm `Alt+D` 3–4 lần)* |
| **05** | `IMG-PT-T02_EDGE1_Down_Web_DMZ.png` | *(Mở `.pkt` sạch + `Alt+D` x3)*<br>Mở **`EDGE1` $\rightarrow$ tab `Physical`** $\rightarrow$ bấm công tắc nguồn sang **OFF**.<br>*(Bấm `Alt+D` 4 lần, chờ ~4s)* | 1. Để cửa sổ `EDGE1 Physical` (đang tắt nguồn) ở góc trái.<br>2. Mở **`INET-SRV` $\rightarrow$ `Desktop` $\rightarrow$ `Web Browser`**, nhập URL: **`http://shop.pharma.vn`** (hoặc `http://45.120.88.10`) $\rightarrow$ bấm **Go** (hiện trang **`Pharma Online Portal`**). | **Đóng PT chọn `No` (KHÔNG lưu)** $\rightarrow$ mở lại `.pkt` sạch + `Alt+D` x3–4 trước khi sang ảnh tiếp. |
| **06** | `IMG-PT-T03_CORE1_Down_HSRP_8VLAN.png` | *(Mở `.pkt` sạch + `Alt+D` x3)*<br>Mở **`CORE1` $\rightarrow$ tab `Physical`** $\rightarrow$ kéo cục nguồn ở góc dưới trái ra (Power **OFF**).<br>*(Bấm `Alt+D` 4 lần, chờ ~4s)* | 1. **`CORE2` (CLI):** gõ `show standby brief` (thấy cả **8 VLAN `Vl15..Vl99` đều `Active`**).<br>2. **`HQ-OFF-PC1` (`Command Prompt`):** gõ `ping 10.10.20.10` và `ping 8.8.8.8` (đều `Reply`). | **Đóng PT chọn `No` (KHÔNG lưu)** $\rightarrow$ mở lại `.pkt` sạch + `Alt+D` x3–4 trước khi sang ảnh tiếp. |
| **07** | `IMG-PT-T04_BR1_HSRP_Track_95.png` | Mở **CLI `BR1-R1`** gõ:<br>`conf t`<br>`int Gi0/0`<br>`shutdown`<br>`end`<br>*(Bấm `Alt+D` 3–4 lần, chờ ~4s)* | 1. **`BR1-R1` (CLI):** gõ `show standby brief` (thấy Priority tụt còn **`95`**, State **`Standby`**).<br>2. **`BR1-R2` (CLI):** gõ `show standby brief` (thấy cả **9 VLAN đều `Active`**).<br>3. **`BR1-POS1` (`Command Prompt`):** gõ `tracert 10.10.20.10` (đi qua `10.100.0.3`). | Trên **CLI `BR1-R1`** gõ:<br>`conf t`<br>`int Gi0/0`<br>`no shutdown`<br>`end`<br>*(Bấm `Alt+D` 3–4 lần)* |
| **08** | `IMG-PT-T05_BR1_SW1_Down_LACP.png` | Mở **CLI `BR1-SW1`** gõ:<br>`conf t`<br>`int Fa0/23`<br>`shutdown`<br>`end`<br>*(Bấm `Alt+D` 2 lần — **KHÔNG** shut `Po1`!)* | 1. **`BR1-SW2` (CLI):** gõ `show etherchannel summary` (thấy `Po1(SU)` vẫn hoạt động qua `Fa0/24(P)`).<br>2. **`BR1-OFF1` (`Command Prompt`):** gõ `ping 10.10.20.10` và `ping 8.8.8.8` (đều `Reply`). | Trên **CLI `BR1-SW1`** gõ:<br>`conf t`<br>`int Fa0/23`<br>`no shutdown`<br>`end`<br>*(Bấm `Alt+D` 2 lần)* |
| **09** | `IMG-PT-T06_BR3_Offline_Local_DHCP.png` | Mở **CLI `BR3-R`** gõ:<br>`conf t`<br>`int range Gi0/0 - 1`<br>`shutdown`<br>`end`<br>*(Bấm `Alt+D` 2–3 lần)* | 1. **`BR3-POS1` (`Command Prompt`):** gõ `ipconfig /renew`, `ipconfig /all` (nhận `10.100.8.11+`) và `ping 10.100.8.1` (`Reply`).<br>2. **`BR3-R` (CLI):** gõ `show ip dhcp binding`. | Trên **CLI `BR3-R`** gõ:<br>`conf t`<br>`int range Gi0/0 - 1`<br>`no shutdown`<br>`end`<br>*(Bấm `Alt+D` 3–4 lần)* |
| **10** | `IMG-PT-T07_HQ_Disaster_DR_Takeover.png` | *(Mở `.pkt` sạch + `Alt+D` x3)*<br>Tắt nguồn (**Power OFF**) cả 4 thiết bị HQ: **`EDGE1`, `EDGE2`, `CORE1`, `CORE2`**.<br>*(Bấm `Alt+D` 4–5 lần, chờ ~5s)* | 1. **`BR2-POS1` (`Command Prompt`):** gõ `ipconfig /renew` (nhận IP dự phòng **`10.100.4.40+`**, DNS **`10.11.20.10`**) và `ping 10.11.20.10` (`Reply`).<br>2. **`BR2-POS1` (`Web Browser`):** mở **`http://dr-erp.pharma.vn`** (hoặc `http://10.11.20.10`) hiện trang **`Pharma ERP DR Replica`**. | **Đóng PT chọn `No` (KHÔNG lưu)** để giữ nguyên file `.pkt` sạch ban đầu. |
| **12** | `IMG-PT-T09_No_Blackhole_SpokeTransit.png` | Trên **CẢ 2 Router `BR1-R1` và `BR1-R2`** (CLI), lần lượt gõ:<br>`conf t`<br>`int Gi0/0`<br>`shutdown`<br>`end`<br>*(Bấm `Alt+D` 4 lần, chờ ~4s)* | 1. **`CORE1` (CLI):** gõ `show ip route 10.100.0.0` (hiện **`% Network not in table`**) và `show ip route ospf` (vẫn thấy `10.100.4.0/22`, `10.100.8.0/22`).<br>2. **`HQ-ADMIN-PC` (`Command Prompt`):** gõ `tracert 10.100.0.10` (dừng ngay tại `10.10.40.2` với `Destination host unreachable`). | Trên **CẢ 2 Router `BR1-R1` và `BR1-R2`** (CLI), gõ:<br>`conf t`<br>`int Gi0/0`<br>`no shutdown`<br>`end`<br>*(Bấm `Alt+D` 4 lần)* |

*(Ghi chú: Sau khi chụp xong đủ 15 ảnh lưu trong `screenshots_to_capture/`, đóng PT chọn `No` để file `Pharma_Enterprise_Network_v2.pkt` luôn giữ trạng thái gốc sạch.)*

---

## 6. Mẹo Trả lời Nhanh Khi Hội đồng Hỏi Bạn (Thành viên Cisco)

1. **Tại sao dùng `OSPF Multi-Area` mà không dùng `EIGRP`?** $\rightarrow$ Đảm bảo chuẩn mở đa hãng (`R-INH-02`), tránh khóa chặt Cisco (*vendor lock-in*); tách `Area 11..14` kèm `area range /22` triệt tiêu lỗi *Blackhole* và *Spoke-Transit* (`T9`).
2. **Tại sao không dùng `DMVPN` mà dùng `Static P2P GRE + IPsec`?** $\rightarrow$ Cisco Packet Tracer 9.0.0 hỗ trợ hạn chế `mGRE / NHRP / tunnel protection`, nên nhóm dùng **Static P2P GRE + Crypto Map (`AES-256/SHA/DH5`)** chạy thực nghiệm 100% được trên PT, còn **DMVPN Phase 3 + IKEv2** là lộ trình nâng cấp thực tế khi vượt quá 64 chi nhánh.
3. **Tại sao trong `T3` (sập `CORE1`) kết nối IPv6 gián đoạn?** $\rightarrow$ PT 9.0.0 trên Switch `3650` hạn chế HSRP cho IPv6 (`standby ipv6`), nên đồ án đặt gateway IPv6 tĩnh trỏ `CORE1 ::2` và ghi nhận minh bạch giới hạn này; trên thiết bị Catalyst 9300 thật chỉ cần bật HSRPv2/IPv6 là khắc phục hoàn toàn.
4. **Packet Tracer mạnh gì và thiếu gì nên phải bàn giao sang Thành viên 2 (`ns-3`)?** $\rightarrow$ Packet Tracer xuất sắc để kiểm chứng **cấu hình IOS, VLAN, định tuyến, ACL, NAT, HSRP, AAA** trên đủ 57 thiết bị; nhưng Packet Tracer **không** mô phỏng được tắc nghẽn hàng đợi theo tốc độ thực `Mbps`, *Bufferbloat*, mất gói xác suất `1%–5%` trên 4G, *FQ-CoDel* hay *TCP BBR* — đó là nhiệm vụ của **`ns-3`**!
