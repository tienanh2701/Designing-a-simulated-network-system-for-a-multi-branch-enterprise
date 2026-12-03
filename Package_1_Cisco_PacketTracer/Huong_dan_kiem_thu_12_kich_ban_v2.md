# HƯỚNG DẪN DỰNG MỚI SẠCH (`build_pharma_v2.js` v2.1) & KIỂM THỬ 12 KỊCH BẢN (`T1..T12`)

> **Áp dụng cho:** File [build_pharma_v2.js](./build_pharma_v2.js) (`v2.1`) dựng mới ra `Pharma_Enterprise_Network_v2.pkt` trên **Cisco Packet Tracer 9.0.0**  
> **Đối chiếu thiết kế & cấu hình chuẩn:** [Thiet_ke_mang_doanh_nghiep_v2.md](./Thiet_ke_mang_doanh_nghiep_v2.md), [PT_cau_hinh_chi_tiet_v2.txt](./PT_cau_hinh_chi_tiet_v2.txt), [configs_v2](./configs_v2/)

---

## Phần 1. Dựng mới sạch từ đầu (`build_pharma_v2.js` v2.1 — Tích hợp sẵn 9 Hotfixes PT 9.0.0)

Bản script gốc [build_pharma_v2.js](./build_pharma_v2.js) (`v2.1`) **đã tích hợp sẵn 100% cả 5 điểm audit v2 lẫn 4 nhóm tương thích CLI Packet Tracer 9.0.0**, đồng thời tự trỏ đường dẫn lưu về `Package_1_Cisco_PacketTracer/Pharma_Enterprise_Network_v2.pkt`, tự chờ đúng prompt EXEC khi nạp CLI (`ensurePrivilegedExecForBuild`) và tự thử cấp lại DHCP nếu lần đầu kẹt SA IPsec (`stage6`). **Khi dựng mới bằng `build_pharma_v2.js`, bạn KHÔNG cần chạy `patch_hotfix_v2.js`.**

### Tổng hợp 9 điểm đã tích hợp sẵn trong `build_pharma_v2.js` (v2.1):
1. **`SRV-SW Fa0/1`:** Đã có sẵn `ip dhcp snooping trust` để không chặn `DHCPOFFER/DHCPACK` từ `HQ-SRV1` (`10.10.20.10`).
2. **`BR4-SW`:** Đã đấu sẵn `BR4-OFF1` vào `Fa0/11` (`VLAN 40 OFFICE`) và `BR4-AP-GUEST` vào `Fa0/15` (`VLAN 60 GUEST`).
3. **`BR4-GW`:** Đã có sẵn `network 192.168.49.0 0.0.0.3 area 14` trong `router ospf 1` để HQ/DR có tuyến hồi đáp về `BR4-LEG-R` (`192.168.49.2`) cho TACACS+/NTP/Syslog.
4. **QoS `ACL-QOS-POS-COLD` trên 9 Router `2911`:** Đã thu hẹp sẵn về đúng 3 máy chủ nghiệp vụ (`10.10.20.10`, `10.10.20.11`, `10.11.20.10`, 6 dòng) để Camera/Guest không lọt vào hàng đợi 35%.
5. **`DR-SRV` DNS & `HQ-SRV2` AAA TACACS+:** Đã nạp đủ `moh.gov.vn -> 8.8.8.8`, `syslog.pharma.vn -> 10.10.20.11` trên `DR-SRV`; nạp đủ `49` Client (kể cả 4 IP MGMT `BR1/BR2`) trên `HQ-SRV2` và tự verify/retry cấp DHCP 18 đầu cuối + cấp nguồn lại 2 IP Phone `7960`.
6. **Mở khóa OSPF trên toàn bộ 14 GRE Tunnels (`9` Router `2911`):** Bỏ `passive-interface default` và chỉ đặt `passive-interface` tường minh trên các cổng LAN/WAN/Loopback không chạy OSPF.
7. **Default Route WAN + Ưu tiên Hub 1 > Hub 2 > Hub 3:** Đặt `ip route 0.0.0.0 0.0.0.0 ...` + `default-information originate` trên `EDGE1/EDGE2/DR-R`, kết hợp `ip ospf cost 50` trên `EDGE2 Gi0/1-2` và `CORE1/CORE2 Gi1/0/2`.
8. **Chuẩn hóa `BR4-GW` RIPv2 ↔ OSPF:** Dùng đúng cú pháp `redistribute rip metric 20 subnets` (loại bỏ `distribute-list 49 out rip`) và bỏ `passive-interface default` trong `router rip`.
9. **Làm sạch `CM-VOIP`:** Chỉ giữ `match ip dscp ef` hợp lệ 100% trên PT 9.0.0, cuối bước nạp đều `write memory`.

### Cách 1 (Khuyến nghị): Chạy Auto-Verify chia 2 phần trên bản `.pkt` sạch

1. **Mở file `Pharma_Enterprise_Network_v2.pkt`** (hoặc nếu dựng mới từ trang trắng: vào **Extensions → Scripting → Edit File Script Module**, dán [build_pharma_v2.js](./build_pharma_v2.js) vào `main.js` → bấm **Run File** → đợi ~25s hiện popup → bấm **OK** → **Stop** → xóa `main.js` (`-`) → **Ctrl+S**).
2. **Nếu file `.pkt` chưa có 5 TabletPC & nguồn 2 IP Phone 7960 (~1 phút):**
   - **Cắm nguồn cho 2 IP Phone `7960` (`HQ-PHONE1` và `BR1-PHONE1`):** Mở tab **`Physical`** → kéo **`IP_PHONE_POWER_ADAPTER`** thả vào lỗ cắm nguồn.
   - **Kéo 5 chiếc `TabletPC-PT`** thả dưới 5 AP (`HQ-AP-GUEST` .. `BR4-AP-GUEST`), đặt đúng **`Display Name`** (`HQ-GUEST-TAB` .. `BR4-GUEST-TAB`) và **`SSID`** (`Pharma-Guest-HQ` .. `Pharma-Guest-BR4`) trong `Config -> Wireless0`.
   - Bấm **`Alt+D`** 3 lần → đảm bảo `main.js` trống → bấm **`Ctrl+S`** khóa bản `.pkt` sạch.
