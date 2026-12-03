# THIẾT KẾ KIẾN TRÚC MẠNG DOANH NGHIỆP CHUỖI NHÀ THUỐC & DƯỢC PHẨM (PHIÊN BẢN v2)

> **Tài liệu đi kèm:**
> - Bảng quy hoạch IP, VLAN, Đấu nối cổng & Kiểm thử (Excel 7 sheets): [PT_ke_hoach_IP_va_thiet_bi_v2.xlsx](./PT_ke_hoach_IP_va_thiet_bi_v2.xlsx)
> - Bộ cấu hình CLI chi tiết 24 thiết bị + 5 Server & Đầu cuối: [PT_cau_hinh_chi_tiet_v2.txt](./PT_cau_hinh_chi_tiet_v2.txt)
> - Cấu hình tách rời từng thiết bị (chuẩn bị nạp tự động Packet Tracer 9.0.0): [configs_v2](./configs_v2/)

---

## 1. Tổng quan bài toán & Mô hình hệ thống

Hệ thống mạng phục vụ **Chuỗi Nhà thuốc & Dược phẩm** gồm **Trụ sở chính (HQ)**, **Trung tâm Dự phòng Thảm họa (DR)** và **4 Chi nhánh đặc thù** được phân loại theo quy mô, ngân sách và lịch sử sáp nhập hạ tầng:

| Site | Loại hình | Quy mô & Thiết bị chính | Dải mạng LAN | OSPF Area / Giao thức | Đặc điểm nổi bật |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **Internet / ISP** | 2 Nhà mạng độc lập | `ISP-A` (`AS 100`), `ISP-B` (`AS 200`), `INET-SRV` (`8.8.8.8/24`) | `203.0.113.0/24`, `198.51.100.0/24`, `192.0.2.0/30` | `eBGP` (`AS 100 <-> AS 200`) | Mô phỏng Internet thực tế, Public DNS + HTTP kiểm chứng |
| **HQ (Trụ sở chính)** | Enterprise Modular (`AS 65001`) | `EDGE1`, `EDGE2`, `CORE1`, `CORE2`, `ACC-SW1`, `ACC-SW2`, `SRV-SW`, `HQ-SRV1`, `HQ-SRV2`, `DMZ-WEB` | `10.10.0.0/16` (8 VLAN) + Public PI `45.120.88.0/28` + IPv6 `2001:DB8:10::/48` | `OSPF Area 0` + `IPv6 OSPFv3` + `eBGP` | Dual-Hub VPN (`EDGE1` & `EDGE2`), LACP `Po1`, HSRP Track + Rapid-PVST+, vùng DMZ riêng |
| **DR (Dự phòng)** | Disaster Recovery (`AS 65002`) | `DR-R` (Dual-ISP), `DR-SW`, `DR-SRV` | `10.11.20.0/24`, `10.11.99.0/24` | `OSPF Area 0` + `eBGP` | Nối kép `ISP-A` & `ISP-B`, Dual-DCI về HQ (`Tunnel10/20`), Hub 3 dự phòng thảm họa |
| **BR1** | Chi nhánh Lớn **L** (Flagship) | `BR1-R1`, `BR1-R2`, `BR1-SW1`, `BR1-SW2` (LACP `Po1`) | `10.100.0.0/22` (9 VLAN) | `OSPF Area 11` | Dự phòng kép cả Router (HSRP Track WAN) lẫn Switch Access (`Po1`) |
| **BR2** | Chi nhánh Vừa **M** (Chuẩn) | `BR2-R1`, `BR2-R2`, `BR2-SW` | `10.100.4.0/22` (9 VLAN) | `OSPF Area 12` | 2 Router HSRP Track WAN nối chung 1 Switch, Dual DHCP Helper (`HQ` + `DR`) |
| **BR3** | Chi nhánh Nhỏ **S** (Tối ưu) | `BR3-R` (1 Router, 2 WAN), `BR3-SW` | `10.100.8.0/22` (9 VLAN) | `OSPF Area 13` | Tối ưu chi phí CAPEX, Local DHCP Server (chạy offline khi đứt 2 WAN) + Local DIA |
| **BR4** | Chi nhánh **Kế thừa** (Sáp nhập) | `BR4-GW`, `BR4-SW`, `BR4-LEG-R` (`1941`), `BR4-LEG-SW` (`2950-24`) | `10.100.12.0/22` + Legacy `192.168.40.0/23` + Transit `192.168.49.0/30` | `OSPF Area 14` <-> `RIPv2` | Quầy bán lẻ mới + Kho dược cũ chạy `RIPv2` / `2950 PVST` / IP tĩnh tích hợp 2 chiều |

