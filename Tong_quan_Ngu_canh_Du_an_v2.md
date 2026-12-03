# TỔNG QUAN NGỮ CẢNH DỰ ÁN: THIẾT KẾ & MÔ PHỎNG MẠNG CHUỖI NHÀ THUỐC ĐA CHI NHÁNH (PHIÊN BẢN v2)

> **Mục đích tài liệu:** Đóng gói trọn vẹn **ý tưởng thiết kế, kiến trúc topology, quy hoạch địa chỉ & cấu hình kỹ thuật (kèm các bản vá v2.1), bản đồ tệp dự án và phân chia công việc 3 vai trò** vào một tài liệu duy nhất để đọc nhanh trước khi chạy thực nghiệm hoặc bảo vệ đồ án.
>
> **Tài liệu gốc trong dự án:**
> - Báo cáo hoàn chỉnh: [Bao_cao_hoan_chinh_Thiet_ke_mang_Chuoi_Nha_thuoc_v2.md](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Bao_cao_hoan_chinh_Thiet_ke_mang_Chuoi_Nha_thuoc_v2.md)
> - Từ điển thuật ngữ & từ viết tắt: [Tu_dien_Thuat_ngu_va_Tu_viet_tat_v2.md](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Tu_dien_Thuat_ngu_va_Tu_viet_tat_v2.md)
> - Gói bàn giao Thành viên 1 (Cisco Packet Tracer 9.0.0): [Package_1_Cisco_PacketTracer](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Package_1_Cisco_PacketTracer)
> - Gói bàn giao Thành viên 2 (`ns-3` C++17 Ubuntu VM): [Package_2_ns3_Simulation](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Package_2_ns3_Simulation)

---

## Phần 1 — Ý tưởng, Bối cảnh Nghiệp vụ & Cơ sở Thiết kế

### 1.1. Mục tiêu & Quy mô Hệ thống

Đề tài xây dựng kiến trúc mạng doanh nghiệp hoàn chỉnh cho một **Chuỗi Nhà thuốc & Dược phẩm đa chi nhánh** (phiên bản **v2**), mô phỏng theo mô hình đa phân khu gồm **7 phân khu**, **57 thiết bị** (`24` thiết bị mạng + `5` máy chủ + `28` thiết bị đầu cuối đại diện) và **64 liên kết**.

### 1.2. Minh bạch Học thuật & 4 Nguồn Tham khảo Công khai

- **Minh bạch nguồn gốc:** Không có doanh nghiệp hoặc chuỗi nhà thuốc thương mại nào công khai sơ đồ mạng hay tập cấu hình router nội bộ lên Internet. Vì vậy, thiết kế v2 không sao chép cấu hình rò rỉ, mà được kiến trúc theo phương pháp **Top-Down Network Design** từ **4 nhóm chuẩn & tài liệu công khai**:
  1. **Cisco Validated Designs (CVD):** *Enterprise Campus 3.0 / ECNM* (tách lớp Access, Collapsed Core, WAN Edge, Service Provider, Management), *Collapsed Core 2-Tier* (`CORE1/CORE2`), *Cisco SAFE* (phân vùng bảo mật & DMZ), *Unified Branch S/M/L* (`BR3` Small, `BR2` Medium, `BR1` Large), và *Retail & PCI Profile*.
  2. **Pháp lý ngành Dược (Việt Nam & Quốc tế):**
     - **Thông tư `02/2018/TT-BYT` (GPP — Thực hành tốt cơ sở bán lẻ thuốc):** Bắt buộc quầy thu ngân/đơn thuốc (`VLAN 10 POS`) kết nối ổn định, bảo mật với hệ thống ERP và liên thông Hệ thống Cơ sở Dữ liệu Dược Quốc gia (`moh.gov.vn`).
     - **Thông tư `36/2018/TT-BYT` (GSP) & `WHO TRS 961 Annex 9`:** Bắt buộc kho lạnh vắc-xin/sinh phẩm (`+2°C .. +8°C`, `VLAN 31 COLD`) có cảm biến ghi nhận và cảnh báo nhiệt độ tự động liên tục 24/7.
  3. **Tiêu chuẩn An ninh mạng Quốc tế:** **PCI-DSS v4.0** (tách `POS` khỏi mạng văn phòng & Wi-Fi khách), **NIST SP 800-41r1** (tách vùng `DMZ` công khai dịch vụ Web), **NIST SP 800-82r3** (phân vùng OT/IoT/Camera tách khỏi hệ thống máy chủ lõi).
  4. **Chuẩn Giao thức Mở & Hàng đợi hiện đại:** `OSPFv2/v3` (`RFC 2328 / 5340`), `eBGP-4` (`RFC 4271`), `IEEE 802.1Q / 802.1w Rapid-PVST+ / 802.3ad LACP`, `GRE over IPsec AES-256/SHA`, `FQ-CoDel` (`RFC 8290`), `COBALT` (`CoDel + BLUE`), `TCP CUBIC` (`RFC 8312`) và `TCP BBR` kèm `Packet Pacing`.