3. **Chạy tự động kiểm thử chia 2 phần (tránh crash & lây lỗi PT 9.0.0):**
   - **Phần 1 ([auto_verify_part1_pt.js](./auto_verify_part1_pt.js)):** Mở `.pkt` sạch → `Alt+D` x3–4 → dán vào `main.js` → **Run File** → chờ ~1–2.5 phút → kiểm tra `verify_part1_report.txt` → bấm **OK** → **Stop** → **Đóng PT chọn `No` (KHÔNG lưu)**.
   - **Phần 2 ([auto_verify_part2_pt.js](./auto_verify_part2_pt.js)):** Mở lại `.pkt` sạch → `Alt+D` x3–4 → dán vào `main.js` → **Run File** → chờ ~1.5–3.5 phút → kiểm tra `verify_part2_report.txt` → bấm **OK** → **Stop** → **Đóng PT chọn `No` (KHÔNG lưu)**.
4. **Chụp 15 ảnh minh chứng:** Làm trực tiếp theo bảng hướng dẫn chi tiết từng bước chờ & reset tại **Mục 5** của [README_HUONG_DAN_CISCO.md](./README_HUONG_DAN_CISCO.md).

---

### Cách 2 (Chỉ dùng để đối chiếu / kiểm tra thủ công từng phần trên CLI)

#### Bước 2.1. Bật DHCP Snooping Trust trên `SRV-SW`
Mở tab **CLI** của **`SRV-SW`**, đăng nhập (`admin` / `Admin@2026`, `enable` / `Cisco@2026`) và dán:
```ios
configure terminal
interface FastEthernet0/1
 description HQ-SRV1-Central-DHCP-Trusted
 ip dhcp snooping trust
end
write memory
```

#### Bước 2.2. Đổi 2 dây nối trên `BR4-SW` & làm sạch Port-Security
1. Trên sơ đồ **Logical** của Packet Tracer:
   - Xóa hoặc rút dây **`BR4-OFF1`** khỏi **`BR4-SW FastEthernet0/5`**, cắm lại vào **`BR4-SW FastEthernet0/11`** (`VLAN 40 OFFICE`).
   - Xóa hoặc rút dây **`BR4-AP-GUEST`** khỏi **`BR4-SW FastEthernet0/11`**, cắm lại vào **`BR4-SW FastEthernet0/15`** (`VLAN 60 GUEST`).
2. Mở **CLI** của **`BR4-SW`**, dán lệnh làm sạch bảng MAC `port-security` của 2 cổng cũ:
```ios
configure terminal
interface FastEthernet0/5
 shutdown
 no shutdown
interface FastEthernet0/11
 shutdown
 no shutdown
interface FastEthernet0/15
 no shutdown
end
write memory
```

#### Bước 2.3. Chuẩn hóa OSPF/RIPv2 & Default Route trên Router (nếu làm thủ công)
Mở **CLI** của **`BR4-GW`** (đã tích hợp sẵn trong `build_pharma_v2.js` v2.1):
```ios
configure terminal
no access-list 49
router ospf 1
 network 192.168.49.0 0.0.0.3 area 14
 redistribute rip metric 20 subnets
 no passive-interface default
 passive-interface Loopback0
 passive-interface GigabitEthernet0/0
 passive-interface GigabitEthernet0/1
 passive-interface GigabitEthernet0/2.49
router rip
 no passive-interface default
end
write memory
```

#### Bước 2.4. Chuẩn hóa `ACL-QOS-POS-COLD` trên cả 9 Router `2911`
Dán khối lệnh sau vào **CLI** của từng Router trong danh sách 9 Router: **`EDGE1`, `EDGE2`, `DR-R`, `BR1-R1`, `BR1-R2`, `BR2-R1`, `BR2-R2`, `BR3-R`, `BR4-GW`**:
```ios
configure terminal
no ip access-list extended ACL-QOS-POS-COLD
ip access-list extended ACL-QOS-POS-COLD
 permit ip any host 10.10.20.10
 permit ip any host 10.10.20.11
 permit ip any host 10.11.20.10
 permit ip host 10.10.20.10 any
 permit ip host 10.10.20.11 any
 permit ip host 10.11.20.10 any
end
write memory
```

#### Bước 2.5. Đồng bộ `DR-SRV` DNS & `HQ-SRV2` AAA TACACS+
1. Trên **`DR-SRV` → Services → DNS**: thêm 2 bản ghi A Record:
   - `moh.gov.vn` → `8.8.8.8`
   - `syslog.pharma.vn` → `10.10.20.11`
2. Trên **`HQ-SRV2` → Services → AAA** (Client Type = `TACACS`, Key = `Tacacs@2026`): thêm 4 Client:
   - `BR1-R1-MGT` (`10.100.3.2`)
   - `BR1-R2-MGT` (`10.100.3.3`)
   - `BR2-R1-MGT` (`10.100.7.2`)
   - `BR2-R2-MGT` (`10.100.7.3`)

#### Bước 2.6. Hội tụ & Cấp lại IP DHCP chuẩn từ `HQ-SRV1`
1. Nhấn **Fast Forward Time (`Alt+D`)** **2–3 lần** để STP/OSPF hội tụ (đèn chuyển xanh).
2. Cấp lại IP (`Desktop → Command Prompt → ipconfig /renew` hoặc chuyển `Static → DHCP`) trên:
   - **Cụm HQ:** `HQ-OFF-PC1`, `HQ-IOT-GW`, `HQ-CAM1`, `HQ-GUEST-TAB`.
   - **Cụm BR1 & BR2 (đổi từ lease dự phòng của `DR-SRV` sang `HQ-SRV1`):** `BR1-POS1`, `BR1-COLD1`, `BR1-OFF1`, `BR1-GUEST-TAB`, `BR2-POS1`, `BR2-OFF1`, `BR2-GUEST-TAB`.
   - **Cụm BR4:** `BR4-OFF1`, `BR4-GUEST-TAB`.
   - **2 IP Phone `7960` (`HQ-PHONE1`, `BR1-PHONE1`):** Vào tab **Physical** rút/cắm lại adapter nguồn (hoặc `shutdown` / `no shutdown` trên `ACC-SW1 Fa0/11` & `BR1-SW1 Fa0/11`).
3. Nhấn **Alt+D** thêm **2 lần** và bấm **Ctrl+S** lưu file `.pkt`.