---

## 2. Bảng đối chiếu cải tiến kỹ thuật (v1 -> v2)

Phiên bản v2 giải quyết triệt để **10 lỗi kỹ thuật và lỗ hổng kiến trúc** tồn tại ở bản tham khảo gốc (`v1`):

| STT | Vấn đề ở bản gốc (v1) | Hậu quả nếu triển khai thực tế / PT | Giải pháp khắc phục triệt để trong v2 |
| :---: | :--- | :--- | :--- |
| **1** | `EDGE1` và `DR-R` đều tóm tắt `area 1 range 10.100.0.0/16` trong cùng `Area 1` | Khi `BR1-R1` đứt kết nối, gói từ HQ bị bẻ vòng đi xuyên qua Router cửa hàng nhỏ (`BR3-R`) hoặc rơi vào `Null0` (Blackhole) | Tách **mỗi chi nhánh 1 OSPF Area riêng** (`Area 11..14`); ABR (`EDGE1/2`, `DR-R`) tóm tắt chính xác từng khối `/22` (`area 11 range 10.100.0.0/22`...) |
| **2** | `EDGE2` ở HQ không tiếp nhận VPN chi nhánh, đẩy hết về `DR-R` (1 cổng ISP-B) | Gây hairpinning qua DR khi mất `EDGE1`, nghẽn cổ chai trên 1 cổng duy nhất của `DR-R` | Biến HQ thành **Dual-Hub thực thụ**: Hub 1 `EDGE1` (`cost 10`), Hub 2 `EDGE2` (`cost 50`), Hub 3 `DR-R` (`cost 200`); `DR-R` thêm link `ISP-A` + Dual-DCI |
| **3** | Quảng bá `10.10.0.0/16` ra eBGP, thiếu NAT/PAT, 2 ISP chạy chung `OSPF Area 0` | Sai chuẩn BGP Internet, toàn bộ PC/Wi-Fi khách không ra được Internet | `ISP-A` & `ISP-B` peer **eBGP** (`192.0.2.0/30`); HQ dùng khối Public PI `45.120.88.0/28`; cấu hình Static NAT DMZ + PAT DIA + `INET-SRV` `8.8.8.8` |
| **4** | `DR-R` thiếu `default-information originate` | Khi sập site HQ, chi nhánh mất đường mặc định tại tầng OSPF | Bật `default-information originate` 3 cấp theo metric `10` (`EDGE1`) -> `50` (`EDGE2`) -> `150` (`DR-R`) |
| **5** | HSRP trên `CORE` và `BR1/BR2` không có `track` | Đứt cáp WAN `Gi0/0` nhưng cổng LAN vẫn sáng -> `R1` giữ Active gây đứt mạng | Bật `standby <V> track ...` kết hợp mức priority chuẩn PT (`115/100` ở HQ cho 2 uplink; `105/100` ở nhánh cho 1 WAN, decrement mặc định `10`) |
| **6** | HQ chỉ có 1 `ACC-SW`, `BR1` chỉ có 1 Switch dù là Flagship | Hỏng 1 switch là sập toàn bộ truy cập HQ hoặc Flagship | HQ chia 3 Switch (`ACC-SW1`, `ACC-SW2`, `SRV-SW`) nối kép; `BR1` dùng `BR1-SW1` + `BR1-SW2` nối `LACP Po1` |
| **7** | Không có vùng DMZ và không có ACL phân vùng VLAN | Wi-Fi khách (`VLAN 60`) truy cập thẳng vào máy chủ `ERP`, máy thu ngân `POS`, kho lạnh `COLD` và `MGMT` | Tạo `VLAN 15 DMZ`, áp dụng 5 bộ ACL (`ACL-GUEST-ISOLATE`, `ACL-POS-ISOLATE`, `ACL-COLD-ISOLATE`, `ACL-DMZ-ISOLATE`, `ACL-MGMT-VTY`) |
| **8** | Thiếu minh chứng rõ ràng cho tiêu chí **Tính Kế thừa** | Dễ bị trừ điểm phần tích hợp hạ tầng cũ / chuyển tiếp công nghệ | Biến `BR4` thành **Site Kế thừa** (`1941` + `2950-24` `PVST` + `RIPv2` trên `192.168.40.0/23`) tích hợp OSPF + triển khai **Dual-Stack IPv6** ở Core HQ |
| **9** | Thiếu cấu hình Quản trị mạng tập trung & QoS | `HQ-SRV2` có tên trên Excel nhưng không có `SSH`, `AAA`, `NTP`, `Syslog`, `SNMP`, `QoS` | Cấu hình đồng bộ `SSHv2`, `AAA TACACS+`, `NTP`, `Syslog`, `SNMP`, `DHCP Snooping` + `DAI`, và `QoS LLQ` ưu tiên `VoIP`/`POS` |
| **10** | Lỗi cú pháp Packet Tracer 9.0 (`mode transport`, thiếu `dot1q` `3650`, Option 82...) | Dán lệnh vào PT bị báo lỗi `% Invalid input` hoặc rớt DHCP Relay | Rà soát đối chiếu trực tiếp tài liệu CLI của PT 9.0.0: bỏ `mode transport`, tách `securityk9` + `reload`, tách 2 dòng RSA, đủ `dot1q` trên `3650`, `no ip dhcp snooping information option` |