### 1.3. Phân tích 4 Tính chất Cốt lõi của Thiết kế v2

| Tiêu chí | Giải pháp kiến trúc cụ thể trong Dự án v2 | Giá trị thực tiễn & Minh chứng kiểm thử |
| :--- | :--- | :--- |
| **1. Tính Thực tế** | Tách 9–11 VLAN theo đúng nghiệp vụ nhà thuốc (`POS`, `COLD`, `VOIP`, `DMZ`, `GUEST`, `CAM`...); mô phỏng Internet 2 nhà mạng độc lập (`ISP-A AS 100`, `ISP-B AS 200`, `eBGP`) tách khỏi mạng Private; cấp Public PI `45.120.88.0/28` + Static NAT DMZ (`45.120.88.10`) + Split-Horizon DNS (`shop.pharma.vn`); bật **Local Internet Breakout (DIA PAT)** cho Office/Guest tại chi nhánh và tự chuyển về Central NAT qua `EDGE2` khi đứt WAN chính. | Không lãng phí băng thông VPN qua HQ cho lưu lượng Guest/Office; phản ánh đúng nghiệp vụ chuỗi bán lẻ dược phẩm chuẩn GPP/GSP (`T1`, `T2`, `T10`). |
| **2. Tính Mở rộng** | Thiết kế HQ dạng module tách `Edge / Core / Access / Server Farm`; quy hoạch Supernet chi nhánh theo công thức `10.100.(4×(n-1)).0/22` (mở rộng mượt tới **64 chi nhánh**); tách **mỗi chi nhánh một OSPF Area độc lập** (`Area 10 + n`, tức `Area 11..14`) kết hợp tóm tắt ABR `area <id> range <subnet> 255.255.252.0`. | Mở chi nhánh mới `BR5..BR64` chỉ cần thêm Area `10+n` + 1 dòng tóm tắt trên 3 Hub, bảng định tuyến `Area 0` không phình và **triệt tiêu lỗi Blackhole / Spoke-Transit** (`T9`). |
| **3. Tính Kế thừa** | Tại `BR4` (mô hình sau sáp nhập M&A), giữ lại hạ tầng kho dược cũ (`Router 1941 BR4-LEG-R` + `Switch 2950-24 BR4-LEG-SW` chạy `PVST`, `192.168.40.0/23`, định tuyến `RIPv2`), tích hợp qua ranh giới L3 `VLAN 49` (`192.168.49.0/30`) với `Mutual Redistribution` có kiểm soát sang `OSPF Area 14`; triển khai **Dual-Stack IPv6 + `OSPFv3`** tại lõi HQ và dùng 100% chuẩn mở (không dùng `EIGRP`/`VTP`/`PAgP`). | Tránh phải thay bỏ toàn bộ thiết bị cũ sau M&A, tránh phụ thuộc 1 hãng, sẵn sàng chuyển tiếp IPv6 tương lai (`T8`, `T11`). |
| **4. Tính Chịu lỗi** | **Zero SPOF** mọi tầng: Dual-ISP (`ISP-A + ISP-B`) ở mọi site; **3 tầng VPN Hub** (`EDGE1 cost 10` $\rightarrow$ `EDGE2 cost 50` $\rightarrow$ `DR-R cost 200`); **Dual-DCI** HQ–DR (`Tunnel10/20`); `CORE1/CORE2` ghép `LACP Po1` + `HSRP Track` cả 2 uplink (`115/100`); `BR1` dự phòng kép cả `Router` (`HSRP Track WAN`) & `Switch` (`Po1`); `BR1/BR2` dùng Dual DHCP Helper (`HQ + DR`); `BR3/BR4` dùng Local DHCP bán hàng offline. | Mất 1 đường ISP, 1 Router Hub, 1 Switch Core hoặc sập toàn bộ HQ vẫn tự chuyển mạch duy trì POS/ERP/Web (`T1..T7`). |

### 1.4. Chiến lược Mô phỏng Bổ trợ Kép (`Packet Tracer 9.0.0` + `ns-3`)