---

## Phần 2. Tiền kiểm hệ thống (Pre-flight Check trước khi chạy `T1..T12`)

Trước khi thực hiện kiểm thử `T1..T12`, kiểm tra nhanh các mục sau để bảo đảm nền mạng sạch 100%:

| Hạng mục kiểm tra | Thiết bị & Lệnh / Tab kiểm tra | Kết quả đạt chuẩn |
| :--- | :--- | :--- |
| **DHCP Central & Backup** | `HQ-SRV1 → Services → DHCP` & `DR-SRV → Services → DHCP` | `Service = On`; `serverPool` có `Max Users = 0`; `HQ-SRV1` đủ **21 pool**, `DR-SRV` đủ **16 pool** dải `.40+`. |
| **Snooping & Lease DHCP** | `SRV-SW`, `ACC-SW1/2`, `BR1-SW1/2`, `BR2-SW`, `BR4-SW`: `show ip dhcp snooping binding` | `HQ-OFF-PC1` (`10.10.40.20+`), `HQ-IOT-GW` (`10.10.30.20+`), `HQ-CAM1` (`10.10.70.20+`), `BR1/2` mang dải đầu `.11+/.75+/.139+` từ `HQ-SRV1` (DNS `10.10.20.10`, Guest `8.8.8.8`). `BR4-OFF1` nhận `10.100.13.11+` (`VLAN 40`), `BR4-GUEST-TAB` nhận `10.100.13.139+` (`VLAN 60`). |
| **IP Phone `7960` (VoIP)** | Đưa chuột vào `HQ-PHONE1` & `BR1-PHONE1` (hoặc tab Config/GUI) | Nhận đúng IP `VLAN 50` (`10.10.50.20+`, `10.100.1.75+`) và **`TFTP Server = 10.10.20.10`** (Option 150). *Lưu ý: chỉ kiểm chứng DHCP/VLAN 50, chưa cấu hình CallManager nên không gọi thoại.* |
| **Wi-Fi Guest (5 site)** | Quan sát đường sóng đứt nét AP ↔ Tablet | Cả 5 cặp `HQ`, `BR1`, `BR2`, `BR3`, `BR4` đều nối sóng (`SSID: Pharma-Guest-<SITE>`) và có IP `VLAN 60`. |
| **eBGP, OSPF, IPsec** | `EDGE1`: `show ip bgp summary`; `CORE1`: `show ip ospf neighbor` & `show ip route ospf` | eBGP `192.0.2.x` & `203.0.113.1` trạng thái `Established` (`45.120.88.0/28`); `CORE1` thấy đủ 4 `/22` (`BR1..BR4`), `10.11.20.0/24` (DR), `192.168.40.0/24`, `192.168.41.0/24`, `192.168.49.0/30`. |
| **AAA, NTP, Syslog** | `HQ-SRV2 → Services → AAA / NTP / SYSLOG` | Đều `On`; AAA đủ **49 Client** (`TACACS`), user `netadmin` & `admin`. |

> **Quy tắc thao tác Packet Tracer 9.0.0 khi chạy `T1..T12`:**
> 1. **1–2 gói `ping` đầu tiên có thể `Request timed out`:** Do IKEv1/IPsec SA (`crypto map`) chỉ dựng khi có *interesting traffic* qua GRE Tunnel, kết hợp học ARP/DAI. Luôn chạy `ping -n 4 ...` hoặc ping lần 2 trước khi kết luận.
> 2. **Chờ hội tụ OSPF trên Tunnel (`Alt+D` x2–4 lần):** Vì PT 9.0.0 Tunnel Interface Mode không hỗ trợ chỉnh `hello-interval 3 / dead-interval 9`, các GRE Tunnel dùng bộ đếm OSPF mặc định (`hello 10s / dead 40s`). Sau mỗi lần tắt nguồn hoặc `shutdown` cổng, hãy nhấn **Alt+D (Fast Forward Time)** **2–4 lần** để vượt qua 40s hội tụ OSPF trước khi kiểm tra `show ip route` / `tracert`. *(Tham số định thời nhanh 3s/9s và `MTU 1400 / MSS 1360` của thiết kế production được kiểm chứng định lượng ở `ns-3`.)*
> 3. **Khôi phục sạch sau từng kịch bản:** Luôn `no shutdown` hoặc bật nguồn (`Power On`) lại thiết bị đã tắt, bấm **Alt+D** x3–4 cho OSPF/HSRP (`preempt`) ổn định về trạng thái ban đầu trước khi chuyển sang test kế tiếp.

---

## Phần 3. Chi tiết 12 Kịch bản Kiểm thử (`T1..T12`)

### `T1` — Đứt WAN chính chi nhánh nhỏ S (`BR3-R`)
- **Mục tiêu (`R-REAL-03`, `R-HA-01`, `R-HA-02`, `R-PERF-01`):** Kiểm chứng chuyển hướng định tuyến tức thì sang **Hub 2 `EDGE2`** tại HQ (không đi vòng qua DR).
- **Thao tác giả lập:** Trên CLI **`BR3-R`**:
  ```ios
  configure terminal
  interface GigabitEthernet0/0
   shutdown
  end
  ```
  *(Nhấn **Alt+D** **3–4 lần** để `Tunnel1` hết `dead-interval 40s` mặc định của PT 9.0.0)*
- **Lệnh kiểm tra:**
  1. Trên **`BR3-R`**: `show ip ospf neighbor` và `show ip route 0.0.0.0`
  2. Trên **`BR3-OFF1`** (`Command Prompt`):
     - `tracert 10.10.20.10`
     - `ping -n 4 10.10.20.10`
