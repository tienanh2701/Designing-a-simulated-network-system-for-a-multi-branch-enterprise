# THUYẾT MINH CHI TIẾT HỆ THỐNG MẠNG DOANH NGHIỆP CHUỖI NHÀ THUỐC & DƯỢC PHẨM (v2) — VAI TRÒ TỪNG THIẾT BỊ VÀ CƠ SỞ THAM CHIẾU THỰC TẾ

> **Bộ tài liệu kỹ thuật đi kèm trong dự án:**
> - Kiến trúc tổng thể & Kịch bản kiểm thử: [Thiet_ke_mang_doanh_nghiep_v2.md](./Thiet_ke_mang_doanh_nghiep_v2.md)
> - Bảng quy hoạch IP, VLAN, Đấu nối cổng & Kiểm thử (Excel 7 sheets): [PT_ke_hoach_IP_va_thiet_bi_v2.xlsx](./PT_ke_hoach_IP_va_thiet_bi_v2.xlsx)
> - Cấu hình CLI đầy đủ 24 thiết bị & 5 Server: [PT_cau_hinh_chi_tiet_v2.txt](./PT_cau_hinh_chi_tiet_v2.txt) và thư mục [configs_v2](./configs_v2/)
> - Script dựng tự động Cisco Packet Tracer 9.0.0: [build_pharma_v2.js](./build_pharma_v2.js)

---

## Mục lục