- **Cisco Packet Tracer 9.0.0 (Control Plane & Security — 57 thiết bị):** Kiểm chứng chính xác cấu hình IOS, `VLAN`, `Rapid-PVST+`, `LACP`, `HSRP Track`, `OSPF Multi-Area`, `eBGP`, `RIPv2 <-> OSPF`, `Static NAT / PAT`, `ACL`, `AAA TACACS+`, `SSHv2`, `DHCP Snooping/DAI`, `IPv6 OSPFv3` qua **12 kịch bản (`T1..T12`)**.
- **`ns-3` C++17 (Data Plane Digital Twin WAN — 10 vai trò / 11 nút):** Do Packet Tracer không mô phỏng được hàng đợi theo băng thông vật lý thực, *Bufferbloat*, mất gói xác suất `1%–5%` trên 4G, *FQ-CoDel*, hay *TCP BBR*, nhóm trích xuất đường cổ chai WAN trọng yếu vào `ns-3` để:
  1. Phơi bày 3 điểm nghẽn Data Plane ở chế độ mặc định (*Baseline*).
  2. Tối ưu thuật toán hàng đợi & QoS WAN (**Kịch bản 1: `FQ-CoDel / COBALT` vs `Cisco PM-WAN-QOS Tail-Drop`**).
  3. Tối ưu kiểm soát tắc nghẽn giao vận & kích thước khung đường hầm (**Kịch bản 2: `TCP BBR + Packet Pacing + MSS 1360 + FQ-CoDel` vs `CUBIC / NewReno`**).

---

## Phần 2 — Kiến trúc Topology & Quy hoạch Địa chỉ

### 2.1. Bảng Tổng hợp 7 Phân khu (`57` Thiết bị, `64` Liên kết)

| Phân khu | Vai trò / Hạng Site | Thiết bị chính | Dải mạng / Public IP | Định tuyến & Cơ chế đặc trưng |
| :--- | :--- | :--- | :--- | :--- |
| **ISP / Internet** | 2 Nhà mạng độc lập (`3` TB) | `ISP-A` (`AS 100`), `ISP-B` (`AS 200`), `INET-SRV` | `203.0.113.0/24`, `198.51.100.0/24`, `192.0.2.0/30`, `8.8.8.0/24` | `eBGP` (`AS 100 <-> AS 200`); `INET-SRV` (`8.8.8.8`) làm Public DNS + HTTP (`moh.gov.vn`, `shop.pharma.vn`) |
| **HQ (Trụ sở)** | Enterprise Modular (`17` TB, `AS 65001`) | `EDGE1`, `EDGE2`, `CORE1`, `CORE2`, `ACC-SW1`, `ACC-SW2`, `SRV-SW`, `HQ-SRV1`, `HQ-SRV2`, `DMZ-WEB` + 7 đầu cuối | `10.10.0.0/16` (`VLAN 15,20,30,40,50,60,70,99`), Public PI `45.120.88.0/28`, IPv6 `2001:DB8:10::/48` | Dual-Hub (`EDGE1/2`), `LACP Po1`, `HSRP Track` (`115/100`), `Rapid-PVST+`, `OSPF Area 0` + `IPv6 OSPFv3` + `eBGP` |
| **DR (Dự phòng)** | Disaster Recovery (`3` TB, `AS 65002`) | `DR-R` (Dual-ISP, Hub 3), `DR-SW`, `DR-SRV` | `10.11.20.0/24` (Server), `10.11.99.0/24` (MGMT) | Nối kép `ISP-A` & `ISP-B`; **Dual-DCI** về HQ (`Tunnel10/20`); ERP Replica + Backup DHCP/DNS |
| **`BR1` (Lớn — L)** | Flagship (`10` TB) | `BR1-R1`, `BR1-R2`, `BR1-SW1`, `BR1-SW2` + 6 đầu cuối | `10.100.0.0/22` (9 VLAN) | `OSPF Area 11`; HSRP Track WAN (`105/100`) + Switch `LACP Po1` + Dual Helper (`HQ + DR`) |
| **`BR2` (Vừa — M)** | Chuẩn (`7` TB) | `BR2-R1`, `BR2-R2`, `BR2-SW` + 4 đầu cuối | `10.100.4.0/22` (9 VLAN) | `OSPF Area 12`; HSRP Track WAN (`105/100`) + 1 Switch + Dual Helper (`HQ + DR`) |
| **`BR3` (Nhỏ — S)** | Tối ưu CAPEX (`7` TB) | `BR3-R` (Dual-WAN), `BR3-SW` + 5 đầu cuối | `10.100.8.0/22` (9 VLAN) | `OSPF Area 13`; **Local DHCP** 8 pool trên Router + Local DIA (`ACL-NAT-DIA`) |
| **`BR4` (Kế thừa M&A)** | Chi nhánh mới + Kho cũ (`10` TB) | Mới: `BR4-GW`, `BR4-SW`; Cũ: `BR4-LEG-R` (`1941`), `BR4-LEG-SW` (`2950-24`) + 6 đầu cuối | Mới: `10.100.12.0/22`; Transit `VLAN 49`: `192.168.49.0/30`; Cũ: `192.168.40.0/24`, `192.168.41.0/24` | `OSPF Area 14` <-> `RIPv2` trên `BR4-GW`; `2950-24` chạy `PVST` cổ điển |