---

## 3. Sơ đồ Kiến trúc Mạng (Physical Underlay & Logical Overlay)

### 3.1. Sơ đồ Vật lý & Phân tầng (Physical Underlay Topology)

```mermaid
flowchart TD
    INET["INET-SRV (8.8.8.8/24)<br/>Public DNS + HTTP"] ---|"Gi1/0/8"| ISPA["ISP-A (3650-24PS, AS 100)"]
    ISPA ---|"Gi1/0/7 eBGP 192.0.2.0/30"| ISPB["ISP-B (3650-24PS, AS 200)"]

    %% HQ WAN & Core
    ISPA ---|"Gi1/0/1 -> Gi0/0"| EDGE1["EDGE1 (2911, Hub 1, AS 65001)"]
    ISPB ---|"Gi1/0/1 -> Gi0/0"| EDGE2["EDGE2 (2911, Hub 2, AS 65001)"]
    EDGE1 ---|"Gi0/1, Gi0/2"| CORE1["CORE1 (3650-24PS)"]
    EDGE1 ---|"Gi0/2 -> Gi1/0/1"| CORE2["CORE2 (3650-24PS)"]
    EDGE2 ---|"Gi0/1 -> Gi1/0/2"| CORE1
    EDGE2 ---|"Gi0/2 -> Gi1/0/2"| CORE2
    CORE1 <==>|"Gi1/0/23-24 LACP Po1"| CORE2

    %% HQ Access & Server Farm / DMZ
    CORE1 ---|"Gi1/0/3"| ACC1["ACC-SW1 (2960-24TT)<br/>Office & VoIP"]
    CORE2 ---|"Gi1/0/3"| ACC1
    CORE1 ---|"Gi1/0/4"| ACC2["ACC-SW2 (2960-24TT)<br/>IoT, Cam, Guest Wi-Fi"]
    CORE2 ---|"Gi1/0/4"| ACC2
    CORE1 ---|"Gi1/0/5"| SRVSW["SRV-SW (2960-24TT)<br/>Servers & DMZ"]
    CORE2 ---|"Gi1/0/5"| SRVSW
    SRVSW ---|"VLAN 20"| HQSRV1["HQ-SRV1 (10.10.20.10)<br/>ERP, Central DHCP, DNS"]
    SRVSW ---|"VLAN 20"| HQSRV2["HQ-SRV2 (10.10.20.11)<br/>AAA TACACS+, NTP, Syslog"]
    SRVSW ---|"VLAN 15 DMZ"| DMZWEB["DMZ-WEB (10.10.15.10)<br/>NAT 45.120.88.10"]

    %% Site DR (Dual-ISP)
    ISPA ---|"Gi1/0/6 -> Gi0/0"| DRR["DR-R (2911, Hub 3, AS 65002)"]
    ISPB ---|"Gi1/0/2 -> Gi0/1"| DRR
    DRR ---|"Gi0/2 Trunk"| DRSW["DR-SW (2960-24TT)"]
    DRSW ---|"VLAN 20"| DRSRV["DR-SRV (10.11.20.10)<br/>ERP Replica, Backup DHCP"]

    %% BR1 (Flagship L)
    ISPA ---|"Gi1/0/2 -> Gi0/0"| BR1R1["BR1-R1 (2911)"]
    ISPB ---|"Gi1/0/3 -> Gi0/0"| BR1R2["BR1-R2 (2911)"]
    BR1R1 ---|"Gi0/1"| BR1SW1["BR1-SW1 (2960-24TT)"]
    BR1R2 ---|"Gi0/1"| BR1SW2["BR1-SW2 (2960-24TT)"]
    BR1SW1 <==>|"Fa0/23-24 LACP Po1"| BR1SW2

    %% BR2 (Medium M)
    ISPA ---|"Gi1/0/3 -> Gi0/0"| BR2R1["BR2-R1 (2911)"]
    ISPB ---|"Gi1/0/4 -> Gi0/0"| BR2R2["BR2-R2 (2911)"]
    BR2R1 ---|"Gi0/1 -> Gi0/1"| BR2SW["BR2-SW (2960-24TT)"]
    BR2R2 ---|"Gi0/1 -> Gi0/2"| BR2SW

    %% BR3 (Small S)
    ISPA ---|"Gi1/0/4 -> Gi0/0"| BR3R["BR3-R (2911, Dual-WAN)"]
    ISPB ---|"Gi1/0/5 -> Gi0/1"| BR3R
    BR3R ---|"Gi0/2"| BR3SW["BR3-SW (2960-24TT)"]

    %% BR4 (Legacy Merged)
    ISPA ---|"Gi1/0/5 -> Gi0/0"| BR4GW["BR4-GW (2911, Dual-WAN)"]
    ISPB ---|"Gi1/0/6 -> Gi0/1"| BR4GW
    BR4GW ---|"Gi0/2 Trunk"| BR4SW["BR4-SW (2960-24TT)"]
    BR4SW ---|"Gi0/2 Access VLAN 49 -> Gi0/0"| BR4LEGR["BR4-LEG-R (1941, RIPv2)"]
    BR4LEGR ---|"Gi0/1 Trunk"| BR4LEGSW["BR4-LEG-SW (2950-24, PVST)"]
```