- **Kết quả kỳ vọng:**
  - `Tunnel1` (`172.16.1.9`) biến mất khỏi bảng neighbor; `Tunnel2` (`172.16.2.9`, `EDGE2`) và `Tunnel3` (`172.16.3.9`, `DR-R`) vẫn `FULL`.
  - `show ip route 0.0.0.0` chuyển từ static sang `O*E2 0.0.0.0/0 [110/...] via 172.16.2.9, Tunnel2` (ưu tiên `EDGE2` nhờ `ip ospf cost 50` trên `Gi0/1-2` của `EDGE2` và `Gi1/0/2` của `CORE1/2`).
  - `tracert 10.10.20.10` và `ping 10.10.20.10` đi thẳng `10.100.9.1 -> 172.16.2.9 (EDGE2) -> 10.254.0.10/14 (CORE1/2) -> 10.10.20.10` (**không** qua `172.16.3.9` của `DR-R`).
  - *(Lưu ý giới hạn PT 9.0.0: (1) Do PT 9.0.0 không hỗ trợ GRE `keepalive` trên `Tunnel`, nếu sau `Alt+D` x4 mà `CORE1` vẫn giữ tuyến cũ `10.100.8.0/22 -> 10.254.0.1 (EDGE1)` do LSA Type-3 treo trên `EDGE1`, hãy gõ nhanh `conf t` → `int Tunnel103` → `shutdown` → `no shutdown` → `end` trên `EDGE1` để xả tức thì. (2) Do Tunnel Mode trên PT 9.0.0 không hỗ trợ `ip nat inside` trên `EDGE2 Tunnel203`, luồng `BR3-OFF1 -> 8.8.8.8` khi `BR3-R Gi0/0` tắt chỉ đi Central NAT trên IOS thật; trong PT vẫn kiểm chứng được NAT `8.8.8.8` đầy đủ ở `T2` (`HQ`), `T4` (`BR1-OFF1`), `T8` (`BR4-LEG`) và `T10` (`BR4-OFF1`, `Guest`).)*
- **Khôi phục:** `BR3-R` → `conf t` → `int Gi0/0` → `no shutdown` → `end` → **Alt+D** x3.

---

### `T2` — Hỏng Hub 1 tại HQ (`EDGE1` sập)
- **Mục tiêu (`R-REAL-02`, `R-HA-02`, `R-SEC-02`):** Kiểm chứng kiến trúc **Dual-Hub HQ thực thụ** (`EDGE2` tiếp quản toàn bộ chi nhánh & eBGP Public DMZ `45.120.88.10` qua `ISP-B`).
- **Thao tác giả lập:** Mở tab **Physical** của **`EDGE1`**, gạt công tắc nguồn sang **OFF** (tắt nguồn `EDGE1`). Nhấn **Alt+D** x1.
- **Lệnh kiểm tra:**
  1. Trên **`BR1-R1` / `BR1-R2`**, **`BR3-R`**, **`BR4-GW`**: `show ip route ospf`
  2. Trên **`HQ-OFF-PC1`** và **`BR1-OFF1`**: `ping -n 4 10.10.20.10` và `ping -n 4 8.8.8.8`
  3. Trên **`INET-SRV` → Desktop → Web Browser**: mở `http://45.120.88.10` và `http://shop.pharma.vn`
- **Kết quả kỳ vọng:**
  - Các chi nhánh chuyển `10.10.0.0/16` & `0.0.0.0/0` sang `Tunnel2 -> EDGE2` (`172.16.2.x`); `BR1-OFF1` đi qua `BR1-R2` sang `EDGE2` về `HQ-SRV1` (`10.10.20.10`).
  - `HQ-OFF-PC1` (sau Patch 1 đã có IP `10.10.40.20+` từ `HQ-SRV1`) ping `10.10.20.10` & `8.8.8.8` thành công qua `EDGE2`.
  - `INET-SRV` mở `http://45.120.88.10` và `http://shop.pharma.vn` hiển thị trang **`Pharma Online Portal - shop.pharma.vn`** qua `ISP-A -> ISP-B -> EDGE2` (`show ip nat translations` trên `EDGE2` ghi nhận `45.120.88.10 <-> 10.10.15.10`).
- **Khôi phục:** Bật nguồn **ON** lại cho **`EDGE1`** → **Alt+D** x2.

---

### `T3` — Hỏng Switch lõi HQ (`CORE1` sập)
- **Mục tiêu (`R-HA-03`, `R-HA-05`, `R-SCAL-03`):** Kiểm chứng **HSRP Active/Standby** và dự phòng L2/L3 tại lõi HQ.
- **Thao tác giả lập:** Mở tab **Physical** của **`CORE1`**, gạt công tắc nguồn sang **OFF**. Nhấn **Alt+D** x1.
- **Lệnh kiểm tra:**
  1. Trên **`CORE2`**: `show standby brief` và `show ip ospf neighbor`
  2. Trên **`HQ-OFF-PC1`** (`VLAN 40`) và **`HQ-IOT-GW`** (`VLAN 30`): `ping -n 4 10.10.20.10` và `ping -n 4 8.8.8.8`
- **Kết quả kỳ vọng:**
  - Trên `CORE2`, **toàn bộ 8 nhóm HSRP (`Vlan 15, 20, 30, 40, 50, 60, 70, 99`)** đều chuyển sang trạng thái **`Active`** (VIP `.1`).
  - `HQ-OFF-PC1` và `HQ-IOT-GW` (đã có IP DHCP từ `HQ-SRV1` nhờ Patch 1) giao tiếp bình thường với `10.10.20.10` và `8.8.8.8` qua uplink `Gi0/2` của `ACC-SW1/2` & `SRV-SW` lên `CORE2`.
  - *(Lưu ý ghi nhận: kết nối IPv6 giữa `HQ-ADMIN-PC` và `HQ-SRV1` tạm gián đoạn trong `T3` vì `v6gw` trỏ tĩnh `2001:DB8:10::2` trên `CORE1`).*
- **Khôi phục:** Bật nguồn **ON** lại cho **`CORE1`** → **Alt+D** x2 (chờ HSRP `preempt` trả `Vlan 15,20,40,99` về `CORE1`).

---

### `T4` — Đứt WAN trên Router Active Flagship (`BR1-R1`, HSRP Interface Tracking)
- **Mục tiêu (`R-HA-01`, `R-HA-03`):** Kiểm chứng giảm priority tự động (`105 -> 95`) và chuyển quyền Active đồng thời cho cả **9 VLAN** trên `BR1`.
- **Thao tác giả lập:** Trên CLI **`BR1-R1`**:
  ```ios
  configure terminal
  interface GigabitEthernet0/0
   shutdown
  end
  ```
  *(Nhấn **Alt+D** x1)*