### 2.2. Sơ đồ Physical Underlay & Logical Overlay (Packet Tracer 9.0.0)

```mermaid
flowchart TD
    INET["INET-SRV (8.8.8.8/24) Public DNS/HTTP"] ---|"Gi1/0/8"| ISPA["ISP-A (3650-24PS, AS 100)"]
    ISPA ---|"Gi1/0/7 eBGP 192.0.2.0/30"| ISPB["ISP-B (3650-24PS, AS 200)"]

    ISPA ---|"Gi1/0/1 -> Gi0/0"| EDGE1["EDGE1 (2911, Hub 1, AS 65001)"]
    ISPB ---|"Gi1/0/1 -> Gi0/0"| EDGE2["EDGE2 (2911, Hub 2, AS 65001)"]
    EDGE1 ---|"Gi0/1, Gi0/2"| CORE1["CORE1 (3650-24PS, IPv4/IPv6)"]
    EDGE1 ---|"Gi0/2 -> Gi1/0/1"| CORE2["CORE2 (3650-24PS, IPv4/IPv6)"]
    EDGE2 ---|"Gi0/1 -> Gi1/0/2"| CORE1
    EDGE2 ---|"Gi0/2 -> Gi1/0/2"| CORE2
    CORE1 <==>|"Gi1/0/23-24 LACP Po1"| CORE2

    CORE1 ---|"Gi1/0/3"| ACC1["ACC-SW1 (Office & VoIP)"]
    CORE2 ---|"Gi1/0/3"| ACC1
    CORE1 ---|"Gi1/0/4"| ACC2["ACC-SW2 (IoT, Cam, Guest)"]
    CORE2 ---|"Gi1/0/4"| ACC2
    CORE1 ---|"Gi1/0/5"| SRVSW["SRV-SW (Server & DMZ)"]
    CORE2 ---|"Gi1/0/5"| SRVSW
    SRVSW ---|"VLAN 20"| HQSRV1["HQ-SRV1 (10.10.20.10)"]
    SRVSW ---|"VLAN 20"| HQSRV2["HQ-SRV2 (10.10.20.11)"]
    SRVSW ---|"VLAN 15 DMZ"| DMZWEB["DMZ-WEB (10.10.15.10 / 45.120.88.10)"]

    ISPA ---|"Gi1/0/6 -> Gi0/0"| DRR["DR-R (2911, Hub 3, AS 65002)"]
    ISPB ---|"Gi1/0/2 -> Gi0/1"| DRR
    DRR ---|"Gi0/2 Trunk"| DRSW["DR-SW (2960-24TT)"]
    DRSW ---|"VLAN 20"| DRSRV["DR-SRV (10.11.20.10)"]

    ISPA ---|"Gi1/0/2 -> Gi0/0"| BR1R1["BR1-R1 (2911)"]
    ISPB ---|"Gi1/0/3 -> Gi0/0"| BR1R2["BR1-R2 (2911)"]
    BR1R1 ---|"Gi0/1"| BR1SW1["BR1-SW1 (2960)"]
    BR1R2 ---|"Gi0/1"| BR1SW2["BR1-SW2 (2960)"]
    BR1SW1 <==>|"Fa0/23-24 LACP Po1"| BR1SW2

    ISPA ---|"Gi1/0/3 -> Gi0/0"| BR2R1["BR2-R1 (2911)"]
    ISPB ---|"Gi1/0/4 -> Gi0/0"| BR2R2["BR2-R2 (2911)"]
    BR2R1 ---|"Gi0/1"| BR2SW["BR2-SW (2960)"]
    BR2R2 ---|"Gi0/1 -> Gi0/2"| BR2SW

    ISPA ---|"Gi1/0/4 -> Gi0/0"| BR3R["BR3-R (2911 Dual-WAN)"]
    ISPB ---|"Gi1/0/5 -> Gi0/1"| BR3R
    BR3R ---|"Gi0/2 Trunk"| BR3SW["BR3-SW (2960)"]

    ISPA ---|"Gi1/0/5 -> Gi0/0"| BR4GW["BR4-GW (2911 Dual-WAN)"]
    ISPB ---|"Gi1/0/6 -> Gi0/1"| BR4GW
    BR4GW ---|"Gi0/2 Trunk"| BR4SW["BR4-SW (2960)"]
    BR4SW ---|"VLAN 49 Transit -> Gi0/0"| BR4LEGR["BR4-LEG-R (1941, RIPv2)"]
    BR4LEGR ---|"Gi0/1 Trunk"| BR4LEGSW["BR4-LEG-SW (2950-24, PVST)"]
```