### 3.2. Sơ đồ Đường hầm VPN Overlay & Định tuyến Đa vùng (OSPF Multi-Area + RIPv2)

```mermaid
flowchart LR
    subgraph A0["OSPF Area 0 (Backbone) + IPv6 OSPFv3 trên Core"]
        CORE["CORE1 & CORE2<br/>10.10.0.0/16 + IPv6 ::/48"]
        E1["EDGE1 (Hub 1)<br/>ABR Area 0, 11..14<br/>Default metric 10"]
        E2["EDGE2 (Hub 2)<br/>ABR Area 0, 11..14<br/>Default metric 50"]
        DR["DR-R (Hub 3)<br/>ABR Area 0, 11..14<br/>Default metric 150"]
        CORE --- E1
        CORE --- E2
        E1 -.->|"Tunnel10 DCI1<br/>IPsec/GRE Cost 20"| DR
        E2 -.->|"Tunnel20 DCI2<br/>IPsec/GRE Cost 25"| DR
    end

    subgraph A11["OSPF Area 11 (BR1: 10.100.0.0/22)"]
        BR1["BR1-R1 (T1) & BR1-R2 (T2,T3)<br/>HSRP Active/Standby"]
    end
    subgraph A12["OSPF Area 12 (BR2: 10.100.4.0/22)"]
        BR2["BR2-R1 (T1) & BR2-R2 (T2,T3)<br/>HSRP Active/Standby"]
    end
    subgraph A13["OSPF Area 13 (BR3: 10.100.8.0/22)"]
        BR3["BR3-R (T1, T2, T3)<br/>Local DHCP + DIA"]
    end
    subgraph A14["OSPF Area 14 (BR4: 10.100.12.0/22)"]
        BR4["BR4-GW (T1, T2, T3)<br/>ASBR Redistribution"]
    end
    subgraph LEG["Legacy Domain (RIPv2)"]
        BR4L["BR4-LEG-R (1941)<br/>192.168.40.0/24 & .41.0/24"]
    end

    E1 ==>|"Tunnel101..104 (Cost 10)"| BR1
    E1 ==>|"Tunnel102 (Cost 10)"| BR2
    E1 ==>|"Tunnel103 (Cost 10)"| BR3
    E1 ==>|"Tunnel104 (Cost 10)"| BR4

    E2 -.->|"Tunnel201 (Cost 50)"| BR1
    E2 -.->|"Tunnel202 (Cost 50)"| BR2
    E2 -.->|"Tunnel203 (Cost 50)"| BR3
    E2 -.->|"Tunnel204 (Cost 50)"| BR4

    DR -.->|"Tunnel301 (Cost 200)"| BR1
    DR -.->|"Tunnel302 (Cost 200)"| BR2
    DR -.->|"Tunnel303 (Cost 200)"| BR3
    DR -.->|"Tunnel304 (Cost 200)"| BR4

    BR4 <-->|"VLAN 49 Transit (192.168.49.0/30)<br/>RIPv2 <-> OSPF E2"| BR4L
```