1. [Chương 1: Bối cảnh Nghiệp vụ Chuỗi Dược phẩm & Ý tưởng Thiết kế Tổng thể](#chương-1-bối-cảnh-nghiệp-vụ-chuỗi-dược-phẩm--ý-tưởng-thiết-kế-tổng-thể)
2. [Chương 2: Các Mô hình Kiến trúc, Pháp lý Ngành Dược & Tiêu chuẩn Quốc tế Tham khảo](#chương-2-các-mô-hình-kiến-trúc-pháp-lý-ngành-dược--tiêu-chuẩn-quốc-tế-tham-khảo)
3. [Chương 3: Giải phẫu Chi tiết Vai trò Từng Nhóm & Toàn bộ 57 Thiết bị trên Sơ đồ](#chương-3-giải-phẫu-chi-tiết-vai-trò-từng-nhóm--toàn-bộ-57-thiết-bị-trên-sơ-đồ)
   - [3.1. Nhóm 11 Thiết bị Trung tâm (ISP, Biên WAN HQ, Lõi HQ, Truy cập/Server HQ & Site DR)](#31-nhóm-11-thiết-bị-trung-tâm-isp-biên-wan-hq-lõi-hq-truy-cậpserver-hq--site-dr)
   - [3.2. Nhóm 13 Thiết bị Mạng tại 4 Chi nhánh Đặc thù (BR1–BR4 & Cụm Kế thừa M&A)](#32-nhóm-13-thiết-bị-mạng-tại-4-chi-nhánh-đặc-thù-br1br4--cụm-kế-thừa-ma)
   - [3.3. Nhóm 5 Máy chủ & Cơ chế Split-Horizon DNS / Split-Scope DHCP](#33-nhóm-5-máy-chủ--cơ-chế-split-horizon-dns--split-scope-dhcp)
   - [3.4. Nhóm 28 Thiết bị Đầu cuối (8 Nhóm Nghiệp vụ)](#34-nhóm-28-thiết-bị-đầu-cuối-8-nhóm-nghiệp-vụ)
4. [Chương 4: Cơ chế Vận hành, Bảo mật Phân vùng, QoS, Quản trị Tập trung & Lưu ý Kiểm toán](#chương-4-cơ-chế-vận-hành-bảo-mật-phân-vùng-qos-quản-trị-tập-trung--lưu-ý-kiểm-toán)
5. [Chương 5: Danh mục Tài liệu Tham khảo Thực tế (Cisco, Pháp lý Ngành Dược, IETF RFC & IEEE)](#chương-5-danh-mục-tài-liệu-tham-khảo-thực-tế-cisco-pháp-lý-ngành-dược-ietf-rfc--ieee)

---

## Chương 1: Bối cảnh Nghiệp vụ Chuỗi Dược phẩm & Ý tưởng Thiết kế Tổng thể

### 1.1. Đặc thù nghiệp vụ Chuỗi Nhà thuốc & Dược phẩm
Khác với một mạng văn phòng hành chính thông thường, hệ thống mạng của một **Chuỗi Nhà thuốc & Dược phẩm** (vận hành phân tán giữa **Trụ sở chính HQ**, **Trung tâm Dự phòng Thảm họa DR** và hệ thống **Chi nhánh bán lẻ – kho dược**) phải giải quyết đồng thời bốn bài toán khắt khe trên cùng một mặt bằng vật lý:

1. **Giao dịch bán lẻ & Liên thông Dược Quốc gia theo thời gian thực (`VLAN 10 POS`):** Hàng trăm giao dịch quét mã vạch, kiểm tra đơn thuốc, thanh toán thẻ và xuất hóa đơn diễn ra liên tục tại quầy; máy POS kết nối thường trực về máy chủ ERP `HQ-SRV1` (`10.10.20.10`) hoặc `DR-SRV` (`10.11.20.10`). Bất kỳ sự gián đoạn đường truyền nào đều ảnh hưởng trực tiếp tới doanh thu và nghĩa vụ liên thông dữ liệu thuốc.
2. **Giám sát chuỗi cung ứng lạnh 24/7 (`VLAN 31 COLD`):** Kho lạnh bảo quản vắc-xin, sinh phẩm và thuốc đặc trị (`+2°C` đến `+8°C`) bắt buộc ghi nhận và truyền cảnh báo nhiệt độ tự động liên tục về máy chủ giám sát `HQ-SRV2` (`10.10.20.11`) và `DR-SRV`, đồng thời không được phép tiếp xúc với mạng công cộng hay thiết bị văn phòng thông thường.
3. **Đa dạng dịch vụ nhạy cảm trên cùng hạ tầng chi nhánh:** Dược sĩ tư vấn qua điện thoại IP (`VLAN 50 VOIP`) cần độ trễ cực thấp; Kiosk tra cứu công cộng (`VLAN 80 KIOSK`), cảm biến IoT chung (`VLAN 30 IOT`) và Camera an ninh (`VLAN 70 CAM`) tiềm ẩn rủi ro bảo mật phần cứng nhúng hoặc chiếm dụng băng thông lớn; Wi-Fi miễn phí cho khách (`VLAN 60 GUEST`) phải hoàn toàn tách biệt khỏi nội bộ; trong khi cổng thương mại điện tử đặt thuốc `shop.pharma.vn` đặt tại `DMZ-WEB` (`10.10.15.10`, `VLAN 15 DMZ`) phải mở ra Internet nhưng không thể trở thành bàn đạp tấn công vào máy chủ ERP.
4. **Tốc độ mở rộng chuỗi nhanh và bài toán sáp nhập (M&A):** Chuỗi nhà thuốc thường xuyên mở mới hàng loạt điểm bán ở nhiều quy mô (Flagship lớn, cửa hàng tiêu chuẩn, quầy nhỏ tối ưu chi phí) và sáp nhập các kho dược/cửa hàng cũ vốn đang chạy thiết bị lỗi thời với quy hoạch IP không đồng nhất.

### 1.2. Ý tưởng Kiến trúc Tổng thể Phiên bản v2
Toàn hệ thống gồm **57 thiết bị** (**24 thiết bị mạng**, **5 máy chủ**, **28 thiết bị đầu cuối đại diện**) đấu nối qua **64 liên kết vật lý**, chia thành **7 phân vùng** rõ ràng và chuẩn hóa **9 VLAN chi nhánh**:

1. **Kiến trúc phân cấp đa chi nhánh & Tách biệt Internet công cộng:**
   - Hai nhà mạng độc lập `ISP-A` (`AS 100`) và `ISP-B` (`AS 200`) trao đổi tuyến công cộng qua **eBGP** tại `192.0.2.0/30` (không dùng chung OSPF với doanh nghiệp như nhiều mô hình lab sơ sài). Máy chủ giả lập Internet `INET-SRV` (`8.8.8.8/24`) cung cấp dịch vụ Public DNS + HTTP kiểm chứng thực tế.
   - `HQ` (`AS 65001`, `10.10.0.0/16`) và `DR` (`AS 65002`, `10.11.20.0/24` & `10.11.99.0/24`) sở hữu dải Public độc lập nhà mạng (PI) `45.120.88.0/28` để công khai DMZ và giữ toàn bộ IP nội bộ `10.x.x.x` bên trong mạng phủ GRE over IPsec (`OSPF Multi-Area`).
2. **Phân hạng chi nhánh theo mô hình L / M / S và Brownfield Kế thừa (Legacy M&A):**
   - **`BR1` — Flagship L (`10.100.0.0/22`, `OSPF Area 11`):** Dự phòng kép toàn diện dạng vòng chữ U cả Router (`BR1-R1`, `BR1-R2` HSRP Track WAN) và cặp Access Switch (`BR1-SW1`, `BR1-SW2` nối `LACP Po1`), phù hợp nhà thuốc trung tâm doanh thu cao.
   - **`BR2` — Chuẩn M (`10.100.4.0/22`, `OSPF Area 12`):** Hai Router `BR2-R1`, `BR2-R2` chạy HSRP Track WAN nối xuống 1 Switch `BR2-SW`, dùng Dual DHCP Helper (`10.10.20.10` & `10.11.20.10`) để tối ưu chi phí Switch nhưng vẫn bảo đảm dự phòng WAN/Router.
   - **`BR3` — Nhỏ S (`10.100.8.0/22`, `OSPF Area 13`):** Tối ưu CAPEX với 1 Router Dual-WAN `BR3-R` + 1 Switch `BR3-SW`, tích hợp **8 pool Local DHCP Server** và **Local DIA** giúp quầy thu ngân bán hàng offline bình thường khi đứt cả hai đường truyền WAN.
   - **`BR4` — Site Kế thừa M&A (`10.100.12.0/22`, `OSPF Area 14` <-> `RIPv2 192.168.40.0/23`):** Kết hợp quầy bán lẻ chuẩn mới (`BR4-GW`, `BR4-SW`) với kho dược cũ sáp nhập (`BR4-LEG-R` `1941` + `BR4-LEG-SW` `2950-24` chạy `PVST` và `RIPv2` với IP tĩnh), chứng minh khả năng tích hợp hạ tầng cũ mà không cần đập đi làm lại.
3. **Dual-Hub HQ + Hub 3 DR & Dual-DCI (Khắc phục lỗi thiết kế v1):**
   - Bản tham khảo `v1` chỉ đặt 1 Hub VPN tại HQ (`EDGE1`) và đẩy toàn bộ dự phòng sang `DR-R`, khiến khi `EDGE1` hỏng mọi lưu lượng chi nhánh về HQ phải đi vòng qua DR (*hairpinning*) trên một cổng duy nhất của `DR-R`.
   - Phiên bản `v2` nâng cấp HQ thành **Dual-Hub thực thụ**: **Hub 1 `EDGE1`** (`Tunnel101..104`, OSPF `cost 10`), **Hub 2 `EDGE2`** ngay tại HQ (`Tunnel201..204`, `cost 50`), và **Hub 3 `DR-R`** (`Tunnel301..304`, `cost 200`, nâng cấp lên Dual-ISP). Đồng bộ HQ <-> DR chạy qua **Dual-DCI** (`Tunnel10` qua `ISP-A` `cost 20`, `Tunnel20` qua `ISP-B` `cost 25`).

### 1.3. Giải trình 4 Trụ cột Thiết kế theo Yêu cầu Đề bài

| Trụ cột yêu cầu | Cơ chế kỹ thuật triển khai cụ thể trong thiết kế v2 |
| :--- | :--- |
| **1. Tính Thực tế** | Tách biệt hoàn toàn eBGP ISP (`AS 100`/`200`) khỏi mạng nội bộ; quảng bá dải Public PI `45.120.88.0/28` (không rò rỉ `10.x` ra Internet); Static NAT DMZ + Split-Horizon DNS cho `shop.pharma.vn`; Local DIA (`ACL-NAT-DIA`) cho Guest/Office giảm tải VPN; `PM-WAN-QOS` (LLQ `20%` VoIP, CBWFQ `35%` POS/COLD); bảo mật L2 (`DHCP Snooping no option 82`, `DAI`, `Port-Security`) và quản trị tập trung (`SSHv2`, `AAA TACACS+`, `NTP`, `Syslog`, `SNMP`). |
| **2. Tính Mở rộng** | Thiết kế HQ dạng khối Module (dễ gắn thêm tầng/cụm Server vào `CORE1/2`); cấp phát Supernet theo công thức `10.100.(4 × (n-1)).0/22` (`n = 1..64`) hỗ trợ tới **64 chi nhánh** (mỗi nhánh 1.024 IP, 9 VLAN); tách mỗi chi nhánh một OSPF Area riêng (`Area 10 + n`: `Area 11..14`) kết hợp `area range /22` chuẩn xác tại ABR giúp mở rộng chi nhánh mới mà không làm phình Backbone `Area 0` và không bao giờ gây lỗi Blackhole hay Spoke-Transit. |
| **3. Tính Kế thừa** | Tích hợp Brownfield M&A tại `BR4` giữa hạ tầng cũ (`1941` + `2950-24` chạy `PVST` và `RIPv2` dải `192.168.40.0/23`) và hạ tầng mới qua ranh giới L3 `VLAN 49` (`192.168.49.0/30`), dùng Mutual Redistribution có lọc `ACL 49` và chặn BPDU `802.1D` tại cổng Router; sử dụng 100% chuẩn mở (`802.1Q`, `LACP`, `Rapid-PVST+`, `OSPFv2/v3`, `eBGP`, `IPsec`); triển khai sẵn **Dual-Stack IPv6 (`2001:DB8:10::/48`)** + **`IPv6 OSPFv3`** tại lõi HQ (`CORE1`, `CORE2`, `HQ-SRV1`, `HQ-ADMIN-PC`). |
| **4. Tính Chịu lỗi** | Kiến trúc Zero SPOF từ biên tới lõi: Dual-ISP kèm tuyến tĩnh `/32` khóa underlay từng Tunnel; 3 tầng VPN Hub (`cost 10 -> 50 -> 200`, hội tụ `hello 3s / dead 9s` ~9s) + Dual-DCI; eBGP Default Originate 3 bậc (`10 -> 50 -> 150`); HSRP Active/Active chia tải VLAN đồng bộ Root Bridge `Rapid-PVST+` và có `standby track` (`115` giảm `10`/uplink tại HQ; `105` giảm `10` tại nhánh); `LACP Po1` tại Core HQ và Flagship `BR1`; Split-Scope Dual DHCP (`HQ-SRV1` + `DR-SRV`) và Local DHCP tại `BR3/BR4`. |

---

## Chương 2: Các Mô hình Kiến trúc, Pháp lý Ngành Dược & Tiêu chuẩn Quốc tế Tham khảo

Thiết kế hệ thống v2 không xây dựng cảm tính mà ánh xạ trực tiếp từ **bốn nhóm tài liệu chuẩn thực tế**: (1) Mô hình kiến trúc doanh nghiệp của **Cisco**, (2) **Văn bản pháp lý ngành Dược** của Bộ Y tế & WHO, (3) **Tiêu chuẩn bảo mật** quốc tế, và (4) Các chuẩn giao thức **IETF RFC / IEEE**.

### 2.1. Các Mô hình Kiến trúc Chuẩn Công nghiệp của Cisco

| Mô hình tham khảo chính thức | Tài liệu gốc | Ánh xạ vào Kiến trúc Mạng Chuỗi Nhà thuốc v2 |
| :--- | :--- | :--- |
| **Cisco Enterprise Composite Network Model (ECNM) & Campus 3.0** | *Enterprise Campus 3.0 Architecture: Overview and Framework*; *Cisco SAFE Secure Campus & Edge Guides* | Phân tách HQ thành các khối mô-đun độc lập: **Campus Access** (`ACC-SW1` Office/VoIP, `ACC-SW2` IoT/Guest/Cam), **Server Farm** (`SRV-SW`), **Collapsed Core** (`CORE1/2`), **Enterprise WAN/Internet Edge** (`EDGE1/2` + `DMZ-WEB`), **Service Provider Edge** (`ISP-A/B`), và **Management** (`HQ-SRV2`). |
| **Cisco Campus LAN CVD (Collapsed Core 2-Tier)** | *Campus LAN and Wireless LAN Solution Design Guide*; *Cisco Enterprise Campus Infrastructure Design Guide* | Hợp nhất tầng Distribution & Core thành `CORE1` và `CORE2` (`3650-24PS`) để giảm độ trễ hop và CAPEX; ghép cặp **`LACP Port-channel1`** (`IEEE 802.3ad` / `802.1AX`); đồng bộ **HSRP Active trùng STP Root Bridge** theo hai nhóm VLAN (`15,20,40,99` trên `CORE1` và `30,50,60,70` trên `CORE2`) để loại bỏ lưu lượng đi ngang (*Trombone*). |
| **Cisco Unified Branch Archetypes (S / M / L)** | *Cisco Unified Branch Design Guide* (*Small* & *Large Branch Deployment Guides*); *Business Ready Branch Reference Guide* | Chuẩn hóa thiết kế chi nhánh theo 3 hạng quy mô: **`BR3` (Small)** 1 Router Dual-WAN + Local DHCP; **`BR2` (Medium)** 2 Router HSRP + 1 Switch; **`BR1` (Large Flagship)** 2 Router HSRP + 2 Switch ghép `LACP Po1`. |
| **Cisco Retail & PCI Profile** | *Validated Profile: Retail (Non-Fabric and SD-WAN) Vertical*; *Cisco PCI Solution for Retail Design Guide* | Chuẩn hóa việc chia tách mạng cửa hàng bán lẻ thành các phân vùng độc lập `POS`, `IoT/Kho lạnh`, `Kiosk`, `VoIP`, `Camera`, `Office`, `Guest Wi-Fi` và kiểm soát biên chặt chẽ bằng ACL. |
| **Dual-Hub Overlay WAN, Local DIA & OSPF Multi-Area** | *Cisco VPN WAN Technology Design Guide*; *Catalyst SD-WAN Design & Security Policy Guides*; *OSPF Design Guide (Doc ID: 7039)* | Sử dụng địa chỉ tunnel riêng cho từng Hub (`172.16.1.0/24`, `.2.0/24`, `.3.0/24`); triển khai thoát Internet cục bộ an toàn (**Local DIA**) cho chi nhánh qua `ACL-NAT-DIA`; và thiết kế `OSPF Area 0` làm lõi kèm mỗi chi nhánh một Area riêng (`Area 11..14`) tóm tắt tại ABR. |

### 2.2. Căn cứ Pháp lý Ngành Dược & Tiêu chuẩn Bảo mật Quốc tế cho 9 VLAN + DMZ + Server

Việc chia **9 VLAN** (`10, 30, 31, 80, 40, 50, 60, 70, 99`) tại chi nhánh kết hợp **`VLAN 15 (DMZ)`**, **`VLAN 20 (SERVER)`** tại HQ/DR và phân vùng kế thừa **`VLAN 49 / 192.168.40.0/23`** tại `BR4` được đối chiếu trực tiếp từ các quy định sau:

1. **Thông tư 36/2018/TT-BYT (Bộ Y tế — Thực hành tốt bảo quản thuốc GSP) & WHO TRS 961 Annex 9 (*TTSPPs*):**
   - Bắt buộc các kho lạnh bảo quản vắc-xin, sinh phẩm (`+2°C` đến `+8°C`) phải trang bị **thiết bị theo dõi nhiệt độ tự động ghi dữ liệu** đặt tại điểm dao động lớn nhất, có **cảnh báo tự động kịp thời** khi lệch ngưỡng (kể cả ngoài giờ làm việc) và bảo toàn dữ liệu kiểm toán.
   - $\rightarrow$ Căn cứ tách **`VLAN 31 (COLD)`** riêng khỏi mạng IoT chung và văn phòng, khóa chặt bằng `ACL-COLD-ISOLATE` chỉ cho phép truyền dữ liệu về `HQ-SRV2` (`10.10.20.11`) và `DR-SRV` (`10.11.20.10`), đồng thời cấp băng thông ưu tiên trên WAN (`PM-WAN-QOS`).
2. **Thông tư 02/2018/TT-BYT (Bộ Y tế — Thực hành tốt cơ sở bán lẻ thuốc GPP):**
   - Bắt buộc nhà thuốc có máy tính, phần mềm quản lý và **kết nối liên thông dữ liệu xuất – nhập – tồn, đơn thuốc với Cơ sở dữ liệu Dược Quốc gia**.
   - $\rightarrow$ Căn cứ tách **`VLAN 10 (POS)`** kết nối tập trung về `HQ-SRV1` (`10.10.20.10` - ERP) và `DR-SRV` (`10.11.20.10`), cô lập hoàn toàn khỏi Internet trực tiếp trên quầy (`ACL-POS-ISOLATE`) và đảm bảo hoạt động liên tục bằng Dual-Hub + Local DHCP khi mất WAN.
3. **PCI-DSS v4.0 (Requirement 1 — Network Security Controls & Cardholder Data Environment Segmentation):**
   - Yêu cầu phân vùng tách biệt môi trường thanh toán thẻ/POS (CDE) khỏi mạng văn phòng, IoT và Wi-Fi khách (*Scope Reduction* & *Deny by default*) để ngăn tấn công di chuyển ngang (*Lateral Movement*).
4. **NIST SP 800-41 Rev. 1 (*Guidelines on Firewalls and Firewall Policy*):**
   - Yêu cầu đặt dịch vụ công cộng Internet vào **vùng đệm DMZ** (`VLAN 15 DMZ`, `DMZ-WEB` `10.10.15.10`), chặn chiều kết nối chủ động từ DMZ vào mạng lõi nội bộ (`ACL-DMZ-ISOLATE`).
5. **NIST SP 800-82 Rev. 3 (*Guide to OT Security*) & Cisco SAFE Architecture:**
   - Yêu cầu tách hạ tầng OT/cảm biến/giám sát vật lý (`VLAN 30 IOT`, `VLAN 31 COLD`, `VLAN 70 CAM`) khỏi mạng IT người dùng (`VLAN 40 OFFICE`), cô lập Kiosk công cộng (`VLAN 80`), tách mặt phẳng thoại (`VLAN 50 VOIP` theo **IETF RFC 4594** `EF`), và cô lập hoàn toàn mặt phẳng quản trị vào **`VLAN 99 (MGMT)`** (`Management Domain`).

| VLAN ID | Tên | Chức năng nghiệp vụ | Căn cứ Pháp lý / Tiêu chuẩn | Chính sách Bảo mật & QoS |
| :---: | :--- | :--- | :--- | :--- |
| **10** | `POS` | Máy bán hàng / Quầy thuốc | **PCI-DSS v4.0 (Req. 1)**; **TT 02/2018/TT-BYT (GPP)** | `ACL-POS-ISOLATE`, `PM-WAN-QOS` (`35%`), Snooping, DAI, Port-Sec (`max 2`) |
| **31** | `COLD` | Cảm biến kho lạnh vắc-xin (`2–8°C`) | **TT 36/2018/TT-BYT (GSP)**; **WHO TRS 961 Annex 9**; **NIST SP 800-82r3** | `ACL-COLD-ISOLATE`, `PM-WAN-QOS` (`35%`), Snooping, DAI, Port-Sec (`max 2`) |
| **30** | `IOT` | Cảm biến chung & IoT cửa hàng | **NIST SP 800-82r3**; **TT 36/2018/TT-BYT** | Tách Switch `ACC-SW2` (HQ), Snooping, DAI, Port-Sec (`max 2`) |
| **80** | `KIOSK` | Kiosk tra cứu y tế sảnh công cộng | **Cisco SAFE** (cô lập thiết bị công cộng) | Snooping, DAI, Port-Sec (`max 2`), BPDU Guard |
| **40** | `OFFICE` | PC Dược sĩ trưởng, Admin, Kế toán | **Cisco SAFE** (User Zone); **TT 02/2018/TT-BYT** | `ACC-SW1` (HQ), `HQ-ADMIN-PC` dùng IPv4/IPv6 Dual-Stack |
| **50** | `VOIP` | Điện thoại IP (`voice vlan 50`) | **IETF RFC 4594 (`EF`)**; **Cisco SAFE** | `PM-WAN-QOS` LLQ `priority percent 20`, DHCP `option 150`, Port-Sec (`max 2`) |
| **60** | `GUEST` | Wi-Fi khách hàng (`Pharma-Guest`) | **PCI-DSS v4.0** (chặn mạng không tin cậy); **Cisco SAFE** | `ACL-GUEST-ISOLATE`, Local DIA PAT, mở port AP không giới hạn MAC |
| **70** | `CAM` | Camera IP & đầu ghi NVR | **NIST SP 800-82r3**; **IETF RFC 4594** | Tách khỏi POS/Office, băng thông `class-default` (`45%`) |
| **99** | `MGMT` | Quản trị hạ tầng (SVI, SSH, OSPF nội bộ) | **Cisco SAFE** (Management Plane); **IETF RFC 8907** | `ACL-MGMT-VTY` + `SSHv2`, OSPF `no passive` giữa Core/Branch R1-R2 |
| **15** | `DMZ` | Web Đặt thuốc `shop.pharma.vn` (HQ) | **NIST SP 800-41r1**; **Cisco SAFE** (Secure Edge) | `ACL-DMZ-ISOLATE` (`Vlan15 in`), Static NAT `45.120.88.10` |
| **20** | `SERVER` | Máy chủ lõi ERP, DNS, DHCP, AAA, NTP, Syslog | **PCI-DSS v4.0**; **TT 02 & 36/2018/TT-BYT** | Tách riêng trên `SRV-SW`/`DR-SW`, IP tĩnh + IPv6 trên `HQ-SRV1` |
| **49 / 40–41** | `LEG_*` | Cụm kho dược cũ sáp nhập tại `BR4` | **Cisco SAFE** (Legacy Brownfield Isolation) | Ranh giới L3 `VLAN 49` (`192.168.49.0/30`), tái phân phối `RIPv2 <-> OSPF` |

---

## Chương 3: Giải phẫu Chi tiết Vai trò Từng Nhóm & Toàn bộ 57 Thiết bị trên Sơ đồ

### Bảng Tra cứu Nhanh Toàn bộ 57 Thiết bị trên Topology Packet Tracer 9.0.0

| Phân khu | Số lượng | Danh sách thiết bị (Đúng tên trong `build_pharma_v2.js`) |
| :--- | :---: | :--- |
| **1. Internet & ISP** | **3** | `ISP-A` (`3650-24PS`, AS 100), `ISP-B` (`3650-24PS`, AS 200), `INET-SRV` (`Server-PT`, `8.8.8.8`) |
| **2. Trụ sở chính HQ** | **17** | `EDGE1`, `EDGE2` (`2911`); `CORE1`, `CORE2` (`3650-24PS`); `ACC-SW1`, `ACC-SW2`, `SRV-SW` (`2960-24TT`); `HQ-SRV1`, `HQ-SRV2`, `DMZ-WEB` (`Server-PT`); `HQ-ADMIN-PC`, `HQ-OFF-PC1`, `HQ-IOT-GW`, `HQ-CAM1` (`PC-PT`); `HQ-PHONE1` (`7960`); `HQ-AP-GUEST` (`AccessPoint-PT`); `HQ-GUEST-TAB` (`TabletPC-PT`) |
| **3. Trung tâm Dự phòng DR** | **3** | `DR-R` (`2911`, AS 65002), `DR-SW` (`2960-24TT`), `DR-SRV` (`Server-PT`, `10.11.20.10`) |
| **4. Chi nhánh `BR1` (L)** | **10** | `BR1-R1`, `BR1-R2` (`2911`); `BR1-SW1`, `BR1-SW2` (`2960-24TT`); `BR1-POS1`, `BR1-COLD1`, `BR1-OFF1` (`PC-PT`); `BR1-PHONE1` (`7960`); `BR1-AP-GUEST` (`AccessPoint-PT`); `BR1-GUEST-TAB` (`TabletPC-PT`) |
| **5. Chi nhánh `BR2` (M)** | **7** | `BR2-R1`, `BR2-R2` (`2911`); `BR2-SW` (`2960-24TT`); `BR2-POS1`, `BR2-OFF1` (`PC-PT`); `BR2-AP-GUEST` (`AccessPoint-PT`); `BR2-GUEST-TAB` (`TabletPC-PT`) |
| **6. Chi nhánh `BR3` (S)** | **7** | `BR3-R` (`2911`); `BR3-SW` (`2960-24TT`); `BR3-POS1`, `BR3-COLD1`, `BR3-OFF1` (`PC-PT`); `BR3-AP-GUEST` (`AccessPoint-PT`); `BR3-GUEST-TAB` (`TabletPC-PT`) |
| **7. Chi nhánh `BR4` (Kế thừa)** | **10** | `BR4-GW` (`2911`); `BR4-SW` (`2960-24TT`); `BR4-LEG-R` (`1941`); `BR4-LEG-SW` (`2950-24`); `BR4-POS1`, `BR4-OFF1` (`PC-PT`); `BR4-AP-GUEST` (`AccessPoint-PT`); `BR4-GUEST-TAB` (`TabletPC-PT`); `BR4-LEG-PC1`, `BR4-LEG-COLD1` (`PC-PT` IP tĩnh) |
| **Tổng cộng** | **57** | **24 thiết bị mạng + 5 máy chủ + 28 thiết bị đầu cuối** |

---

### 3.1. Nhóm 11 Thiết bị Trung tâm (ISP, Biên WAN HQ, Lõi HQ, Truy cập/Server HQ & Site DR)

#### A. Nhóm Hạ tầng Nhà mạng & Internet (`ISP-A`, `ISP-B`)

* **`ISP-A` (`3650-24PS` — AS 100):**
  1. **Vai trò:** Nhà mạng chính (Primary Transit ISP) kết nối tới `EDGE1`, `DR-R`, cả 4 chi nhánh (`BR1`–`BR4`), đóng vai trò trạm peering **eBGP** với `ISP-B` và kết nối trực tiếp phân đoạn dịch vụ công cộng `INET-SRV` (`8.8.8.8/24`).
  2. **Lý do chọn `3650-24PS`:** Router `2911` trong Packet Tracer chỉ có 3 cổng Gigabit tích hợp, trong khi `ISP-A` cần **8 cổng định tuyến L3 đồng thời** (`Gi1/0/1..8`). Switch L3 `3650-24PS` (gắn `AC-POWER-SUPPLY`) cho phép chuyển cổng sang `no switchport`, bật `ip routing` và chạy `router bgp 100` ổn định ở tốc độ Gigabit.
  3. **Cơ chế & cấu hình thực tế ([ISP-A.txt](./configs_v2/ISP-A.txt)):** `Loopback0` `203.0.113.254/32` làm BGP Router-ID; các cổng `Gi1/0/1` (`EDGE1` `.1/30`), `Gi1/0/2..5` (`BR1..BR4` `.5, .9, .13, .17/30`), `Gi1/0/6` (`DR-R` `.21/30`), `Gi1/0/7` (`ISP-B` `192.0.2.1/30`), `Gi1/0/8` (`INET-SRV` `8.8.8.1/24`). Cài `ip route 203.0.113.0 255.255.255.0 Null0` làm tuyến neo (*aggregate anchor*) theo **RFC 4271** để quảng bá cả khối `/24` cùng `8.8.8.0/24` sang `ISP-B` (`AS 200`), đồng thời cấp `default-originate` cho `EDGE1` (`AS 65001`) và `DR-R` (`AS 65002`). Tuyệt đối không chạy OSPF chung và không chứa tuyến Private `10.x`.
  4. **Khi gặp sự cố:** Đứt cổng `Gi1/0/1` (`EDGE1`), phiên eBGP ngắt, các đường hầm `Tunnel10` và `Tunnel101..104` down sau `9 giây`; lưu lượng chi nhánh chuyển sang `EDGE2` (`ISP-B`) còn truy vấn công cộng tới `45.120.88.10` đi vòng qua `Gi1/0/7 -> ISP-B -> EDGE2`. Nếu toàn bộ `ISP-A` sập, hệ thống chạy qua `ISP-B` (lưu ý `INET-SRV` đơn kết nối vào `ISP-A` nên truy vấn `8.8.8.8` sẽ tạm gián đoạn khi cả `ISP-A` tắt).

* **`ISP-B` (`3650-24PS` — AS 200):**
  1. **Vai trò:** Nhà mạng thứ cấp độc lập hoàn toàn với `ISP-A`, kết nối `EDGE2`, `DR-R` (`Gi0/1`), 4 chi nhánh dự phòng (`BR1-R2`, `BR2-R2`, `BR3-R Gi0/1`, `BR4-GW Gi0/1`) và peering eBGP với `ISP-A`.
  2. **Lý do chọn `3650-24PS`:** Cần 7 cổng Gigabit L3 thuần (`Gi1/0/1..7`) chạy `ip routing` và `router bgp 200`.
  3. **Cơ chế & cấu hình thực tế ([ISP-B.txt](./configs_v2/ISP-B.txt)):** `Loopback0` `198.51.100.254/32`; `Gi1/0/1..6` gắn dải `198.51.100.1, .5, .9, .13, .17, .21/30`, `Gi1/0/7` là `192.0.2.2/30`; cài `ip route 198.51.100.0 255.255.255.0 Null0`, quảng bá `/24` sang `ISP-A` (học ngược `8.8.8.0/24` và `203.0.113.0/24`), và cấp `default-originate` cho `EDGE2` (`AS 65001`) và `DR-R` (`AS 65002`).
  4. **Khi gặp sự cố:** Mất `ISP-B` không làm gián đoạn lưu lượng chính đang ưu tiên trên `ISP-A` (`cost 10`), chỉ tạm mất lớp dự phòng thứ cấp; nếu chỉ đứt `Gi1/0/1` (`EDGE2`), traffic Web DMZ `45.120.88.10` đi qua peering `192.0.2.1 -> ISP-A -> EDGE1`.

#### B. Nhóm Biên WAN & Dual-Hub VPN Trụ sở chính (`EDGE1`, `EDGE2` — AS 65001)

* **Chuyên đề kỹ thuật — Triệt tiêu lỗi Blackhole & Spoke-Transit (`RFC 2328`):**
  Ở bản `v1`, cả 4 chi nhánh cùng nằm trong `Area 1` và tóm tắt `/16` (`area 1 range 10.100.0.0/16`). Khi `BR1` đứt kết nối về `EDGE1` nhưng `BR2..4` còn sống trong `Area 1`, `EDGE1` vẫn quảng bá `10.100.0.0/16` vào `Area 0` và cài discard `Null0`, khiến gói tin từ `HQ-SRV1` tới `BR1` hoặc rơi vào `Null0` (**Blackhole**), hoặc chạy vòng qua `BR3-R` để nhảy sang `DR-R` (**Spoke-Transit**). Trong `v2`, `EDGE1`, `EDGE2` và `DR-R` tách **4 Area độc lập `Area 11..14`** và tóm tắt chính xác từng khối `/22` (`area 11 range 10.100.0.0 255.255.252.0` đến `area 14 range 10.100.12.0 255.255.252.0`). Nhờ đó, `BR1..BR4` không thấy LSDB nội vùng của nhau (chống Spoke-Transit 100%) và ngay khi `EDGE1` mất liên lạc riêng với `BR1`, nó lập tức rút duy nhất tuyến `10.100.0.0/22` khỏi `Area 0` (chống Blackhole 100%).

* **`EDGE1` (`2911` + `securityk9` — Hub 1 trên `ISP-A`, AS 65001):**
  1. **Vai trò:** Router biên WAN chính tại HQ, Hub 1 VPN cho 4 chi nhánh (`cost 10`), đầu cầu chính `DCI1` sang DR (`Tunnel10`, `cost 20`), cổng eBGP quảng bá khối Public PI `45.120.88.0/28`, NAT/PAT Gateway chính và ABR cho `Area 11..14`.
  2. **Lý do chọn `2911`:** Có đủ **3 cổng GigabitEthernet tích hợp** (`Gi0/0` nối `ISP-A`, `Gi0/1` nối `CORE1`, `Gi0/2` nối `CORE2`) và chạy gói `securityk9` cho GRE/IPsec, NAT, BGP, TACACS+ và `PM-WAN-QOS`.
  3. **Cơ chế & cấu hình thực tế ([EDGE1.txt](./configs_v2/EDGE1.txt)):**
     - `Lo0`: `10.255.0.1/32`; `Gi0/0`: `203.0.113.2/30` (`ip nat outside`, `crypto map CMAP-A`, `PM-WAN-QOS`); `Gi0/1`: `10.254.0.1/30`, `Gi0/2`: `10.254.0.5/30` (`ip nat inside`).
     - 5 đường hầm GRE (`ip nat inside`, `ip mtu 1400`, `ip tcp adjust-mss 1360`, `hello 3 / dead 9` theo **RFC 2784** + **RFC 4301** AES-256/SHA/DH Group 5): `Tunnel10` (`172.16.100.1/30`, `Area 0`, `cost 20`), `Tunnel101..104` (`172.16.1.{1,5,9,13}/30`, `Area 11..14`, `cost 10`). Kèm 5 tuyến tĩnh `/32` trỏ `203.0.113.1` khóa cứng underlay tránh recursive routing.
     - Static NAT `10.10.15.10 -> 45.120.88.10` + PAT `ACL-NAT-HQ` (chặn NAT cho `gre`, `10.10.15.10` và lưu lượng nội bộ) + `ip route 45.120.88.0 255.255.255.240 Null0` cho `router bgp 65001`.
     - OSPF phát `default-information originate metric 10` (chỉ phát khi nhận được `0.0.0.0/0` từ eBGP `ISP-A`).
  4. **Khi gặp sự cố:** Mất cổng `Gi0/0` khiến eBGP mất `0.0.0.0/0`, `EDGE1` tự rút default route `metric 10` khỏi OSPF; sau `9 giây` toàn bộ chi nhánh và Core HQ chuyển mượt sang `EDGE2` (`metric 50`) mà không đi vòng qua DR. Nếu đứt `Gi0/1` (`CORE1`), lưu lượng đi qua `Gi0/2 -> CORE2 -> Po1`.

* **`EDGE2` (`2911` + `securityk9` — Hub 2 trên `ISP-B`, AS 65001):**
  1. **Vai trò:** Router biên WAN dự phòng ngay tại HQ, Hub 2 VPN (`Tunnel201..204`, `cost 50`), đầu cầu dự phòng `DCI2` sang DR (`Tunnel20`, `cost 25`), eBGP thứ hai quảng bá `45.120.88.0/28` sang `ISP-B` và Central NAT dự phòng khi `BR3`/`BR4` mất WAN chính.
  2. **Lý do chọn `2911`:** Đối xứng phần cứng 1:1 với `EDGE1` (3 cổng GE + `securityk9`).
  3. **Cơ chế & cấu hình thực tế ([EDGE2.txt](./configs_v2/EDGE2.txt)):** `Lo0` `10.255.0.2/32`; `Gi0/0` `198.51.100.2/30` (`CMAP-B`, `PM-WAN-QOS`, `ip nat outside`); `Gi0/1` `10.254.0.9/30` (`CORE1`), `Gi0/2` `10.254.0.13/30` (`CORE2`); `Tunnel20` (`172.16.100.5/30`, `cost 25`, `Area 0`) và `Tunnel201..204` (`172.16.2.{1,5,9,13}/30`, `cost 50`, `Area 11..14`); cấu hình `area 11..14 range /22`, Static NAT `45.120.88.10`, `ACL-NAT-HQ` và `default-information originate metric 50` đồng nhất với `EDGE1`.
  4. **Khi gặp sự cố:** Mất `EDGE2` không ảnh hưởng đường chính trên `EDGE1`; ngược lại khi `EDGE1` sập, `EDGE2` gánh toàn bộ lưu lượng WAN, VPN chi nhánh và DMZ Web cho HQ.

#### C. Nhóm Lõi Chuyển mạch Đa lớp HQ (`CORE1`, `CORE2`)

* **Chuyên đề kỹ thuật — Chia tải HSRP/STP & Bài toán Track `115` (`RFC 2281`, `IEEE 802.1w`, `IEEE 802.1AX`):**
  - 8 VLAN tại HQ được chia đôi cân tải Active/Active giữa 2 Core Switch và căn chỉnh **STP Root Primary trùng HSRP Active** để tránh lưu lượng đi ngang qua `Po1`:
    - `CORE1` làm HSRP Active (`priority 115`) + Rapid-PVST+ `root primary` cho **`VLAN 15 (DMZ), 20 (SERVER), 40 (OFFICE), 99 (MGMT)`**.
    - `CORE2` làm HSRP Active (`priority 115`) + Rapid-PVST+ `root primary` cho **`VLAN 30 (IOT), 50 (VOIP), 60 (GUEST), 70 (CAM)`**.
  - **Cơ sở toán học của mức `Priority 115` + Track cả 2 uplink `Gi1/0/1` & `Gi1/0/2`:** Trong Packet Tracer / IOS mặc định mỗi interface down trừ **`10`** điểm. Core dự phòng đặt `priority 100`. Nếu đặt `115`: khi bình thường (`115 > 100`) giữ Active; khi mất **1/2 uplink** (`115 - 10 = 105 > 100`) vẫn giữ Active vì vẫn còn 1 uplink dự phòng sang Edge Router kia (**không gây đảo HSRP thừa**); chỉ khi mất **cả 2 uplink** (`115 - 10 - 10 = 95 < 100`), Core đối tác (`100` `preempt`) lập tức chiếm quyền Active!

* **`CORE1` (`3650-24PS` — Core L3 HQ 1):**
  1. **Vai trò:** Core Switch thứ nhất thực hiện định tuyến liên VLAN, DHCP Relay (`ip helper-address 10.10.20.10` cho `Vlan30,40,50,60,70`), lọc biên `ACL-DMZ-ISOLATE` (`Vlan15`) & `ACL-GUEST-ISOLATE` (`Vlan60`), ghép `LACP Po1` với `CORE2` và tiên phong **Dual-Stack IPv6 (`OSPFv3 Area 0`)**.
  2. **Lý do chọn `3650-24PS`:** Switch L3 hỗ trợ đồng thời IPv4 OSPF + IPv6 OSPFv3 (`RFC 5340`), HSRP Track, LACP `802.1AX` (`dot1q` bắt buộc khai báo trước trunk), `Rapid-PVST+` (`802.1w`) và đủ mật độ cổng Gigabit.
  3. **Cơ chế & cấu hình thực tế ([CORE1.txt](./configs_v2/CORE1.txt)):** `Lo0` `10.255.0.11/32` & `2001:DB8:10:255::11/128`; `Gi1/0/1` (`10.254.0.2/30` -> `EDGE1`), `Gi1/0/2` (`10.254.0.10/30` -> `EDGE2`), `Gi1/0/23-24` (`LACP Po1` mode `active`), `Gi1/0/3..5` trunk xuống `ACC-SW1/2`, `SRV-SW`; SVI `10.10.<V>.2/24` (VIP `.1`), riêng `Vlan20, 40, 99` mang thêm IPv6 `2001:DB8:10:<V>::2/64` chạy `ipv6 ospf 6 area 0`; mở `no passive-interface Vlan99` trong OSPF để dự phòng L3 ngang qua `Po1`.
  4. **Khi gặp sự cố:** Đứt 1 dây `Po1` không làm rớt mạng nhờ LACP; mất cả 2 uplink L3 hoặc sập `CORE1`, `CORE2` tiếp quản Active cả 8 VLAN IPv4 (lưu ý: `HQ-SRV1` và `HQ-ADMIN-PC` dùng IPv6 gateway tĩnh `::2` trỏ `CORE1` do hạn chế HSRP IPv6 trên PT, nên kết nối IPv6 của 2 máy này phụ thuộc `CORE1` còn IPv4 luôn thông suốt).

* **`CORE2` (`3650-24PS` — Core L3 HQ 2):**
  1. **Vai trò:** Core Switch đối xứng 1:1 với `CORE1`, giữ Active (`115`) + STP Root Primary cho nhóm VLAN `30, 50, 60, 70` và Standby (`100`) cho nhóm `15, 20, 40, 99`.
  2. **Lý do chọn `3650-24PS`:** Đối xứng phần cứng với `CORE1`.
  3. **Cơ chế & cấu hình thực tế ([CORE2.txt](./configs_v2/CORE2.txt)):** `Lo0` `10.255.0.12/32` & `2001:DB8:10:255::12/128`; `Gi1/0/1` (`10.254.0.6/30`), `Gi1/0/2` (`10.254.0.14/30`); SVI `10.10.<V>.3/24` kèm cùng 2 ACL `ACL-DMZ-ISOLATE` và `ACL-GUEST-ISOLATE` giống hệt `CORE1` để đảm bảo tính nhất quán chính sách khi đảo HSRP.
  4. **Khi gặp sự cố:** Đứt 1 uplink giữ nguyên Active (`105`); đứt 2 uplink nhường ngay về `CORE1`; sập `CORE2`, `CORE1` tiếp quản 100% lưu lượng IPv4 tại HQ.

#### D. Nhóm Chuyển mạch Truy cập & Server Farm HQ (`ACC-SW1`, `ACC-SW2`, `SRV-SW`)

Cả 3 Switch dùng **Cisco Catalyst `2960-24TT`** (24 cổng `Fa` đầu cuối + 2 uplink `Gi0/1-2` nối kép lên `CORE1` và `CORE2`), tách vùng theo rủi ro nghiệp vụ theo đúng chuẩn **ECNM** và **Cisco SAFE**:

* **`ACC-SW1` (`2960-24TT` — Khu Văn phòng & VoIP, MGMT `10.10.99.11/24`):** Phục vụ `VLAN 40 (OFFICE)`, `VLAN 50 (VOIP)`. Cấu hình `DHCP Snooping` (tắt Option 82), `DAI` (`Fa0/1` đặt riêng `ip arp inspection trust` vì `HQ-ADMIN-PC` dùng IP tĩnh `10.10.40.100`), `Fa0/2-10` cho `HQ-OFF-PC1`, `Fa0/11-16` bật `switchport voice vlan 50` cho `HQ-PHONE1`, `port-security max 2 restrict`, `portfast + bpduguard`.
* **`ACC-SW2` (`2960-24TT` — Khu IoT, Camera & Guest Wi-Fi, MGMT `10.10.99.12/24`):** Cô lập các thiết bị rủi ro cao/băng thông lớn (`VLAN 30 IOT` `Fa0/1-6`, `VLAN 70 CAM` `Fa0/7-12`, `VLAN 60 GUEST` `Fa0/13-18`). Bật `DHCP Snooping` + `DAI`, nhưng **chủ ý không bật `port-security max 2` trên `Fa0/13-18` (nối `HQ-AP-GUEST`)** để phục vụ nhiều thiết bị khách không dây cùng lúc.
* **`SRV-SW` (`2960-24TT` — Khu Server Farm & DMZ, MGMT `10.10.99.13/24`):** Tách riêng băng thông cho máy chủ nội bộ (`VLAN 20 SERVER` `Fa0/1-8`: `HQ-SRV1`, `HQ-SRV2`) và vùng đệm (`VLAN 15 DMZ` `Fa0/9-14`: `DMZ-WEB`). Không bật `DAI` vì toàn bộ Server dùng IP tĩnh. Khi đứt 1 uplink lên Core, `Rapid-PVST+` chuyển sang uplink còn lại trong < 2 giây; nếu sập hẳn `SRV-SW`, chi nhánh chuyển sang dùng máy chủ dự phòng `DR-SRV` (`10.11.20.10`).

#### E. Nhóm Trung tâm Dự phòng Thảm họa DR (`DR-R`, `DR-SW`)

* **`DR-R` (`2911` + `securityk9` — DR Gateway & Hub 3 Dual-ISP, AS 65002):**
  1. **Vai trò:** Router biên Dual-ISP của trung tâm DR, thiết lập **Dual-DCI** (`Tunnel10` `ISP-A` `cost 20`, `Tunnel20` `ISP-B` `cost 25` thuộc `Area 0`) để đồng bộ dữ liệu với HQ, đồng thời làm **Hub 3 VPN** (`Tunnel301..304`, `cost 200` thuộc `Area 11..14`) cứu nguy khi toàn bộ HQ sập.
  2. **Lý do chọn `2911`:** Đủ 3 cổng Gigabit (`Gi0/0` `ISP-A`, `Gi0/1` `ISP-B`, `Gi0/2` trunk RoAS xuống `DR-SW`) và gói `securityk9`.
  3. **Cơ chế & cấu hình thực tế ([DR-R.txt](./configs_v2/DR-R.txt)):** `Lo0` `10.255.0.21/32`; `Gi0/0` `203.0.113.22/30` (`CMAP-A`), `Gi0/1` `198.51.100.6/30` (`CMAP-B`), `Gi0/2.20` (`10.11.20.1/24`), `Gi0/2.99` (`10.11.99.1/24`). Chạy đồng thời `bgp 65002` (peer 2 ISP chỉ nhận default route) và `ospf 1` ABR (khai báo đầy đủ `area 11..14 range /22` để không bơm route chi tiết ngược vào `Area 0`, kèm **`default-information originate metric 150`**). Không cấu hình NAT vì DR không phục vụ duyệt Internet trực tiếp.
  4. **Khi gặp sự cố:** Đứt `ISP-A` hay `ISP-B`, DCI vẫn giữ qua đường còn lại; khi toàn bộ HQ sập (`EDGE1/2`, `CORE1/2` mất điện), sau `9 giây` cả 4 chi nhánh hội tụ về `DR-R` qua `Tunnel301..304` để truy cập `DR-SRV`.
* **`DR-SW` (`2960-24TT` — Switch DR, MGMT `10.11.99.11/24`):** Kết nối `DR-SRV` (`10.11.20.10`, `Fa0/1-10` `VLAN 20`) lên `DR-R Gi0/2` qua `Gi0/1` (`Rapid-PVST+`, `Port-Security max 2`, `BPDU Guard`, `SSHv2`); không bật DHCP Snooping/DAI do chỉ chứa Server IP tĩnh.

---

### 3.2. Nhóm 13 Thiết bị Mạng tại 4 Chi nhánh Đặc thù (`BR1`–`BR4` & Cụm Kế thừa M&A)

#### A. Chi nhánh `BR1` — Flagship L (`OSPF Area 11` | `10.100.0.0/22` — Vòng chữ U Chịu lỗi Kép)

```mermaid
flowchart LR
    ISPA["ISP-A 203.0.113.5/30"] ---|"Gi0/0: 203.0.113.6"| R1["BR1-R1 2911\nHSRP Pri 105 Track Gi0/0\nTunnel1 to EDGE1 Cost 10"]
    ISPB["ISP-B 198.51.100.9/30"] ---|"Gi0/0: 198.51.100.10"| R2["BR1-R2 2911\nHSRP Pri 100\nTunnel2 EDGE2 Cost 50, T3 DR Cost 200"]
    R1 ---|"Gi0/1 Trunk 9 VLAN"| SW1["BR1-SW1 2960-24TT\nMGMT 10.100.3.4"]
    R2 ---|"Gi0/1 Trunk 9 VLAN"| SW2["BR1-SW2 2960-24TT\nMGMT 10.100.3.5"]
    SW1 <-->|"Fa0/23-24 LACP Po1\nRapid-PVST+"| SW2
```

* **`BR1-R1` (`2911`, `Lo0 10.255.1.1/32`):** Kết nối `ISP-A` (`203.0.113.6/30`), chạy `Tunnel1` (`172.16.1.2/30` -> `EDGE1`, `cost 10`), giữ **HSRP Active (`priority 105`, `preempt`, `standby <V> track Gi0/0`)** trên tất cả 9 VLAN (`.2`), gắn **Dual `ip helper-address`** (`10.10.20.10` & `10.11.20.10`), mở `no passive-interface Gi0/1.99` để chạy OSPF trực tiếp với `BR1-R2` qua cặp Switch, áp `ACL-POS/COLD/GUEST-ISOLATE`, `PM-WAN-QOS` và Local DIA PAT (`ACL-NAT-DIA`). Khi đứt WAN `Gi0/0`, priority tụt `105 - 10 = 95 < 100` nhường quyền Active tức thì cho `BR1-R2`; nếu đứt mỗi `Tunnel1`, lưu lượng chuyển ngang qua `VLAN 99` sang `BR1-R2`.
* **`BR1-R2` (`2911`, `Lo0 10.255.1.2/32`):** Kết nối `ISP-B` (`198.51.100.10/30`), chạy song song `Tunnel2` (`172.16.2.2/30` -> `EDGE2`, `cost 50`) và `Tunnel3` (`172.16.3.2/30` -> `DR-R`, `cost 200`), giữ **HSRP Standby (`priority 100`, `preempt`)** trên 9 VLAN (`.3`), cấu hình đồng bộ ACL, Dual IP Helper, QoS và Local DIA PAT. Tự động tiếp quản toàn bộ định tuyến khi `BR1-R1` sập hoặc chuyển sang `DR-R` khi sập HQ.
* **`BR1-SW1` & `BR1-SW2` (`2960-24TT`, `10.100.3.4` & `.5/27`):** Hai Switch Access ghép với nhau qua **`LACP Port-channel1` (`Fa0/23-24`, `mode active`)** bật `DHCP Snooping` (`no option 82`), `DAI`, `Port-Security` (`max 2` trừ cổng AP Guest), `PortFast` + `BPDU Guard`. Thiết kế cổng đối xứng (`BR1-SW1` phục vụ `POS`, `COLD`, `IOT`, `KIOSK`, `Office-VoIP`; `BR1-SW2` phục vụ `Office`, `AP-Guest`, `CAM` và có sẵn cổng `POS-Backup`/`COLD` dự phòng) đảm bảo hỏng 1 dây `Po1` hoặc hỏng hẳn 1 Switch vẫn duy trì kinh doanh.

#### B. Chi nhánh `BR2` — Chuẩn M (`OSPF Area 12` | `10.100.4.0/22` — 2 Router 1 Switch)

* **`BR2-R1` & `BR2-R2` (`2911`, `Lo0 10.255.2.1/32` & `.2/32`):** Thiết kế L3/WAN tương tự cặp Router `BR1`: `BR2-R1` nối `ISP-A` (`203.0.113.10/30`, `Tunnel1` `172.16.1.6/30`), HSRP Active (`105` + `track Gi0/0`); `BR2-R2` nối `ISP-B` (`198.51.100.14/30`, `Tunnel2` `172.16.2.6/30` & `Tunnel3` `172.16.3.6/30`), HSRP Standby (`100`), dùng Dual `ip helper-address` (`10.10.20.10`, `10.11.20.10`) và OSPF nội bộ qua `Gi0/1.99`.
* **`BR2-SW` (`2960-24TT`, `10.100.7.4/27`):** Một Switch Access duy nhất tối ưu CAPEX so với Flagship `BR1`, đấu hai cổng `Gi0/1` (`BR2-R1`) và `Gi0/2` (`BR2-R2`) làm trunk 9 VLAN + Snooping/DAI trust; hỗ trợ đầy đủ bảo mật L2 cho các phân vùng `POS`, `COLD`, `IOT`, `KIOSK`, `Office-VoIP`, `AP-Guest` và `CAM`.

#### C. Chi nhánh `BR3` — Nhỏ S (`OSPF Area 13` | `10.100.8.0/22` — Local DHCP & Local DIA)

* **`BR3-R` (`2911`, `Lo0 10.255.3.1/32`):** Một Router duy nhất tích hợp **Dual-WAN** (`Gi0/0` `203.0.113.14/30` `ISP-A`; `Gi0/1` `198.51.100.18/30` `ISP-B`) với 2 `crypto map` riêng biệt (`CMAP-A` và `CMAP-B`) vận hành 3 đường hầm (`Tunnel1` `172.16.1.10` `cost 10`, `Tunnel2` `172.16.2.10` `cost 50`, `Tunnel3` `172.16.3.10` `cost 200`).
  - **Branch DHCP Survivability (`RFC 2131`):** Chạy **8 pool Local DHCP Server** ngay trên Router (`BR3_POS..BR3_CAM`, `BR3_VOIP` có `option 150 ip 10.10.20.10`, `BR3_GUEST` có `dns-server 8.8.8.8`, loại trừ `.1–.10`). Khi đứt đồng thời cả 2 WAN, quầy thu ngân và máy nội bộ vẫn xin/gia hạn IP bình thường để bán hàng offline.
  - **Local DIA & Fallback:** Gắn `ip nat outside` và PAT trên `Gi0/0` (`ISP-A`) cùng `ip route 0.0.0.0 0.0.0.0 203.0.113.13`. Khi `Gi0/0` đứt, tuyến tĩnh biến mất và lưu lượng Internet tự chuyển theo OSPF `0.0.0.0/0` qua `Tunnel2 -> EDGE2` dùng **Central NAT**.
* **`BR3-SW` (`2960-24TT`, `10.100.11.4/27`):** Kết nối đơn `Gi0/1` lên `BR3-R Gi0/2`, vẫn áp dụng đầy đủ chuẩn bảo mật L2 (`Rapid-PVST+`, `DHCP Snooping no option 82`, `DAI`, `Port-Security`, `BPDU Guard`) trong ngân sách tối giản.

#### D. Chi nhánh `BR4` — Kho Dược & Nhà thuốc Sáp nhập Kế thừa (`OSPF Area 14` <-> `RIPv2`)

```mermaid
flowchart LR
    WAN["Dual-WAN ISP-A/B\nTunnel1/2/3 Area 14"] --- GW["BR4-GW 2911 ASBR\nOSPF <-> RIPv2\nGi0/2.49: 192.168.49.1/30"]
    GW ---|"Gi0/2 <-> Gi0/1 Trunk\nVLAN 10..99, 49"| SW["BR4-SW 2960-24TT\nGi0/2 Access VLAN 49\nMGMT 10.100.15.4"]
    SW ---|"Access VLAN 49 -> Gi0/0\nChan BPDU 802.1D"| LEGR["BR4-LEG-R 1941\nRIPv2 192.168.49.2/30\nGi0/1.40 & Gi0/1.41"]
    LEGR ---|"Gi0/1 <-> Fa0/24 Trunk\nVLAN 40, 41"| LEGSW["BR4-LEG-SW 2950-24\nspanning-tree mode pvst\nVlan40: 192.168.40.10"]
```

* **`BR4-GW` (`2911`, `Lo0 10.255.4.1/32`):** Đảm nhiệm cả 2 vai trò: (1) Gateway Dual-WAN + Local DHCP 8 pool + Local DIA cho khu nhà thuốc chuẩn mới (`10.100.12.0/22`), và (2) **ASBR tích hợp mạng kế thừa (Brownfield M&A)** qua giao diện phụ `Gi0/2.49` (`VLAN 49 LEG_TRANSIT`, `192.168.49.1/30`). Thực hiện **Mutual Redistribution có kiểm soát**:
  - `router ospf 1`: `redistribute rip subnets metric 20` + `distribute-list 49 out rip` (`access-list 49 permit 192.168.40.0 0.0.1.255`) — chỉ đưa 2 mạng kho cũ `192.168.40.0/24` và `192.168.41.0/24` vào OSPF dưới dạng `O E2`, lọc bỏ tuyến transit thừa.
  - `router rip`: `version 2`, `no auto-summary`, `redistribute ospf 1 metric 2`, `default-information originate` (bơm đường mặc định xuống `BR4-LEG-R`).
  - Trong `ACL-NAT-DIA`: từ chối NAT khi `192.168.40.0/23` đi về `10.0.0.0/8` (để đi VPN về ERP/DR bình thường) và cho phép PAT khi cụm kho cũ ra Internet.
* **`BR4-SW` (`2960-24TT`, `10.100.15.4/27`):** Switch hiện đại nối 9 VLAN chuẩn mới lên `BR4-GW` (`Gi0/1`) và dành riêng cổng `Gi0/2` đặt **`switchport access vlan 49`**, `portfast` (**tắt `bpduguard` và loại khỏi DHCP Snooping/DAI**) để bắc cầu L2 sang cổng WAN `Gi0/0` của `BR4-LEG-R`.
* **`BR4-LEG-R` (`1941`, `Lo0 10.255.4.2/32`):** Router thế hệ trước của kho dược cũ, sử dụng đúng 2 cổng Gigabit (`Gi0/0`: `192.168.49.2/30`; `Gi0/1`: trunk RoAS chia `Gi0/1.40` `192.168.40.1/24` `LEG_WAREHOUSE` và `Gi0/1.41` `192.168.41.1/24` `LEG_COLD_OLD`). Chạy **`RIPv2` (`RFC 2453`)** trao đổi tuyến động với `BR4-GW` nhưng vẫn được tích hợp quản trị hiện đại (`SSHv2`, `AAA TACACS+`, `NTP`, `Syslog`, `SNMP`).
* **`BR4-LEG-SW` (`2950-24`, `Vlan40 192.168.40.10/24`, GW `192.168.40.1`):** Switch 10/100Mbps đời cũ minh chứng giới hạn phần cứng kế thừa: chạy **`spanning-tree mode pvst`** (802.1D per-VLAN, không hỗ trợ `rapid-pvst`), cổng trunk `Fa0/24` không dùng `encapsulation dot1q`, chia `Fa0/1-12` (`VLAN 40`) và `Fa0/13-22` (`VLAN 41`) dùng IP tĩnh. Nhờ đặt sau giao diện L3 `BR4-LEG-R`, BPDU `802.1D` bị chặn tuyệt đối, không làm chậm miền `Rapid-PVST+` (`802.1w`) của `BR4-SW`.

---

### 3.3. Nhóm 5 Máy chủ & Cơ chế Split-Horizon DNS / Split-Scope DHCP

Hệ thống tách 5 máy chủ (`Server-PT`) theo **5 vai trò biệt lập** để tránh xung đột tài nguyên và giảm bán kính ảnh hưởng khi bị tấn công:

| Máy chủ | Cổng nối & IP / GW / DNS | Mặt phẳng Kiến trúc | Dịch vụ cấu hình & Vai trò chi tiết |
| :--- | :--- | :--- | :--- |
| **`INET-SRV`** | `ISP-A Gi1/0/8`<br>`8.8.8.8/24` (GW `.1`) | **Public Internet Simulation** | **Public DNS** (`moh.gov.vn -> 8.8.8.8`, `internet.test -> 8.8.8.8`, `shop.pharma.vn -> 45.120.88.10`) và **HTTP/HTTPS** kiểm chứng kết nối Internet công cộng. |
| **`HQ-SRV1`** | `SRV-SW Fa0/1` (`VLAN 20`)<br>`10.10.20.10/24` (GW `.1`)<br>**IPv6:** `2001:DB8:10:20::10/64` (GW `::2`) | **Data/App, Internal DNS & Central DHCP** | **ERP Primary** (HTTP/HTTPS), **Internal Split-Horizon DNS** (`erp.pharma.vn -> 10.10.20.10`, `dr-erp.pharma.vn -> 10.11.20.10`, **`shop.pharma.vn -> 10.10.15.10`**, `syslog.pharma.vn -> 10.10.20.11`, `moh.gov.vn -> 8.8.8.8`) và **Central DHCP Server 21 Pool** (`5` HQ + `8` BR1 + `8` BR2). |
| **`HQ-SRV2`** | `SRV-SW Fa0/2` (`VLAN 20`)<br>`10.10.20.11/24` (GW `.1`) | **Management, AAA & Cold Monitoring** | **AAA TACACS+** (`Tacacs@2026`, user `netadmin`/`admin`, đăng ký **45 client entries** phủ cả IP Tunnel `172.16.x.x`, Loopback `10.255.x.x`, SVI MGMT để xác thực không đứt khi đổi Hub), **NTP Server**, **Syslog Server** và thu nhận cảnh báo **kho lạnh GSP (`VLAN 31`)**. |
| **`DMZ-WEB`** | `SRV-SW Fa0/9` (`VLAN 15`)<br>`10.10.15.10/24` (GW `.1`)<br>DNS: `8.8.8.8` | **Public-Facing DMZ** | Cổng đặt thuốc trực tuyến **`shop.pharma.vn`**, nhận truy cập từ Internet qua **Static NAT `45.120.88.10`** trên `EDGE1/2` và chịu kiểm soát chặt của `ACL-DMZ-ISOLATE`. |
| **`DR-SRV`** | `DR-SW Fa0/1` (`VLAN 20 DR`)<br>`10.11.20.10/24` (GW `.1`) | **Disaster Recovery Replica** | **ERP DR Replica**, **DNS Replica**, **Backup Syslog** và **Backup DHCP Server 16 Pool** (`BR1_*_BAK`, `BR2_*_BAK`) tiếp quản khi HQ gặp thảm họa. |

* **Cơ chế Split-Horizon DNS (`RFC 6950`):** Người dùng Internet / Guest DNS (`8.8.8.8`) phân giải `shop.pharma.vn` ra Public IP `45.120.88.10`, trong khi nhân viên nội bộ phân giải qua `HQ-SRV1`/`DR-SRV` ra thẳng IP nội bộ DMZ `10.10.15.10` để tránh *NAT hairpinning*.
* **Cơ chế Split-Scope DHCP chống trùng IP cho `BR1` & `BR2` (`RFC 2131`, `RFC 1542`):** Vì `BR1/2` dùng Dual `ip helper-address` gửi đồng thời `DHCPDISCOVER` tới cả `HQ-SRV1` và `DR-SRV`, hệ thống chia đôi dải IP **không giao nhau** kèm **khoảng đệm (Guard Band)**:
  - Subnet `/26` (`POS`, `IOT`, `OFFICE`, `VOIP`, `CAM`): `.1–.10` dành riêng (Gateway/Tĩnh); `HQ-SRV1` cấp **25 IP đầu** (offset `+11` đến `+35`); đệm 4 IP; `DR-SRV` cấp **20 IP sau** (offset `+40` đến `+59`).
  - Subnet `/27` (`COLD`, `KIOSK`): `.1–.10` dành riêng; `HQ-SRV1` cấp **10 IP đầu** (`+11` đến `+20`); đệm 1 IP; `DR-SRV` cấp **8 IP sau** (`+22` đến `+29`).
  - Subnet `/25` (`GUEST`): `.1–.10` dành riêng; `HQ-SRV1` cấp **50 IP đầu** (`+11` đến `+60`); đệm 9 IP; `DR-SRV` cấp **40 IP sau** (`+70` đến `+109`), DNS `8.8.8.8`.
  - *(Các pool `VOIP` trỏ TFTP Option 150 về `10.10.20.10` trên `HQ-SRV1` và `10.11.20.10` trên `DR-SRV`)*.

---

### 3.4. Nhóm 28 Thiết bị Đầu cuối (8 Nhóm Nghiệp vụ)

| STT | Nhóm nghiệp vụ | SL | Thiết bị trên sơ đồ & Vị trí đấu nối | VLAN & IP | Vai trò & Chính sách áp dụng |
| :---: | :--- | :---: | :--- | :--- | :--- |
| **1** | **Admin / Office PC** | **6** | `HQ-ADMIN-PC` (`ACC-SW1 Fa0/1`), `HQ-OFF-PC1` (`ACC-SW1 Fa0/2`), `BR1-OFF1` (`BR1-SW2 Fa0/5`), `BR2-OFF1` (`BR2-SW Fa0/11`), `BR3-OFF1` (`BR3-SW Fa0/11`), `BR4-OFF1` (`BR4-SW Fa0/5` — *xem lưu ý Mục 4.4*) | `VLAN 40` (`HQ-ADMIN-PC` tĩnh `10.10.40.100` + IPv6 `::100/64`; 5 máy còn lại DHCP) | Máy làm việc quản trị, dược sĩ trưởng; được phép SSH vào thiết bị mạng (`ACL-MGMT-VTY`); riêng `ACC-SW1 Fa0/1` bật `ip arp inspection trust` cho IP tĩnh. |
| **2** | **Máy thu ngân POS** | **4** | `BR1-POS1` (`BR1-SW1 Fa0/1`), `BR2-POS1` (`BR2-SW Fa0/1`), `BR3-POS1` (`BR3-SW Fa0/1`), `BR4-POS1` (`BR4-SW Fa0/1`) | `VLAN 10` (DHCP HQ/DR tại `BR1/2`; Local DHCP tại `BR3/4`) | Thu ngân bán lẻ & liên thông GPP về `HQ-SRV1`/`DR-SRV`, khóa chặt bởi `ACL-POS-ISOLATE` và ưu tiên băng thông `35%`. |
| **3** | **Cảm biến kho lạnh GSP** | **2** | `BR1-COLD1` (`BR1-SW1 Fa0/5`), `BR3-COLD1` (`BR3-SW Fa0/5`) | `VLAN 31` (DHCP) | Giám sát nhiệt độ vắc-xin `+2–8°C`, truyền dữ liệu một chiều về `HQ-SRV2`/`DR-SRV` qua `ACL-COLD-ISOLATE`. |
| **4** | **IoT Gateway** | **1** | `HQ-IOT-GW` (`ACC-SW2 Fa0/1`) | `VLAN 30` (DHCP `HQ_IOT`) | Thu thập dữ liệu cảm biến môi trường chung tại HQ, bảo vệ bởi Snooping/DAI/Port-Sec. |
| **5** | **Camera giám sát** | **1** | `HQ-CAM1` (`ACC-SW2 Fa0/7`) | `VLAN 70` (DHCP `HQ_CAM`) | Mô phỏng luồng video an ninh tách riêng khỏi mạng giao dịch POS/Office. |
| **6** | **Điện thoại IP 7960** | **2** | `HQ-PHONE1` (`ACC-SW1 Fa0/11`), `BR1-PHONE1` (`BR1-SW1 Fa0/11`) | `VLAN 50` (DHCP + `option 150`, lắp `IP_PHONE_POWER_ADAPTER`) | Thoại nội bộ dùng `voice vlan 50`, `port-security max 2` (Phone + PC) và hàng đợi **LLQ `20%`**. |
| **7** | **Wi-Fi Khách (`AP-PT` + `TabletPC-PT`)** | **10** | 5 cặp tại HQ (`ACC-SW2 Fa0/13`), BR1 (`BR1-SW2 Fa0/9`), BR2 (`BR2-SW Fa0/15`), BR3 (`BR3-SW Fa0/15`), BR4 (`BR4-SW Fa0/11` — *xem lưu ý Mục 4.4*) | `VLAN 60` (`Pharma-Guest-HQ`, `BR1..BR4`, DHCP, DNS `8.8.8.8`) | Phục vụ khách chờ mua thuốc, chặn hoàn toàn mạng nội bộ qua `ACL-GUEST-ISOLATE`, chỉ cho vào DMZ `shop.pharma.vn` và Internet qua Local DIA. |
| **8** | **Thiết bị tĩnh Kho dược cũ BR4** | **2** | `BR4-LEG-PC1` (`BR4-LEG-SW Fa0/1`), `BR4-LEG-COLD1` (`BR4-LEG-SW Fa0/13`) | `VLAN 40` (`192.168.40.50/24`) & `VLAN 41` (`192.168.41.50/24`) | Minh chứng tính kế thừa IP tĩnh từ trước sáp nhập, thông suốt 2 chiều với HQ/DR và Internet nhờ `RIPv2 <-> OSPF`. |

---

## Chương 4: Cơ chế Vận hành, Bảo mật Phân vùng, QoS, Quản trị Tập trung & Lưu ý Kiểm toán

### 4.1. Kiến trúc Phòng thủ Chiều sâu (Defense-in-Depth)

```mermaid
flowchart LR
    U["Thiet bi Dau cuoi / Internet\nPOS, COLD, Guest, DMZ"] --> L1["Lop 1: Access Switch L2 2960\nPort-Security max 2 restrict\nBPDU Guard + PortFast\nDHCP Snooping no option 82 + DAI"]
    L1 --> L2["Lop 2: SVI / Subinterface L3\nCORE1/2 & BR1..BR4\nACL-GUEST / POS / COLD / DMZ-ISOLATE"]
    L2 --> L3["Lop 3: WAN & Edge Security\nEDGE1/2, DR-R, Branch\nIPsec AES-256 + SHA + DH5\nStatic NAT DMZ / DIA PAT / QoS"]
    L3 --> L4["Lop 4: Control & Management\n22 Thiet bi <-> HQ-SRV2\nACL-MGMT-VTY + SSHv2\nAAA TACACS+ / NTPv4 / Syslog / SNMP"]
```

### 4.2. Giải mã các Quyết định Kỹ thuật Bảo mật L3 & L2

1. **Vì sao bắt buộc mở `permit udp any host 224.0.0.2 eq 1985` trong các ACL phân vùng?**
   - Hai router dự phòng HSRP trên cùng một VLAN gửi bản tin Hello định kỳ mỗi `3s` tới địa chỉ multicast **`224.0.0.2`** cổng **UDP `1985`**. Vì Extended ACL gắn chiều **`in`** trên SVI (`CORE1/2`) và subinterface (`BR1/BR2`) lọc toàn bộ lưu lượng từ Switch đi vào, nếu thiếu rule này thì các ACL kết thúc bằng `deny ip any any` (`ACL-POS-ISOLATE`, `ACL-COLD-ISOLATE`) sẽ chặn đứng HSRP Hello, khiến cả hai Router tự phong mình là **`Active` (Split-Brain / Dual-Active)** và gây đứt mạng liên tục.
2. **Vì sao `ACL-DMZ-ISOLATE` dùng `src eq www/443 -> dst gt 1023` thay cho từ khóa `established`?**
   - Trong Cisco Packet Tracer 9.0.0, Catalyst `3650` không hỗ trợ Stateful Firewall/ZBFW và hạn chế/bất ổn với từ khóa `established` trên SVI. Lợi dụng nguyên tắc bất đối xứng cổng (client nội bộ mở cổng tạm `> 1023` gọi vào cổng `80/443` của `DMZ-WEB`), quy tắc `src eq www/443 -> dst gt 1023` + `icmp echo-reply` chạy ổn định 100% trong PT 9.0.0, đồng thời còn chặt hơn `established` thuần túy vì **chặn được kỹ thuật giả mạo cờ TCP ACK** quét các cổng dịch vụ nội bộ $\le 1023$ (`SSH 22`, `TACACS+ 49`, `SMB 445`, `SNMP 161`).
   - *Rủi ro tồn dư ngoài thực tế:* Stateless ACL vẫn không theo dõi trạng thái 3-way handshake nếu kẻ tấn công chiếm quyền `root` DMZ rồi giả mạo src port `80/443` tấn công cổng `> 1023` (`1433`, `3306`, `3389`), nên khi ra môi trường Production cần đặt Stateful NGFW bảo vệ trước vùng DMZ theo **NIST SP 800-41 Rev. 1**.
3. **Vì sao phải tắt Option 82 (`no ip dhcp snooping information option`) khi bật `DHCP Snooping`?**
   - Mặc định Cisco IOS bật Option 82 (**RFC 3046**) làm Switch L2 `2960` chèn thông tin cổng/MAC vào gói `DHCPDISCOVER` nhưng giữ nguyên trường `giaddr = 0.0.0.0`. Khi gói tin lên tới Router/Core đang bật `ip helper-address` (hoặc Local DHCP Server trên `BR3-R`/`BR4-GW`), cơ chế kiểm tra an toàn thấy **`Option 82 != rỗng` mà `giaddr == 0.0.0.0`** sẽ đánh rớt toàn bộ gói xin IP! Lệnh `no ip dhcp snooping information option` giữ nguyên khả năng chống Rogue DHCP và xây dựng bảng Binding cho **DAI**, đồng thời giúp DHCP Relay hoạt động trơn tru.
4. **Cân bằng An ninh và Tính sẵn sàng với `Port-Security` (`maximum 2`, `violation restrict`) & `BPDU Guard`:**
   - Chọn `maximum 2` để phục vụ đồng thời IP Phone 7960 (`VLAN 50`) + PC (`VLAN 40`) trên cùng 1 sợi cáp. Chọn **`violation restrict`** thay vì `shutdown` để không đánh sập cổng quầy thuốc (`err-disabled`) khi nhân viên vô ý cắm nhầm thiết bị lạ (nhưng vẫn drop gói vi phạm và bắn cảnh báo Syslog/SNMP về `HQ-SRV2`). Bật `PortFast + BPDU Guard` giúp POS/Phone nhận IP ngay lập tức và khóa tức thì nếu có Switch lạ phát BPDU hòng chiếm Root Bridge STP.

### 4.3. Chính sách QoS (`PM-WAN-QOS`) & Quản trị Tập trung (FCAPS)
* **QoS WAN theo IETF RFC 4594:** Áp dụng trên cổng WAN `Gi0/0`/`Gi0/1` của tất cả 9 Router `2911`:
  - `CM-VOIP` (`dscp ef` / `protocol rtp`): **LLQ `priority percent 20`** (tương ứng lớp *Telephony EF*, đảm bảo độ trễ & jitter thấp cho thoại tư vấn dược sĩ).
  - `CM-POS-COLD` (`ACL-QOS-POS-COLD` khớp `10.10.20.10/11`, `10.11.20.10`, `10.100.0.0/16`): **CBWFQ `bandwidth percent 35`** (bảo vệ giao dịch POS & cảnh báo kho lạnh GSP).
  - `class-default`: **CBWFQ `bandwidth percent 45`** (dành cho Camera `VLAN 70`, Guest `VLAN 60`, Office duyệt web).
* **Quản trị tập trung FCAPS về `HQ-SRV2` (`10.10.20.11`):**
  - `SSHv2` (**RFC 4251**, RSA 1024-bit) + `ACL-MGMT-VTY`: triển khai trên **22/22 thiết bị doanh nghiệp** (trừ `ISP-A/B`).
  - `AAA TACACS+` (**RFC 8907**, key `Tacacs@2026`, fallback `local`): triển khai trên **12 thiết bị L3** (`10` Router + `CORE1/2`); 10 Switch L2 dùng `login local`.
  - `NTPv4` (**RFC 5905**) & `Syslog` (**RFC 5424**): cấu hình trên **21/22 thiết bị doanh nghiệp** (trừ switch cũ `BR4-LEG-SW`), đảm bảo đối soát thời gian thực phục vụ thanh tra GSP và truy vết sự cố. Toàn bộ lưu lượng TACACS+/Syslog qua WAN đều nằm trong đường hầm mã hóa **IPsec AES-256** nên khắc phục được nhược điểm truyền rõ/obfuscation yếu của giao thức gốc.
  - `SNMP`: mở `PharmaRO` trên 22 thiết bị và `PharmaRW` trên 10 Router (khuyến nghị lên **SNMPv3 `authPriv`** chuẩn **RFC 3414** trong môi trường thực tế).

### 4.4. Các Cập nhật Đồng bộ Đã Tích hợp vào Bản Dựng Gốc (`v2.1`) & Lưu ý Production

Qua đối chiếu chéo toàn bộ script dựng hình [build_pharma_v2.js](./build_pharma_v2.js) với 24 file trong [configs_v2](./configs_v2/), các điểm kiểm toán & tương thích **Cisco Packet Tracer 9.0.0** đều đã được **tích hợp trực tiếp vào bản dựng gốc `build_pharma_v2.js` (`v2.1`)**:

1. **Đã xử lý triệt để ngay khi dựng mới từ đầu (`build_pharma_v2.js` v2.1 + `configs_v2`):**
   - Đấu nối chuẩn `BR4-SW`: `BR4-OFF1` $\rightarrow$ `FastEthernet0/11` (`VLAN 40 OFFICE`) và `BR4-AP-GUEST` $\rightarrow$ `FastEthernet0/15` (`VLAN 60 GUEST`) khớp 100% với [BR4-SW.txt](./configs_v2/BR4-SW.txt).
   - Bật `ip dhcp snooping trust` trên `SRV-SW Fa0/1`, thêm `192.168.49.0/30 Area 14` trên `BR4-GW`, thu hẹp `ACL-QOS-POS-COLD` về 3 Server (`6` dòng), và áp dụng đủ `4` nhóm tương thích CLI PT 9.0.0 (mở khóa OSPF 14 GRE Tunnels, static `0.0.0.0/0` + `cost 50` trên `EDGE2`/`CORE1`/`CORE2`, chuẩn hóa `BR4-GW` `redistribute rip metric 20 subnets`, làm sạch `CM-VOIP`).
2. **Tinh chỉnh khi đưa ra Production thực tế:**
   - Bổ sung `10.11.99.0/24` vào `ACL-MGMT-VTY` (và thu hẹp `10.100.0.0/16` về các subnet `VLAN 99` chi nhánh + `10.10.40.100`) để chặn SSH từ `VLAN 30/70/80`.
   - Bổ sung `qos pre-classify` trên các `Tunnel` để phân loại QoS trước khi mã hóa IPsec trên thiết bị Cisco thật.
   - Nâng cấp `DMZ-WEB` sang Stateful Firewall/NGFW và chuyển `SNMPv2` sang **SNMPv3 `authPriv`**.

---

## Chương 5: Danh mục Tài liệu Tham khảo Thực tế (Cisco, Pháp lý Ngành Dược, IETF RFC & IEEE)

### 5.1. Kiến trúc Doanh nghiệp & Thiết kế Mạng Cisco (CVD)
1. **Cisco Systems** — *Enterprise Campus 3.0 Architecture: Overview and Framework*: https://www.cisco.com/c/en/us/td/docs/solutions/Enterprise/Campus/campover.html
2. **Cisco Systems** — *Cisco Enterprise Campus Infrastructure Design Guide*: https://www.cisco.com/c/dam/global/shared/assets/pdf/cisco_enterprise_campus_infrastructure_design_guide.pdf
3. **Cisco Validated Design** — *Campus LAN and Wireless LAN Solution Design Guide*: https://www.cisco.com/c/en/us/td/docs/solutions/CVD/Campus/cisco-campus-lan-wlan-design-guide.html
4. **Cisco Design Zone** — *Cisco SAFE Secure Campus & Secure Edge Architecture Guides*: https://www.cisco.com/go/safe | https://www.cisco.com/c/en/us/solutions/collateral/enterprise/design-zone-security/safe-secure-campus-architecture-guide.html | https://www.cisco.com/c/en/us/solutions/collateral/enterprise/design-zone-security/safe-secure-edge-architecture-guide.html | https://www.cisco.com/c/en/us/solutions/design-zone/networking-solutions/security.html
5. **Cisco Validated Design** — *Cisco Unified Branch Design Guide* (*Small & Large Branch Deployment Guides*): https://www.cisco.com/c/en/us/td/docs/solutions/CVD/Campus/cisco_unified_branch_design_guide.html | https://www.cisco.com/c/en/us/td/docs/solutions/CVD/Campus/cisco-unified-branch-small-branch-deployment-guide.html | https://www.cisco.com/c/en/us/td/docs/solutions/CVD/Campus/cisco-unified-branch-large-branch-deployment-guide.html
6. **Cisco Systems** — *Business Ready Branch Solutions for Enterprise and Small Office: Reference Design Guide*: https://www.cisco.com/c/en/us/td/docs/solutions/Enterprise/Branch/BRBranch/BRBranch.html
7. **Cisco Validated Design** — *Cisco VPN WAN Technology Design Guide*: https://www.cisco.com/c/dam/en/us/td/docs/solutions/CVD/Aug2014/CVD-VPNWANDesignGuide-AUG14.pdf
8. **Cisco Validated Design** — *Cisco Catalyst SD-WAN Design Guide & Security Policy Design Guide*: https://www.cisco.com/c/en/us/td/docs/solutions/CVD/SDWAN/cisco-sdwan-design-guide.html | https://www.cisco.com/c/en/us/td/docs/solutions/CVD/SDWAN/cisco-sdwan-security-policy-design-guide.html
9. **Cisco Validated Solution Profiles** — *Validated Profile: Retail (Non-Fabric and SD-WAN) Vertical* & *Cisco PCI Solution for Retail Design Guide*: https://www.cisco.com/c/en/us/td/docs/cloud-systems-management/network-automation-and-management/catalyst-center/cisco-validated-solution-profiles/validated-profile-retail-non-fabric-sd-wan.html | https://www.cisco.com/c/en/us/td/docs/solutions/Verticals/PCI_Retail_DG/PCI_Retail_Design_Guide/ch3_PCI.html

### 5.2. Tài liệu Kỹ thuật Định tuyến, Chuyển mạch & Phần cứng Cisco
10. **OSPF Design, Summarization & Redistribution:**
    - *OSPF Design Guide (Doc ID: 7039)*: https://www.cisco.com/c/en/us/support/docs/ip/open-shortest-path-first-ospf/7039-1.html
    - *OSPF Route Summarization* & *Configuring OSPF*: https://www.cisco.com/c/en/us/td/docs/switches/lan/catalyst9400/software/release/17-6/configuration_guide/rtg/b_176_rtg_cfg_catalyst_9400_book/m_ospf-route-summarization.html | https://www.cisco.com/c/en/us/td/docs/switches/lan/catalyst9400/software/release/17-6/configuration_guide/rtg/b_176_rtg_cfg_catalyst_9400_book/config-ospf.html
    - *Configure Routing Protocol Redistribution* & *Protocol-Independent Configuration Guide*: https://www.cisco.com/c/en/us/support/docs/ip/enhanced-interior-gateway-routing-protocol-eigrp/8606-redist-00.html | https://www.cisco.com/c/en/us/td/docs/ios-xml/ios/iprt_pi/configuration/guide/iri-pi-xe-3se-3560cg-guide.html
11. **BGP, GRE/IPsec, HSRP, STP & EtherChannel:**
    - *BGP Load Sharing in Multihomed Environments*: https://www.cisco.com/c/en/us/support/docs/ip/border-gateway-protocol-bgp/13762-40-03.html
    - *GRE over IPsec* (Config Guide & Examples): https://www.cisco.com/c/en/us/td/docs/ios-xml/ios/interface/configuration/xe-17/ir-xe-17-book/ir-gre-ipsec.html | https://www.cisco.com/c/en/us/support/docs/security/ipsec-vpn/200470-Configuration-Examples-for-GRE-over-IPse.html
    - *HSRP Features & Configuring HSRP*: https://www.cisco.com/c/en/us/support/docs/ip/hot-standby-router-protocol-hsrp/10583-62-00.html | https://www.cisco.com/c/en/us/td/docs/switches/lan/catalyst9300/software/release/17_9/configuration_guide/ip_addr/b_179_ip_addr_9300_cg/configuring_hsrp.html
    - *Understand Rapid Spanning Tree (802.1w)*, *Catalyst 2950 STP* & *EtherChannel (802.3ad)*: https://www.cisco.com/c/en/us/support/docs/lan-switching/spanning-tree-protocol/24062-146.html | http://www.cisco.com/en/US/docs/switches/lan/catalyst2950/software/release/12.1_9_ea1/configuration/guide/swstp.html | https://www.cisco.com/c/en/us/td/docs/switches/lan/catalyst9200/software/release/16-9/configuration_guide/lyr2/b_169_lyr2_9200_cg/b_169_lyr2_9200_cg_chapter_011.html
12. **DHCP, DNS & Dòng Phần cứng Cisco:**
    - *DHCP Configuration Guide*, *DHCP Relay Agent*, *DHCP High Availability* & *DNS Configuration Guide*: https://www.cisco.com/c/en/us/td/docs/ios-xml/ios/ipaddr_dhcp/configuration/15-s/dhcp-15-s-book.html | https://www.cisco.com/c/en/us/td/docs/ios-xml/ios/ipaddr_dhcp/configuration/15-s/dhcp-15-s-book/dhcp-relay-agent.html | https://www.cisco.com/c/en/us/td/docs/routers/sdwan/configuration/security/ios-xe-17/security-book-cfg/dhcp-server-high-availability.html | https://www.cisco.com/c/en/us/td/docs/ios-xml/ios/ipaddr_dns/configuration/xe-3s/dns-xe-3s-book/dns-cfg-dns.html
    - *Cisco 2900 Series ISR* (`2911`), *Catalyst 2960 Series* (`2960-24TT`) & *Catalyst Configuration Guides*: https://www.cisco.com/c/en/us/products/routers/2900-series-integrated-services-routers-isr/index.html | https://www.cisco.com/c/en/us/products/switches/catalyst-2960-series-switches/index.html | https://www.cisco.com/c/en/us/support/switches/catalyst-9300-series-switches/products-installation-and-configuration-guides-list.html

### 5.3. Văn bản Pháp lý Ngành Dược & Tiêu chuẩn Bảo mật Quốc tế
13. **Bộ Y tế Việt Nam — Thông tư số 36/2018/TT-BYT** (*Thực hành tốt bảo quản thuốc, nguyên liệu làm thuốc — GSP*): https://vbpl.vn/TW/Pages/vbpq-toanvan.aspx?ItemID=135494 | https://thuvienphapluat.vn/van-ban/Doanh-nghiep/Thong-tu-36-2018-TT-BYT-Thuc-hanh-tot-bao-quan-thuoc-nguyen-lieu-lam-thuoc-398370.aspx
14. **Bộ Y tế Việt Nam — Thông tư số 02/2018/TT-BYT** (*Thực hành tốt cơ sở bán lẻ thuốc — GPP*): https://vbpl.vn/TW/Pages/vbpq-toanvan.aspx?ItemID=129485
15. **Tổ chức Y tế Thế giới (WHO)** — *Technical Report Series No. 961 (2011), Annex 9 (TTSPPs)*: https://www.who.int/publications/m/item/Annex-9-trsno-961
16. **PCI Security Standards Council** — *PCI-DSS v4.0 (Document Library)*: https://www.pcisecuritystandards.org/document_library/
17. **NIST SP 800-41 Rev. 1** (*Guidelines on Firewalls and Firewall Policy*): https://csrc.nist.gov/publications/detail/sp/800-41/rev-1/final
18. **NIST SP 800-82 Rev. 3** (*Guide to Operational Technology (OT) Security*): https://csrc.nist.gov/pubs/sp/800/82/r3/final | https://doi.org/10.6028/NIST.SP.800-82r3

### 5.4. Chuẩn Kỹ thuật Quốc tế (IETF RFC & IEEE)
19. **Định tuyến & VPN:** `RFC 4271` (BGP-4: https://datatracker.ietf.org/doc/html/rfc4271 | https://www.rfc-editor.org/info/rfc4271), `RFC 2328` (OSPFv2: https://datatracker.ietf.org/doc/html/rfc2328), `RFC 5340` (OSPFv3 IPv6: https://datatracker.ietf.org/doc/html/rfc5340), `RFC 2453` (RIPv2: https://www.rfc-editor.org/info/rfc2453), `RFC 2784` (GRE: https://datatracker.ietf.org/doc/html/rfc2784), `RFC 4301` (IPsec: https://datatracker.ietf.org/doc/html/rfc4301), `RFC 2281` (HSRP: https://datatracker.ietf.org/doc/html/rfc2281 | https://www.rfc-editor.org/rfc/rfc2281).
20. **Dịch vụ Mạng, QoS & Quản trị:** `RFC 2131` (DHCP: https://www.rfc-editor.org/info/rfc2131), `RFC 1542` (BOOTP/DHCP Relay: https://www.rfc-editor.org/info/rfc1542), `RFC 6950` (DNS Architectural Considerations: https://www.rfc-editor.org/info/rfc6950), `RFC 4594` (DiffServ QoS: https://datatracker.ietf.org/doc/html/rfc4594 | https://www.rfc-editor.org/rfc/rfc4594.txt), `RFC 8907` (TACACS+: https://www.rfc-editor.org/info/rfc8907 | https://datatracker.ietf.org/doc/rfc8907/), `RFC 5905` (NTPv4: https://www.rfc-editor.org/info/rfc5905), `RFC 5424` (Syslog: https://www.rfc-editor.org/info/rfc5424), `RFC 4251` (SSH: https://datatracker.ietf.org/doc/html/rfc4251), `RFC 3414` (SNMPv3 USM: https://datatracker.ietf.org/doc/html/rfc3414).
21. **Chuẩn Chuyển mạch IEEE:** `IEEE 802.1AX-2020` (Link Aggregation / LACP: https://standards.ieee.org/standard/802_1AX-2020.html | https://1.ieee802.org/bridging/link-aggregation/), `IEEE 802.1w` / `IEEE 802.1D-2004` (RSTP: https://standards.ieee.org/ieee/802.1w/2869/ | https://standards.ieee.org/standard/802_1D-2004.html).