```mermaid
flowchart LR
    subgraph A0["OSPF Area 0 (Backbone) + IPv6 OSPFv3"]
        CORE["CORE1 & CORE2 (10.10.0.0/16 + IPv6)"]
        E1["EDGE1 Hub 1 (Default OSPF)"]
        E2["EDGE2 Hub 2 (Link Cost 50)"]
        DR["DR-R Hub 3 (Dual-ISP)"]
        CORE --- E1
        CORE ---|"cost 50"| E2
        E1 -.->|"Tunnel10 DCI1: 172.16.100.0/30"| DR
        E2 -.->|"Tunnel20 DCI2: 172.16.100.4/30"| DR
    end

    BR1["BR1 (Area 11: 10.100.0.0/22)"]
    BR2["BR2 (Area 12: 10.100.4.0/22)"]
    BR3["BR3 (Area 13: 10.100.8.0/22)"]
    BR4["BR4-GW (Area 14: 10.100.12.0/22)"]
    BR4L["BR4-LEG-R (RIPv2: 192.168.40.0/23)"]

    E1 ==>|"Tunnel101..104: 172.16.1.0/30..12/30"| BR1
    E1 ==>|"Tunnel102"| BR2
    E1 ==>|"Tunnel103"| BR3
    E1 ==>|"Tunnel104"| BR4
    E2 -.->|"Tunnel201..204: 172.16.2.0/30..12/30"| BR1
    E2 -.->|"Tunnel202"| BR2
    E2 -.->|"Tunnel203"| BR3
    E2 -.->|"Tunnel204"| BR4
    DR -.->|"Tunnel301..304: 172.16.3.0/30..12/30"| BR1
    DR -.->|"Tunnel302"| BR2
    DR -.->|"Tunnel303"| BR3
    DR -.->|"Tunnel304"| BR4
    BR4 <-->|"VLAN 49: 192.168.49.0/30 (RIPv2 <-> OSPF E2)"| BR4L
```

### 2.3. Mô hình Digital Twin WAN trên `ns-3` (10 Vai trò / 11 Nút)

```mermaid
flowchart LR
    V["BR-VoIP (G.711 EF 0xb8)"] --> BRGW["BR-GW (QoS/QueueDisc)"]
    P["BR-POS-COLD (TCP MSS 1360)"] --> BRGW
    C["BR-CAM-GUEST (Bulk Saturate)"] --> BRGW
    BRGW -->|"ISP-A: 20 Mbps, 12 ms, cost 10"| ISPA["ISP-A (Underlay)"]
    BRGW -->|"ISP-B/4G: 10 Mbps, 30 ms, cost 50/200"| ISPB["ISP-B (Backup/4G)"]
    ISPA --> EDGE1["EDGE1 (Hub 1, cost 10)"]
    ISPB --> EDGE2["EDGE2 (Hub 2, cost 50)"]
    ISPB --> DRR["DR-R (Hub 3, cost 200)"]
    EDGE1 ---|"DCI1: 20 Mbps, 15 ms, cost 20"| DRR
    EDGE2 ---|"DCI2: 10 Mbps, 20 ms, cost 25"| DRR
    EDGE1 --> HQSRV1["HQ-SRV1 (10.10.20.10)"]
    EDGE2 --> HQSRV1
    DRR --> DRSRV["DR-SRV (10.11.20.10)"]
```

### 2.4. Quy hoạch VLAN, Máy chủ & Dải IP Trọng yếu

- **VLAN tại HQ (`10.10.<V>.0/24`):** `15` (`DMZ`, VIP `.1`), `20` (`SERVER`, IPv6 `2001:DB8:10:20::/64`), `30` (`IOT`), `40` (`OFFICE`, IPv6 `2001:DB8:10:40::/64`), `50` (`VOIP`), `60` (`GUEST`), `70` (`CAM`), `99` (`MGMT`, IPv6 `2001:DB8:10:99::/64`).
- **VLAN tại 4 Chi nhánh (`10.100.<base>..`): 9 VLAN nghiệp vụ** `10 POS`, `30 IOT`, `31 COLD`, `80 KIOSK`, `40 OFFICE`, `50 VOIP`, `60 GUEST`, `70 CAM`, `99 MGMT` (riêng `BR4-GW` có thêm `VLAN 49 Transit`: `192.168.49.1/30` <-> `BR4-LEG-R .2/30`).
- **5 Máy chủ (`Server-PT`):**
  1. `HQ-SRV1` (`10.10.20.10`, `2001:DB8:10:20::10/64`): ERP Primary HTTP, Central DHCP (`HQ + BR1 + BR2`), Split-Horizon DNS (`shop.pharma.vn -> 10.10.15.10`), TFTP (`option 150`).
  2. `HQ-SRV2` (`10.10.20.11`): AAA `TACACS+` (`Tacacs@2026`, `49` Client IP), `NTP`, `Syslog`, `IoT`.
  3. `DMZ-WEB` (`10.10.15.10` / Static NAT `45.120.88.10`): Cổng đặt thuốc `shop.pharma.vn`.
  4. `DR-SRV` (`10.11.20.10`): ERP DR Replica HTTP, Backup DNS, Backup DHCP (`BR1/BR2` cấp từ dải `.40+` tránh trùng lease HQ).
  5. `INET-SRV` (`8.8.8.8`): Public DNS (`moh.gov.vn -> 8.8.8.8`, `shop.pharma.vn -> 45.120.88.10`) + HTTP Test.