---

## 4. Phân tích chuyên sâu theo 4 tiêu chí trọng tâm của đề bài

### 4.1. Tính Thực tế (Realistic Enterprise Operations)
1. **Bám sát nghiệp vụ chuỗi nhà thuốc (chuẩn GSP & PCI-like)**:
   - Tách riêng `VLAN 10 (POS)` cho máy thu ngân/bán thuốc, `VLAN 31 (COLD)` cho cảm biến giám sát nhiệt độ kho lạnh vắc-xin (chuẩn Thực hành tốt bảo quản thuốc GSP), `VLAN 50 (VOIP)` cho tổng đài nội bộ, `VLAN 80 (KIOSK)` cho thiết bị tra cứu y tế và `VLAN 60 (GUEST)` cho khách hàng đợi mua thuốc.
2. **Mô hình Internet & Dịch vụ Public hoàn chỉnh**:
   - Hai nhà mạng `ISP-A` (`AS 100`) và `ISP-B` (`AS 200`) trao đổi tuyến công cộng qua **eBGP Peering** (`192.0.2.0/30`), hoàn toàn tách biệt với mạng nội bộ doanh nghiệp.
   - Doanh nghiệp sở hữu khối **Public PI `45.120.88.0/28`** được `EDGE1` & `EDGE2` quảng bá BGP (không bao giờ quảng bá dải Private `10.x.x.x` ra Internet). Máy chủ `DMZ-WEB` (`10.10.15.10`) công khai cổng đặt thuốc `shop.pharma.vn` ra Internet tại địa chỉ `45.120.88.10` qua **Static NAT** trên cả `EDGE1` và `EDGE2`, kết hợp **Split-Horizon DNS** (`HQ-SRV1` trả IP nội bộ `10.10.15.10`, `INET-SRV` trả Public IP `45.120.88.10`).
3. **Thoát Internet cục bộ (Local Internet Breakout / Split-Tunnel DIA)**:
   - Lưu lượng `VLAN 60 (Guest Wi-Fi)` và truy vấn Internet của nhân viên đi thẳng ra cổng WAN tại chi nhánh bằng PAT, **không đẩy qua đường hầm VPN về HQ** để tiết kiệm băng thông WAN và giảm tải CPU mã hóa cho `EDGE1/EDGE2`. Khi WAN chính `Gi0/0` tại `BR3/BR4` đứt, lưu lượng tự động chuyển sang Central NAT qua `Tunnel2 -> EDGE2`.

### 4.2. Tính Chịu lỗi (High Availability & Fault Tolerance)
1. **Chống điểm lỗi đơn (Zero SPOF) theo từng lớp**:
   - **Tầng ISP & WAN Biên**: Dual-ISP (`ISP-A` + `ISP-B`) tại cả `HQ`, `DR` và 4 chi nhánh; định tuyến tĩnh `/32` khóa chặt đường underlay của từng Tunnel vào đúng nhà mạng, triệt tiêu lỗi định tuyến bất đối xứng.
   - **Kiến trúc 3 tầng VPN Hub + Dual-DCI**:
     - Bình thường: Chi nhánh về HQ qua `EDGE1` (`Tunnel1xx`, `ip ospf cost 10`).
     - Hỏng `EDGE1` hoặc đứt cáp `ISP-A`: Chi nhánh tự chuyển sau ~9 giây (`hello 3s / dead 9s`) sang **Hub 2 `EDGE2` tại HQ** (`Tunnel2xx`, `cost 50`), giữ nguyên kết nối về `HQ-SRV1/2` mà không phải đi vòng qua DR.
     - Thảm họa sập toàn bộ HQ: Toàn bộ chi nhánh chuyển sang **Hub 3 `DR-R`** (`Tunnel3xx`, `cost 200`) để kết nối máy chủ dự phòng `DR-SRV` (`10.11.20.10`).
     - Kết nối đồng bộ dữ liệu HQ <-> DR chạy song song trên 2 tuyến `Tunnel10` (`ISP-A`, `cost 20`) và `Tunnel20` (`ISP-B`, `cost 25`).
   - **Tầng Core & Distribution HQ**: `CORE1` & `CORE2` chạy **LACP Port-Channel 1**, **Rapid-PVST+** căn chỉnh Root Bridge trùng khớp **HSRP Active/Standby** (chia tải `VLAN 15,20,40,99` trên `CORE1` và `VLAN 30,50,60,70` trên `CORE2`) kèm **HSRP Interface Tracking** trên cả hai uplink `Gi1/0/1` và `Gi1/0/2` (priority `115`, mất cả 2 uplink tụt xuống `95 < 100`).
   - **Tầng Chi nhánh**: `BR1` có cặp Router HSRP Track (`105/100` track `Gi0/0`) nối xuống cặp Switch `BR1-SW1/SW2` ghép `LACP Po1`; `BR1` & `BR2` dùng **Dual `ip helper-address`** (`10.10.20.10` + `10.11.20.10`); `BR3` & `BR4` dùng **Local DHCP Server** đảm bảo bán hàng offline khi mất hoàn toàn WAN.