- **Lệnh kiểm tra:**
  1. Trên **`BR1-R1`** & **`BR1-R2`**: `show standby brief`
  2. Trên **`BR1-POS1`** (`10.100.0.11+`) & **`BR1-OFF1`** (`10.100.1.11+`): `tracert 10.10.20.10`, `ping -n 4 8.8.8.8` (từ `BR1-OFF1`)
- **Kết quả kỳ vọng:**
  - `BR1-R1`: Priority giảm từ **`105` xuống `95`** (`< 100`), toàn bộ 9 VLAN (`10, 30, 31, 40, 50, 60, 70, 80, 99`) về `Standby`.
  - `BR1-R2` (Priority `100`): Chiếm quyền **`Active`** cả 9 VLAN ngay lập tức.
  - `BR1-POS1` `tracert 10.10.20.10` đi qua `10.100.0.3` (`BR1-R2`) → `172.16.2.1` (`EDGE2`) → `10.10.20.10`.
  - `BR1-OFF1` vẫn ra Internet `8.8.8.8` thông suốt qua Local DIA trên `BR1-R2 Gi0/0`.
- **Khôi phục:** `BR1-R1` → `conf t` → `int Gi0/0` → `no shutdown` → `end` → **Alt+D** x2.

---

### `T5` — Hỏng 1 Switch Access tại Flagship (`BR1-SW1`)
- **Mục tiêu (`R-HA-03`, `R-HA-05`, `R-SCAL-03`):** Kiểm chứng dự phòng phần cứng lớp Access & LACP `Port-channel1` tại chi nhánh Lớn (`BR1`).
- **Thao tác giả lập (CHÚ Ý QUAN TRỌNG):**
  - **Kịch bản chính (Sập Switch `BR1-SW1`):** Vào tab **Physical** của **`BR1-SW1`** và tắt nguồn **OFF** (hoặc dùng nút nguồn; vì là Switch `2960-24TT` có thể tắt bằng thanh công cụ Physical/xóa tạm nguồn, hoặc rút/shutdown cổng `Gi0/1` trên `BR1-R1`).
  - **Kịch bản dự phòng dây LACP:** Nếu muốn test đứt 1 cáp trong bó LACP `Po1`, chạy `shutdown` chỉ trên **`BR1-SW1 FastEthernet0/23`**.
  - > [!CAUTION]
    > **TUYỆT ĐỐI KHÔNG** dùng `shutdown Po1` (`interface Port-channel1`) toàn phần trong khi `BR1-SW1` và `BR1-R1` vẫn đang bật! Làm vậy sẽ cắt đôi L2 giữa `BR1-SW1` và `BR1-SW2`: `BR1-R1 Gi0/1` vẫn UP và quảng bá `10.100.0.0/22` về `EDGE1`, đồng thời 2 router đều lên HSRP Active (Split-Brain) khiến gói hồi đáp đi `EDGE1 -> BR1-R1 -> BR1-SW1` bị rơi.
- **Lệnh kiểm tra:**
  1. Trên **`BR1-SW2`**: `show etherchannel summary` (nếu test tắt `Fa0/23`, `Po1` vẫn `SU` với `Fa0/24(P)`).
  2. Trên **`BR1-OFF1`** (nối `BR1-SW2 Fa0/5`): `ping -n 4 10.10.20.10` và `ping -n 4 8.8.8.8`.
- **Kết quả kỳ vọng:** Cụm máy gắn trên `BR1-SW2` (`BR1-OFF1`, `BR1-AP-GUEST`/`BR1-GUEST-TAB`) vẫn giao dịch bình thường với ERP `10.10.20.10` qua `BR1-R2` và ra `8.8.8.8`.
- **Khôi phục:** Bật nguồn lại **`BR1-SW1`** (hoặc `no shutdown Fa0/23` / `BR1-R1 Gi0/1`) → **Alt+D** x2.

---

### `T6` — Mất toàn bộ WAN chi nhánh S (`BR3` Offline Mode)
- **Mục tiêu (`R-HA-04`, `R-REAL-04`):** Kiểm chứng bán hàng offline khi đứt cả 2 đường ISP nhờ Local DHCP Server trên `BR3-R`.
- **Thao tác giả lập:** Trên CLI **`BR3-R`**:
  ```ios
  configure terminal
  interface range GigabitEthernet0/0 - 1
   shutdown
  end
  ```
- **Lệnh kiểm tra:**
  1. Trên **`BR3-POS1`** & **`BR3-OFF1`** (`Command Prompt`): `ipconfig /release` rồi `ipconfig /renew`, kiểm tra `ipconfig /all`.
  2. Trên **`BR3-POS1`**: `ping 10.100.8.1` (Gateway VLAN 10).
  3. Trên **`BR3-R`**: `show ip dhcp binding`.
- **Kết quả kỳ vọng:**
  - `BR3-POS1` nhận IP mới thuộc `10.100.8.11–62/26` (GW `10.100.8.1`, DNS `10.10.20.10`) và ping `10.100.8.1` thành công.
  - `BR3-OFF1` nhận IP thuộc `10.100.9.11–62/26`; `BR3-R` ghi nhận đầy đủ binding cục bộ.
- **Khôi phục:** `BR3-R` → `conf t` → `int range Gi0/0 - 1` → `no shutdown` → `end` → **Alt+D** x2.

---

### `T7` — Thảm họa sập toàn bộ Site HQ (`DC Disaster` → `DR-R` & `DR-SRV`)
- **Mục tiêu (`R-HA-02`, `R-HA-04`, `R-HA-05`):** Kiểm chứng chuyển mạch toàn mạng sang **Hub 3 `DR-R`** (`cost 200`) và vận hành máy chủ dự phòng **`DR-SRV`** (`10.11.20.10`).
- **Thao tác giả lập:** Tắt nguồn (**Power OFF**) cả 4 thiết bị lõi/biên HQ: **`EDGE1`, `EDGE2`, `CORE1`, `CORE2`**. Nhấn **Alt+D** x2.
- **Lệnh kiểm tra:**
  1. Trên **`BR1-R2`**, **`BR2-R2`**, **`BR3-R`**, **`BR4-GW`**: `show ip route 10.11.20.0`
  2. Trên **`BR1-POS1`**, **`BR2-POS1`**, **`BR3-POS1`**, **`BR4-POS1`**:
     - `ping -n 4 10.11.20.10`
     - Mở **Web Browser**, nhập trực tiếp bằng IP: **`http://10.11.20.10`** *(do trước khi HQ sập, các máy đang trỏ DNS `10.10.20.10`)*
  3. *(Kiểm chứng Backup DHCP & DNS trên `DR-SRV`)*: Trên **`BR2-POS1`**, chạy `ipconfig /release` rồi `ipconfig /renew`, kiểm tra `ipconfig /all`, sau đó mở **`http://dr-erp.pharma.vn`** và `nslookup moh.gov.vn` / `nslookup syslog.pharma.vn`.