---

## Phần 3 — Tổng hợp Cấu hình Kỹ thuật, Bản vá v2.1 & Bản đồ Tệp

### 3.1. Tóm tắt Cấu hình theo Từng lớp

- **Layer 2 (`CORE1/2`, `ACC-SW1/2`, `SRV-SW`, `BR1..BR4 SW`):** `Rapid-PVST+` căn Root Bridge trùng HSRP Active (`VLAN 15,20,40,99` trên `CORE1`, `30,50,60,70` trên `CORE2`); `LACP Po1` mode `active`; `ip dhcp snooping` + **`no ip dhcp snooping information option`** (bắt buộc cho DHCP Relay trong PT) + `trust` uplink & `SRV-SW Fa0/1`; `DAI` (`ip arp inspection`); `port-security max 2` + `portfast` + `bpduguard`; `switchport voice vlan 50`. (Riêng `BR4-LEG-SW` `2950-24` dùng `PVST` mặc định.)
- **Layer 3, WAN & Legacy:** `HSRP Track` (`CORE1/2` priority `115/100` track `Gi1/0/1` & `Gi1/0/2`; `BR1/2` `105/100` track `Gi0/0`); `OSPFv2` Multi-Area (`Area 0, 11..14`), `14` đường hầm GRE over IPsec (`IKEv1 AES-256/SHA/DH5`, `PSK Pharma@2026`, route `/32` tĩnh chống recursive routing); `eBGP` trên `ISP-A`, `ISP-B`, `EDGE1`, `EDGE2`, `DR-R`; `BR4-GW` chạy `redistribute rip metric 20 subnets` <-> `redistribute ospf 1 metric 2` + `default-information originate`; `CORE1/2` chạy song song `IPv6 OSPFv3` (`router-id`, `area 0`).
- **Security, QoS & FCAPS:** 5 bộ ACL (`ACL-DMZ-ISOLATE`, `ACL-GUEST-ISOLATE`, `ACL-POS-ISOLATE`, `ACL-COLD-ISOLATE`, `ACL-MGMT-VTY`); `PM-WAN-QOS` (`CM-VOIP` `priority percent 20`, `CM-POS-COLD` `bandwidth percent 35`, `class-default` `45%`) trên `9` Router `2911`; đăng nhập tập trung về `HQ-SRV2` (`SSHv2`, `AAA TACACS+`, `NTP`, `Syslog`, `SNMPv2 PharmaRO`).
  - *Thông tin đăng nhập thiết bị PT:* Enable `Cisco@2026`; Local `admin` / `Admin@2026`; SSH TACACS+ `netadmin` / `PharmaNet@2026`.

### 3.2. Các Bản vá Đã Áp dụng Sẵn (Cisco v2.1 & `ns-3` C++17)

- **Cisco Packet Tracer 9.0.0 — 9 Hotfixes trong [patch_hotfix_v2.js](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Package_1_Cisco_PacketTracer/patch_hotfix_v2.js) (đồng bộ sẵn trong 24 file [configs_v2](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Package_1_Cisco_PacketTracer/configs_v2)):**
  1. `SRV-SW Fa0/1` bật `ip dhcp snooping trust`;
  2. Sửa 2 dây trên `BR4-SW` (`BR4-OFF1 -> Fa0/11`, `BR4-AP-GUEST -> Fa0/15`);
  3. `BR4-GW` thêm `network 192.168.49.0 0.0.0.3 area 14`;
  4. Thu hẹp `ACL-QOS-POS-COLD` trên `9` Router `2911` về đúng `3` IP Server (`10.10.20.10`, `10.10.20.11`, `10.11.20.10`, 6 dòng);
  5. Bổ sung DNS `DR-SRV`, `4` Client IP chi nhánh vào `HQ-SRV2` AAA (`49` clients) & cấp lại DHCP + nguồn 2 IP Phone `7960`;
  6. Bỏ `passive-interface default` trên 9 Router `2911` và gắn `passive-interface` tường minh từng cổng LAN/WAN/Lo0 để mở khóa 14 GRE Tunnels trong PT 9.0.0;
  7. Thêm static `0.0.0.0/0` + plain `default-information originate` trên `EDGE1/EDGE2/DR-R` (thay BGP `default-originate` không có trên PT 9.0.0) và đặt `ip ospf cost 50` trên `EDGE2 Gi0/1-2` + `CORE1/2 Gi1/0/2` giữ thứ tự Hub 1 < Hub 2 < Hub 3;
  8. Sửa `BR4-GW` thành `redistribute rip metric 20 subnets`, bỏ `distribute-list 49` và bỏ `passive-interface default` trong `router rip`;
  9. Bỏ `match protocol rtp` trên `CM-VOIP` (chỉ giữ `match ip dscp ef`) & `write memory`.