### 4.3. Tính Mở rộng (Scalability)
1. **Thiết kế Modular tại HQ**: Tách rạch ròi khối `WAN Edge` (`EDGE1/2`), `Core L3` (`CORE1/2`), `Server Farm & DMZ` (`SRV-SW`), `Office & VoIP` (`ACC-SW1`), `IoT/Cam/Wi-Fi` (`ACC-SW2`). Tăng thêm tủ Server hay tầng văn phòng chỉ cần cắm vào cổng rảnh của `CORE1/2` mà không phải thiết kế lại lớp biên.
2. **Quy hoạch Supernet `/22` theo công thức toán học**:
   - Toàn bộ chi nhánh dùng chung khối `10.100.0.0/16`, mỗi chi nhánh thứ `n` được cấp `10.100.(4×(n-1)).0/22` — mở rộng mượt lên **64 chi nhánh** (`n = 1..64`), đã tính sẵn tới `BR5..BR8` trong bảng Excel.
3. **OSPF Multi-Area & ABR Summarization không Blackhole**:
   - Mỗi chi nhánh nằm trong 1 OSPF Area độc lập (`Area 10 + n`, tức `Area 11..14`). Khi mở chi nhánh mới `BR5`, chỉ cần tạo `Area 15`, cấu hình `Tunnel105/205/305` và thêm 1 dòng `area 15 range 10.100.16.0 255.255.252.0` trên các Hub mà **không làm phình bảng định tuyến Backbone `Area 0`** và **tuyệt đối không xảy ra lỗi chạy vòng qua nhánh khác (Spoke-Transit)**.

### 4.4. Tính Kế thừa & Chuyển tiếp (Inheritance & Legacy Integration)
1. **Tích hợp hạ tầng cũ sau M&A tại `BR4` (Legacy Site)**:
   - Thực tế chuỗi nhà thuốc thường mua lại các cửa hàng/kho dược cũ vẫn đang vận hành thiết bị đời cũ (`Router 1941`, `Switch 2950-24` cổng FastEthernet 10/100 chỉ hỗ trợ `PVST`), đánh địa chỉ theo dải cũ `192.168.40.0/24` (Kho dược) & `192.168.41.0/24` (Kho lạnh cũ) đặt IP tĩnh và chạy giao thức định tuyến khoảng cách `RIPv2`.
   - Thay vì đập bỏ thay mới toàn bộ gây gián đoạn kinh doanh và đội chi phí, kiến trúc mới kết nối **`BR4-LEG-R`** vào **`BR4-GW`** qua đường trung chuyển `VLAN 49` (`192.168.49.0/30`), thực hiện **Mutual Redistribution có kiểm soát** giữa `RIPv2` và `OSPF Area 14` (chỉ nhận dải `192.168.40.0/23` vào OSPF, cấp `default-information originate` xuống `BR4-LEG-R`). Nhờ tách qua lớp định tuyến L3, `PVST` cổ điển trên `2950-24` không ảnh hưởng tới miền `Rapid-PVST+` mới.