- **Kết quả kỳ vọng:**
  - Tuyến `10.11.20.0/24` trên các chi nhánh đi qua `Tunnel3` (`172.16.3.1/5/9/13`, `DR-R`).
  - Cả 4 chi nhánh ping `10.11.20.10` & mở `http://10.11.20.10` hiển thị **`Pharma ERP DR Replica (10.11.20.10)`**.
  - `BR2-POS1` khi `renew` nhận IP nửa sau dải **`10.100.4.40–59/26`** (không trùng `HQ-SRV1`) và DNS **`10.11.20.10`**, phân giải được `dr-erp.pharma.vn`, `moh.gov.vn` (`8.8.8.8`), `syslog.pharma.vn` (`10.10.20.11`) nhờ Patch 5.
- **Khôi phục:** Bật nguồn **ON** lại `EDGE1`, `EDGE2`, `CORE1`, `CORE2` → **Alt+D** x3 → chạy `ipconfig /renew` lại trên `BR2-POS1` để về `HQ-SRV1`.

---

### `T8` — Kiểm chứng Tính Kế thừa (`RIPv2 <-> OSPF` tại `BR4`)
- **Mục tiêu (`R-INH-01`, `R-INH-02`):** Kiểm chứng tích hợp 2 chiều không gián đoạn giữa hạ tầng kho dược cũ (`BR4-LEG-R 1941`, `BR4-LEG-SW 2950-24 PVST`, `RIPv2`) và mạng mới `OSPF Area 14`, cùng tuyến hồi đáp `192.168.49.0/30` (Patch 3).
- **Thao tác giả lập:** Kiểm tra ở trạng thái mạng bình thường (sau khi đã vá Patch 3).
- **Lệnh kiểm tra:**
  1. Trên **`BR4-GW`**: `show ip route rip` và `show ip ospf neighbor`
  2. Trên **`CORE1`** và **`DR-R`**: `show ip route 192.168.40.0`, `show ip route 192.168.41.0`, **`show ip route 192.168.49.0`**
  3. Trên **`BR4-LEG-R`**: `show ip route`
  4. Trên **`BR4-LEG-PC1`** (`192.168.40.50`) và **`BR4-LEG-COLD1`** (`192.168.41.50`):
     - `ping -n 4 10.10.20.10`
     - `ping -n 4 10.11.20.10`
     - `ping -n 4 8.8.8.8`
     - `nslookup erp.pharma.vn`
  5. Ngược lại từ **`HQ-ADMIN-PC`** (`10.10.40.100`): `ping -n 4 192.168.40.50` và `ping -n 4 192.168.41.50`
- **Kết quả kỳ vọng:**
  - `BR4-GW` học đúng 2 mạng RIP `192.168.40.0/24` & `192.168.41.0/24` qua `192.168.49.2`.
  - `CORE1` & `DR-R` thấy `O E2 192.168.40.0/24`, `O E2 192.168.41.0/24` (qua `redistribute rip metric 20 subnets` chuẩn PT 9.0.0) và **`O IA 192.168.49.0/30`** (nhờ Patch 3, bảo đảm return route về `BR4-LEG-R` cho TACACS+/NTP/Syslog).
  - `BR4-LEG-R` học `R* 0.0.0.0/0` qua `192.168.49.1` (`BR4-GW` KHÔNG tạo neighbor OSPF qua `Gi0/2.49`).
  - `BR4-LEG-PC1` & `BR4-LEG-COLD1` ping thông suốt 2 chiều với HQ (`10.10.20.10`), DR (`10.11.20.10`), Internet (`8.8.8.8`) và phân giải DNS thành công.

---

### `T9` — Kiểm chứng Không Blackhole & Không Spoke-Transit (`BR1` cô lập)
- **Mục tiêu (`R-SCAL-01`, `R-SCAL-02`):** Chứng minh mỗi chi nhánh một OSPF Area riêng (`Area 11..14`) + tóm tắt `/22` tại ABR rút tuyến sạch khi nhánh mất toàn bộ kết nối WAN, không bẻ gói tin vòng qua nhánh khác (`BR3-R`).
- **Thao tác giả lập:** Cô lập hoàn toàn `BR1` bằng cách `shutdown GigabitEthernet0/0` trên **CẢ HAI** router **`BR1-R1`** và **`BR1-R2`**. Nhấn **Alt+D** x1 (chờ >9s).
- **Lệnh kiểm tra:**
  1. Trên **`CORE1`**, **`EDGE1`**, **`EDGE2`**: `show ip route 10.100.0.0` và `show ip route ospf`
  2. Trên **`HQ-ADMIN-PC`**: `tracert 10.100.0.10`
- **Kết quả kỳ vọng:**
  - `show ip route 10.100.0.0` trả về **`% Network not in table`** trên `CORE1`, `EDGE1`, `EDGE2` (`area 11 range 10.100.0.0/22` tự rút khi cả 2 tunnel Area 11 rớt), trong khi tuyến của `BR2` (`10.100.4.0/22`), `BR3` (`10.100.8.0/22`), `BR4` (`10.100.12.0/22`) vẫn hoạt động bình thường.
  - `tracert 10.100.0.10` dừng tại `10.10.40.2` (`CORE1`) với `Destination host unreachable` — **tuyệt đối không** chuyển tiếp qua `BR3-R` hay bất kỳ chi nhánh nào khác.
- **Khôi phục:** `no shutdown Gi0/0` trên cả `BR1-R1` & `BR1-R2` → **Alt+D** x2.

---