- **`ns-3` C++17 — 5 Bản vá tương thích biên dịch & runtime:**
  1. Dọn `scratch/ns3_simulation/` tránh lỗi `multiple definition of 'main'` khi build `scratch/` trong [run_all_ns3.sh](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Package_2_ns3_Simulation/ns3_simulation/run_all_ns3.sh);
  2. `pharma_wan_baseline.cc`: bỏ `PfifoFastIpv4PacketFilter` thừa, dùng `QueueSizeValue`, `PointerValue` cho `BurstErrorModel`, hỗ trợ kép `PingHelper` (`>=3.38`) & `V4PingHelper` (`<=3.37`);
  3. `pharma_opt_scenario1_aqm_qos.cc`: đưa `PharmaQosPacketFilter` vào `namespace ns3`, `DynamicCast<Ipv4QueueDiscItem>`, bổ sung `QueueDiscClass` + `FifoQueueDisc` trong Band 0 `TbfQueueDisc`, `SetDefaultFailSafe`;
  4. `pharma_opt_scenario2_tcp_wan.cc`: `ConnectWithoutContextFailSafe` (`SocketList/*`), `SetDefaultFailSafe`, chỉnh `--mode=all` tự xuất luôn `ns3_timeseries_*_ISP-B.csv` không bị ghi đè file 60 dòng;
  5. Cập nhật `plot_from_ns3_csv.py` (hỗ trợ cả `--csv-dir` và `--input-dir`) và chuẩn hóa Unix `LF` cho `run_all_ns3.sh`.

### 3.3. Bản đồ Thư mục Dự án (Đầu mối Tệp Hiện tại)

- [Tong_quan_Ngu_canh_Du_an_v2.md](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Tong_quan_Ngu_canh_Du_an_v2.md) — Tài liệu ngữ cảnh tổng hợp nhanh (file này)
- [Bao_cao_hoan_chinh_Thiet_ke_mang_Chuoi_Nha_thuoc_v2.md](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Bao_cao_hoan_chinh_Thiet_ke_mang_Chuoi_Nha_thuoc_v2.md) — Báo cáo đầy đủ 4 chương + Kết luận + Tài liệu tham khảo
- [Tu_dien_Thuat_ngu_va_Tu_viet_tat_v2.md](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Tu_dien_Thuat_ngu_va_Tu_viet_tat_v2.md) — Từ điển thuật ngữ & từ viết tắt toàn dự án
- [Package_1_Cisco_PacketTracer](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Package_1_Cisco_PacketTracer) (`35` file): `.pkt`, `configs_v2/` (`24` file), `patch_hotfix_v2.js`, `auto_verify_12_tests_pt.js`, `build_pharma_v2.js`, `PT_cau_hinh_chi_tiet_v2.txt`, `PT_ke_hoach_IP_va_thiet_bi_v2.xlsx`, các hướng dẫn & `screenshots_to_capture/`
- [Package_2_ns3_Simulation](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Package_2_ns3_Simulation) (`18` file): `README_HUONG_DAN_NS3.md`, `screenshots_to_capture/_CHECKLIST_DAT_TEN_ANH.txt`, `ns3_simulation/` (`pharma_wan_baseline.cc`, `pharma_opt_scenario1_aqm_qos.cc`, `pharma_opt_scenario2_tcp_wan.cc`, `run_all_ns3.sh`, `plot_from_ns3_csv.py`, `CMakeLists.txt`, 3 thuyết minh `.md`, `results/`, `results_python_reference/`)

---

## Phần 4 — Phân chia Công việc Nhóm & Quy trình Nghiệm thu

### 4.1. Thành viên 1 — Cisco Packet Tracer 9.0.0 (`Package_1_Cisco_PacketTracer/`)