2. **Chuẩn mở liên thông & Sẵn sàng thế hệ kế tiếp (`Dual-Stack IPv6`)**:
   - 100% hạ tầng dùng chuẩn công nghiệp mở (`IEEE 802.1Q`, `IEEE 802.3ad LACP`, `802.1w Rapid-PVST+`, `OSPFv2/v3`, `eBGP`, `IPsec IKEv1 AES-256/SHA`), không lệ thuộc giao thức độc quyền (`VTP`, `EIGRP`, `PAgP`) nên dễ dàng thay thế thiết bị đa hãng (Cisco, Aruba, Juniper, MikroTik).
   - Trục lõi HQ (`CORE1`, `CORE2`) và máy chủ chính (`HQ-SRV1`, `HQ-ADMIN-PC`) đã triển khai **Dual-Stack IPv6 (`2001:DB8:10::/48`)** với `IPv6 OSPFv3` sẵn sàng chuyển đổi lên thuần IPv6 trong tương lai.

---

## 5. Chính sách Bảo mật Phân vùng, QoS & Quản trị Mạng (QTM)

### 5.1. Ma trận Bảo mật L3 (ACL) & Bảo vệ L2
| Đối tượng / Vùng | Quyền truy cập được phép | Bị chặn tuyệt đối | Biện pháp thực thi |
| :--- | :--- | :--- | :--- |
| **VLAN 15 (DMZ-WEB)** | Nhận kết nối Web (`80/443`) từ Internet (`45.120.88.10`) và nội bộ; trả gói đáp ứng Web (`src eq 80/443 -> dst > 1023`), ICMP `echo-reply`, gửi `Syslog/NTP` về `10.10.20.11` | Chủ động mở phiên SSH/HTTP/SMB/ICMP Echo vào mạng nội bộ `10/8`, `172.16/12`, `192.168/16` | `ACL-DMZ-ISOLATE` (`Vlan15 in` trên `CORE1/2`) |
| **VLAN 60 (Guest Wi-Fi)** | DHCP, DNS (`8.8.8.8`), truy cập Web Portal DMZ (`80/443`) và Internet tự do | Toàn bộ dải nội bộ (`10.0.0.0/8`, `172.16.0.0/12`, `192.168.0.0/16`) | `ACL-GUEST-ISOLATE` + Local DIA PAT |
| **VLAN 10 (POS Thu ngân)** | DHCP, DNS, NTP, máy chủ `HQ-SRV1` (`10.10.20.10`), `DR-SRV` (`10.11.20.10`), ping Gateway VIP | Internet (`8.8.8.8`), các VLAN văn phòng, khách, camera | `ACL-POS-ISOLATE` |
| **VLAN 31 (Kho lạnh GSP)** | DHCP, DNS, NTP, máy chủ IoT/Monitor `HQ-SRV2` (`10.10.20.11`), `DR-SRV` (`10.11.20.10`) | Internet & mọi VLAN khác | `ACL-COLD-ISOLATE` |
| **Truy cập quản trị VTY** | Chỉ nhận kết nối **SSHv2** từ dải IT/MGMT (`10.10.40.0/24`, `10.10.99.0/24`, `10.100.0.0/16`, `192.168.40.0/24`) | Telnet, SSH từ Internet hoặc VLAN Guest/POS/DMZ | `ACL-MGMT-VTY` + `transport input ssh` |
| **Cổng truy cập Switch (`2960`)** | Nhận tối đa `2 MAC` hợp lệ (hỗ trợ IP Phone + PC), nhận IP từ DHCP Server tin cậy | DHCP Server giả mạo, ARP Spoofing, Switch lạ cắm gây loop STP | `ip dhcp snooping` (`no option 82`) + `ip arp inspection` + `port-security max 2` + `portfast` + `bpduguard` |

### 5.2. Chất lượng Dịch vụ (QoS `PM-WAN-QOS`) & Quản trị Tập trung
- **QoS trên giao diện WAN (`Gi0/0`, `Gi0/1` của toàn bộ Router `2911`)**:
  - `CM-VOIP` (`match ip dscp ef` / `match protocol rtp`): **LLQ `priority percent 20`** — ưu tiên tuyệt đối độ trễ thấp cho cuộc gọi tư vấn dược sĩ/nội bộ.
  - `CM-POS-COLD` (`match access-group name ACL-QOS-POS-COLD`): **`bandwidth percent 35`** — cam kết băng thông giao dịch bán hàng ERP và cảnh báo nhiệt độ kho lạnh.
  - `class-default`: **`bandwidth percent 45`** — lưu lượng Văn phòng, Camera, Guest.