### `T10` — Kiểm chứng Bảo mật Phân vùng, Split-Horizon DNS, Guest Wi-Fi & DMZ Public
- **Mục tiêu (`R-REAL-01..04`, `R-SEC-01`):** Kiểm chứng cô lập 100% Guest (`VLAN 60`), POS (`VLAN 10`), COLD (`VLAN 31`), DMZ (`VLAN 15`), hoạt động của **BR4 sau sửa dây** (`Fa0/11`, `Fa0/15`), Public DMZ & Split-Horizon DNS.
- **Thao tác & Lệnh kiểm tra:**
  1. **Guest Wi-Fi (`HQ-GUEST-TAB`, `BR1..4-GUEST-TAB`):**
     - Kiểm tra `ipconfig /all`: Cả 5 Tablet đều nhận IP `VLAN 60` (`10.10.60.20+` ở HQ; `10.100.1/5/9/13.139+` ở BR1..4) và DNS `8.8.8.8` (**đặc biệt `BR4-GUEST-TAB` phải nhận `10.100.13.139+`**, KHÔNG phải `.11+` của VLAN 40).
     - Trên `HQ-GUEST-TAB` & `BR4-GUEST-TAB`:
       - `ping 10.10.20.10` → **Request timed out / Destination unreachable (BỊ CHẶN)**
       - `ping 10.10.60.1` / `ping 10.100.13.129` → **BỊ CHẶN** (do `ACL-GUEST-ISOLATE` có `deny ip any 10.0.0.0 0.255.255.255`)
       - `ping -n 4 8.8.8.8` → **THÀNH CÔNG**
  2. **BR4 Office sau sửa cổng (`BR4-OFF1` tại `Fa0/11`):**
     - Kiểm tra `ipconfig /all`: nhận `10.100.13.11+` (`VLAN 40`, DNS `10.10.20.10`).
     - `ping -n 4 10.10.20.10` và `ping -n 4 8.8.8.8` → **THÀNH CÔNG**.
  3. **Public DMZ & Split-Horizon DNS:**
     - Trên **`INET-SRV`** & **`BR1..4-GUEST-TAB`** (Web Browser): mở `http://45.120.88.10` và `http://shop.pharma.vn` → hiển thị **`Pharma Online Portal - shop.pharma.vn`**.
     - Trên **`HQ-GUEST-TAB`** (Web Browser): mở **`http://10.10.15.10`** → **THÀNH CÔNG** *(do `HQ-GUEST-TAB` dùng DNS `8.8.8.8` giải ra `45.120.88.10`, còn `EDGE1/2` không bật NAT Hairpinning từ vùng `inside` nên `HQ-GUEST-TAB` mở qua IP DMZ `10.10.15.10` được `ACL-GUEST-ISOLATE` cho phép cổng 80/443)*.
     - Trên **`HQ-OFF-PC1`** / **`BR4-OFF1`**: `nslookup shop.pharma.vn` → trả về IP nội bộ **`10.10.15.10`** và mở `http://shop.pharma.vn` **THÀNH CÔNG**; trên **`INET-SRV`**, `nslookup shop.pharma.vn` → trả về Public IP **`45.120.88.10`**.
  4. **POS & Kho lạnh GSP (`BR1-POS1`, `BR4-POS1`, `BR1-COLD1`, `BR3-COLD1`):**
     - `POS1`: `ping 10.10.20.10` (**OK**), `ping 10.11.20.10` (**OK**), `ping 10.100.0.1` (**OK**), `ping 8.8.8.8` (**BỊ CHẶN**).
     - `COLD1`: `ping 10.10.20.11` (**OK**), `ping 10.11.20.10` (**OK**), `ping 8.8.8.8` (**BỊ CHẶN**).
  5. **Cô lập ngược từ `DMZ-WEB` (`10.10.15.10`):**
     - Từ `DMZ-WEB`: `ping 10.10.20.10` và `ping 10.10.40.100` → **BỊ CHẶN** bởi `ACL-DMZ-ISOLATE` trên `CORE1/2`.

---

### `T11` — Kiểm chứng Dual-Stack IPv6 & `OSPFv3` tại lõi HQ
- **Mục tiêu (`R-INH-02`, `R-INH-03`):** Kiểm chứng trục lõi HQ vận hành song song **IPv4 + IPv6 (`2001:DB8:10::/48`)** với giao thức định tuyến `OSPFv3` trên `Cisco 3650-24PS`.
- **Điều kiện đầu:** Đảm bảo `CORE1` và `CORE2` đều đang bật nguồn (`v6gw` trên `HQ-ADMIN-PC` và `HQ-SRV1` trỏ `::2` trên `CORE1`).
- **Lệnh kiểm tra:**
  1. Trên **`CORE1`** và **`CORE2`**:
     - `show ipv6 interface brief`
     - `show ipv6 ospf neighbor`
     - `show ipv6 route ospf`
  2. Trên **`HQ-ADMIN-PC`** (`2001:DB8:10:40::100/64`):
     - `ping 2001:DB8:10:20::10` (`HQ-SRV1`)
     - `ping 2001:DB8:10:255::12` (`CORE2 Loopback0`)
     - Mở **Web Browser** nhập `http://[2001:DB8:10:20::10]` (nếu PT bản đó hỗ trợ HTTP IPv6) và chạy `ping 10.10.20.10` xác nhận Dual-Stack song song.
- **Kết quả kỳ vọng:**
  - `CORE1` & `CORE2` thiết lập hàng xóm `OSPFv3` trạng thái **`FULL`** qua `Vlan99` và học tuyến Loopback `2001:DB8:10:255::11/128`, `::12/128`.
  - `HQ-ADMIN-PC` ping thành công `2001:DB8:10:20::10` và `2001:DB8:10:255::12` song song với IPv4.

---