- **Phạm vi:** Mở [Pharma_Enterprise_Network_v2.pkt](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Package_1_Cisco_PacketTracer/Pharma_Enterprise_Network_v2.pkt), chạy [patch_hotfix_v2.js](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Package_1_Cisco_PacketTracer/patch_hotfix_v2.js) qua **Edit File Script Module**, sau đó chạy [auto_verify_12_tests_pt.js](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Package_1_Cisco_PacketTracer/auto_verify_12_tests_pt.js) và rà soát chi tiết theo [Huong_dan_kiem_thu_12_kich_ban_v2.md](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Package_1_Cisco_PacketTracer/Huong_dan_kiem_thu_12_kich_ban_v2.md) (`T1..T12`: Failover `BR3`, sập `EDGE1`, sập `CORE1`, HSRP Track `BR1`, sập `BR1-SW1` LACP, `BR3` Offline Local DHCP, sập toàn HQ -> DR, Kế thừa `BR4` RIPv2<->OSPF, Chống Blackhole/Spoke-Transit, Bảo mật ACL/Split-DNS/DMZ, IPv6 OSPFv3, FCAPS/AAA/7960/QoS).
- **Sản phẩm bàn giao:** File `verify_T1_T12_report.txt` + **15 ảnh màn hình** (`IMG-PT-00`..`IMG-PT-T12`) lưu trong `Package_1_Cisco_PacketTracer/screenshots_to_capture/`. *(Hướng dẫn chi tiết: [README_HUONG_DAN_CISCO.md](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Package_1_Cisco_PacketTracer/README_HUONG_DAN_CISCO.md).)*

### 4.2. Thành viên 2 — Mô phỏng Data Plane & Tối ưu Thuật toán `ns-3` (`Package_2_ns3_Simulation/`)

- **Phạm vi:** Đưa mã nguồn C++17 `ns-3` sang **máy ảo VMware Ubuntu đã cài `ns-3`**, biên dịch & chạy đủ **3 kịch bản** (bằng `run_all_ns3.sh` hoặc chạy lẻ từng mục tiêu):
  - **Kịch bản 0 — Baseline** (`pharma_wan_baseline.cc`, `--mode=all`, `23` lượt): `EXP A` Bufferbloat (`FifoQueueDisc` vs `PfifoFastQueueDisc`), `EXP B` Suy hao TCP (`RateErrorModel` & `BurstErrorModel` `0%..5%`), `EXP C` Sự cố cứng `Blackout` vs suy hao ngầm `Brownout` tại `t=20s`.
  - **Kịch bản 1 — Tối ưu AQM & QoS WAN** (`pharma_opt_scenario1_aqm_qos.cc`, `--scheme=All`, `35` cấu hình): So sánh `DropTail`, `PfifoFast`, `CiscoBuggy`, `CiscoFixed`, `PrioRed`, `Cobalt`, **`FqCoDel`** (khảo sát `Load 70..120%`, `Target 2/5/10 ms`, `VoIP Policer 15/20/25%`, `38 & 50` cuộc gọi).
  - **Kịch bản 2 — Tối ưu TCP WAN & MSS** (`pharma_opt_scenario2_tcp_wan.cc`, `--mode=all`, `60` lượt + tự xuất `TimeSeries` 1% loss): So sánh `NewReno` vs `CUBIC` vs **`TCP BBR + Packet Pacing`**, `MSS 1360` vs `1460` trên `MTU 1400` (tránh phân mảnh IPv4 $2\times$ suy hao), và chỉ số công bằng `Jain` trên `FIFO` vs `FQ-CoDel`.
- **Sản phẩm bàn giao:**
  - Thư mục `ns3_simulation/results/` chứa: `run_ns3_full.log`, `ns3_baseline_metrics.csv`, `opt1_aqm_qos_comparison.csv`, `ns3_opt2_tcp_wan_comparison.csv`, `ns3_timeseries_*.csv`, các file `flowmon_*.xml`, và **3 biểu đồ PNG `300 DPI`** (`fig1_baseline_congestion_loss_brownout.png`, `fig2_opt1_aqm_qos_vs_cisco.png`, `fig3_opt2_bbr_vs_cubic_newreno.png`) vẽ từ CSV C++ thật bằng `plot_from_ns3_csv.py`.
  - **5 ảnh chụp terminal Ubuntu** (`IMG-NS3-01`..`IMG-NS3-05`) lưu trong `Package_2_ns3_Simulation/screenshots_to_capture/`.

### 4.3. Tổng hợp Báo cáo & Bảo vệ

1. Khi Thành viên 1 & Thành viên 2 nộp lại `screenshots_to_capture/` và `results/`, thay thế 3 biểu đồ tham chiếu trong `Package_2_ns3_Simulation/ns3_simulation/results_python_reference/` bằng 3 biểu đồ C++ `ns-3` thật (hoặc trỏ ảnh Hình `4.2`, `4.3`, `4.4` trong `Bao_cao_hoan_chinh...` sang `results/`) và chèn 15 ảnh Packet Tracer + 5 ảnh Terminal Ubuntu vào Chương 4 (Bảng `4.2`–`4.5`).
2. Tra cứu nhanh khái niệm, thông số và chuẩn RFC/IEEE khi làm slide/vấn đáp trong [Tu_dien_Thuat_ngu_va_Tu_viet_tat_v2.md](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Tu_dien_Thuat_ngu_va_Tu_viet_tat_v2.md).