- **Quản trị mạng tập trung về `HQ-SRV2` (`10.10.20.11`)**:
  - **AAA TACACS+**: `aaa authentication login default group tacacs+ local` (tự động fallback về tài khoản nội bộ `admin` khi mất kết nối tới `HQ-SRV2`).
  - **NTP (`10.10.20.11`)**: Đồng bộ thời gian toàn bộ 24 thiết bị phục vụ đối soát nhật ký giao dịch & lỗi.
  - **Syslog (`10.10.20.11`) & SNMPv2 (`PharmaRO`)**: Thu thập log tập trung khi đứt link, chuyển HSRP hay vi phạm Port-Security.

---

## 6. Kịch bản Kiểm thử & Nghiệm thu (10 Test Cases trên Packet Tracer 9.0.0)

| STT | Kịch bản kiểm thử | Thao tác giả lập trong PT | Lệnh kiểm tra | Kết quả kỳ vọng |
| :---: | :--- | :--- | :--- | :--- |
| **1** | Đứt WAN chính chi nhánh S (`BR3-R`) | `shutdown Gi0/0` trên `BR3-R` | `show ip ospf neighbor`; `tracert 10.10.20.10`; `ping 8.8.8.8` | Sau ~9s chuyển sang `Tunnel2 -> EDGE2` về HQ (không vòng qua `DR-R`), Internet dùng Central NAT qua `EDGE2` |
| **2** | Hỏng Hub 1 tại HQ (`EDGE1`) | Tắt nguồn `EDGE1` | `show ip route ospf` (các nhánh); `ping 10.10.20.10` | Mọi nhánh chạy thẳng `Tunnel2 -> EDGE2` về HQ; Web DMZ `45.120.88.10` vẫn sống qua `ISP-B -> EDGE2` |
| **3** | Hỏng Switch lõi HQ (`CORE1`) | Tắt nguồn `CORE1` | `show standby brief` trên `CORE2`; `ping 10.10.20.10` | `CORE2` tiếp quản Active toàn bộ 8 VLAN; lưu lượng Access chuyển mượt qua uplink `Gi0/2` |
| **4** | Đứt WAN trên Router Active `BR1-R1` | `shutdown Gi0/0` trên `BR1-R1` | `show standby brief` trên `BR1-R1` & `BR1-R2` | Priority trên `BR1-R1` tụt `105 -> 95 (< 100)`; `BR1-R2` chiếm quyền Active 9 VLAN tức thì |
| **5** | Hỏng Switch `BR1-SW1` tại Flagship | Tắt nguồn `BR1-SW1` hoặc `shutdown Po1` | `ping 10.10.20.10` từ `BR1-OFF1` | Cụm thiết bị gắn `BR1-SW2` vẫn vận hành qua `BR1-R2` |
| **6** | Mất toàn bộ WAN chi nhánh S | `shutdown Gi0/0` & `Gi0/1` trên `BR3-R` | `ipconfig /renew` trên `BR3-POS1` | DHCP cục bộ trên `BR3-R` vẫn cấp IP, duy trì thu ngân offline |
| **7** | Thảm họa sập toàn bộ site HQ | Tắt nguồn `EDGE1`, `EDGE2`, `CORE1`, `CORE2` | `ping 10.11.20.10` & mở `http://10.11.20.10` từ các nhánh | 4 chi nhánh chuyển sang `Tunnel3 -> DR-R`, truy cập máy chủ `DR-SRV` |
| **8** | Tính Kế thừa (`RIPv2 <-> OSPF BR4`) | Trên `BR4-LEG-PC1` (`192.168.40.50`) | `ping 10.10.20.10`; `show ip route rip` trên `BR4-GW` | Kho dược cũ (`192.168.40.0/24`, `192.168.41.0/24`) thông suốt 2 chiều với HQ, DR & các nhánh |
| **9** | Không Blackhole & Không Spoke-Transit | Cô lập `BR1` (`shutdown Gi0/0` cả `BR1-R1` & `R2`) | `show ip route 10.100.0.0` trên `CORE1` | Tuyến `10.100.0.0/22` biến mất sạch trên HQ, không bẻ gói tin qua `BR3-R` |
| **10** | Bảo mật Phân vùng & DMZ Public | Kiểm tra từ `Guest-Laptop`, `POS1`, `INET-SRV` | Guest `ping 10.10.20.10` (Chặn) & `8.8.8.8` (OK); `INET-SRV` mở `http://45.120.88.10` (OK); `POS1` `ping 8.8.8.8` (Chặn) | Cô lập hoàn toàn vùng nhạy cảm theo chuẩn GSP/PCI-like và công khai DMZ thành công |