### `T12` — Kiểm chứng Quản trị Tập trung (`AAA/SSHv2/NTP/Syslog`), Bảo mật L2, VoIP `7960` & QoS
- **Mục tiêu (`R-SEC-03`, `R-SEC-04`, `R-MGMT-01`, `R-MGMT-02`, `R-PERF-01..02`):** Kiểm chứng toàn diện lớp FCAPS (bao gồm `BR4-LEG-R` qua Patch 3 và 4 IP MGMT `BR1/2` qua Patch 5), bảo mật Access L2, cấp DHCP Voice VLAN 50 + Option 150, và cấu hình `ACL-QOS-POS-COLD` đã vá ở Patch 4.
- **Lệnh & Thao tác kiểm tra:**
  1. **SSHv2 & AAA TACACS+ (và Fallback Local):**
     - Từ **`HQ-ADMIN-PC`** (`10.10.40.100`), **`BR4-OFF1`** (`10.100.13.11+`), **`BR4-LEG-PC1`** (`192.168.40.50`):
       - `ssh -l netadmin 10.255.0.1` (`EDGE1`) với mật khẩu **`PharmaNet@2026`** → **ĐĂNG NHẬP THÀNH CÔNG** qua TACACS+ (`HQ-SRV2`).
       - `ssh -l netadmin 10.255.4.2` (`BR4-LEG-R`) với mật khẩu **`PharmaNet@2026`** → **ĐĂNG NHẬP THÀNH CÔNG** nhờ tuyến hồi đáp `192.168.49.0/30` (Patch 3).
       - Kiểm thử `telnet 10.255.0.1` → **BỊ TỪ CHỐI** (`transport input ssh`).
       - Từ **`BR1-GUEST-TAB`** hoặc **`BR1-POS1`**: thử `ssh -l netadmin 10.255.0.1` → **BỊ CHẶN** bởi `ACL-GUEST-ISOLATE` / `ACL-POS-ISOLATE` / `ACL-MGMT-VTY`.
       - *(Test Fallback Local)*: Tạm rút dây `HQ-SRV2` (hoặc tắt dịch vụ AAA trên `HQ-SRV2`), SSH `ssh -l admin 10.255.0.1` với **`Admin@2026`** → vẫn **ĐĂNG NHẬP THÀNH CÔNG** qua tài khoản `local`; xong nhớ bật lại `HQ-SRV2`/AAA.
  2. **NTP & Syslog tập trung:**
     - Trên `EDGE1` / `BR4-GW`: chạy `show clock` / `show ntp status`.
     - Mở **`HQ-SRV2 → Services → SYSLOG`**: quan sát nhật ký từ các thiết bị mạng (như log chuyển link khi test `T1..T9`).
  3. **Bảo mật L2 & IP Phone `7960` (`VLAN 50 + Option 150`):**
     - Trên **`SRV-SW`**, **`ACC-SW1`**, **`BR1-SW1`**, **`BR4-SW`**: chạy `show ip dhcp snooping binding`, `show ip arp inspection`, `show port-security`.
     - Kiểm tra **`HQ-PHONE1`** (`ACC-SW1 Fa0/11`) và **`BR1-PHONE1`** (`BR1-SW1 Fa0/11`): cả 2 hiển thị IP `VLAN 50` (`10.10.50.20+` và `10.100.1.75+`) cùng **`TFTP Server = 10.10.20.10`** *(lưu ý: trên PT 9.0.0, `7960` kết hợp `ip dhcp snooping` đôi khi vẫn hiển thị `0.0.0.0` dù đã cắm nguồn xanh đèn; nên PT kiểm chứng Control Plane `ACC-SW1`/`BR1-SW1` `show vlan brief` + `CORE1` `show ip interface Vlan50`, còn hiệu năng VoIP Data Plane `Sojourn p99 < 150 ms` được kiểm chứng chính thức trên `ns-3`)*.
  4. **Kiểm chứng `ACL-QOS-POS-COLD` đã vá (Patch 4):**
     - Trên **`EDGE1`**, **`BR1-R1`**, **`BR4-GW`**: chạy `show access-lists ACL-QOS-POS-COLD` và `show policy-map interface GigabitEthernet0/0` (hoặc `show policy-map PM-WAN-QOS`).
     - **Kết quả kỳ vọng:** `ACL-QOS-POS-COLD` chỉ còn **6 dòng** khớp đúng 2 chiều tới 3 máy chủ nghiệp vụ (`10.10.20.10`, `10.10.20.11`, `10.11.20.10`), **không còn** dòng `permit ip 10.100.0.0 0.0.255.255 any`, bảo đảm lưu lượng Camera (`VLAN 70`) và Guest (`VLAN 60`) không lọt vào hàng đợi `bandwidth percent 35` của POS/COLD.

---

## Phần 4. Bảng tổng hợp kết quả nghiệm thu (Điền khi chạy thực tế trên `.pkt`)

| Mã | Kịch bản kiểm thử | Trạng thái sau vá | Kết quả (`Đạt` / `Không`) | Ghi chú / Ảnh chụp đính kèm |
| :---: | :--- | :---: | :---: | :--- |
| **`T1`** | Đứt WAN chính `BR3-R` (`Gi0/0`) | Sẵn sàng | ☐ | |
| **`T2`** | Hỏng Hub 1 `EDGE1` | Sẵn sàng | ☐ | |
| **`T3`** | Hỏng Switch lõi `CORE1` | Sẵn sàng (IPv4) | ☐ | IPv6 gián đoạn do `v6gw` trỏ `CORE1 ::2` |
| **`T4`** | Đứt WAN Router Active `BR1-R1` | Sẵn sàng | ☐ | |
| **`T5`** | Hỏng Switch `BR1-SW1` tại Flagship | Sẵn sàng | ☐ | Power off `BR1-SW1` hoặc `shut Fa0/23` |
| **`T6`** | Mất toàn bộ WAN `BR3-R` (Offline) | Sẵn sàng | ☐ | |
| **`T7`** | Sập toàn bộ HQ (`DR-R` & `DR-SRV`) | Sẵn sàng | ☐ | Mở `http://10.11.20.10` hoặc `renew` dùng `DR-SRV` |
| **`T8`** | Tính Kế thừa `BR4` (`RIPv2 <-> OSPF`) | Sẵn sàng | ☐ | Gồm `192.168.49.0/30` |
| **`T9`** | Không Blackhole & Không Spoke-Transit | Sẵn sàng | ☐ | |
| **`T10`** | Bảo mật Phân vùng, Split-DNS & DMZ | Sẵn sàng | ☐ | `HQ-GUEST-TAB` mở `http://10.10.15.10` |
| **`T11`** | Dual-Stack IPv6 & `OSPFv3` Core HQ | Sẵn sàng | ☐ | Test khi `CORE1` bật |
| **`T12`** | Quản trị FCAPS, L2, VoIP VLAN 50 & QoS | Sẵn sàng | ☐ | `7960` kiểm chứng VLAN 50 + Option 150 |
