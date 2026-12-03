# BÁO CÁO ĐỒ ÁN MÔN HỌC HOÀN CHỈNH: THIẾT KẾ VÀ MÔ PHỎNG HỆ THỐNG MẠNG DOANH NGHIỆP CHUỖI NHÀ THUỐC & DƯỢC PHẨM (PHIÊN BẢN v2)

## MỤC LỤC TỔNG HỢP

- [MỞ ĐẦU](#mở-đầu)
  - [1. Bối cảnh thực tế và Đặt vấn đề](#1-bối-cảnh-thực-tế-và-đặt-vấn-đề)
  - [2. Minh bạch Cơ sở Tham khảo Thực tế](#2-minh-bạch-cơ-sở-tham-khảo-thực-tế)
  - [3. Mục tiêu Thiết kế](#3-mục-tiêu-thiết-kế)
  - [4. Phạm vi Dự án và Ranh giới Thực hiện](#4-phạm-vi-dự-án-và-ranh-giới-thực-hiện)
  - [5. Phương pháp luận và Công cụ Sử dụng](#5-phương-pháp-luận-và-công-cụ-sử-dụng)
  - [6. Bố cục Báo cáo](#6-bố-cục-báo-cáo)
- [CHƯƠNG 1. PHÂN TÍCH YÊU CẦU HỆ THỐNG](#chương-1-phân-tích-yêu-cầu-hệ-thống)
  - [1.1. Khảo sát Tổ chức, Cơ sở Thực tiễn & Mô hình Site](#11-khảo-sát-tổ-chức-cơ-sở-thực-tiễn--mô-hình-site)
  - [1.2. Phân tích Nghiệp vụ, Ứng dụng & Cơ sở Pháp lý](#12-phân-tích-nghiệp-vụ-ứng-dụng--cơ-sở-pháp-lý)
  - [1.3. Yêu cầu Hệ thống & Định hướng Kiến trúc (4 Tính chất Trọng tâm + 3 Trụ cột Kỹ thuật)](#13-yêu-cầu-hệ-thống--định-hướng-kiến-trúc-4-tính-chất-trọng-tâm--3-trụ-cột-kỹ-thuật)
  - [1.4. Phân tích Lưu lượng & Ước tính Băng thông](#14-phân-tích-lưu-lượng--ước-tính-băng-thông)
  - [1.5. Phân tích Các Ràng buộc](#15-phân-tích-các-ràng-buộc)
  - [1.6. Bảng Tổng hợp & Mã hóa Yêu cầu Hệ thống (`R-*`)](#16-bảng-tổng-hợp--mã-hóa-yêu-cầu-hệ-thống-r-)
- [CHƯƠNG 2. THIẾT KẾ MỨC LOGIC](#chương-2-thiết-kế-mức-logic)
  - [2.1. Kiến trúc Topo Tổng thể & Kết nối Liên vùng](#21-kiến-trúc-topo-tổng-thể--kết-nối-liên-vùng)
  - [2.2. Mô hình Phân lớp Từng Site & Giải trình Lớp Core](#22-mô-hình-phân-lớp-từng-site--giải-trình-lớp-core)
  - [2.3. Quy hoạch VLAN, Địa chỉ IPv4 VLSM & Dual-Stack IPv6](#23-quy-hoạch-vlan-địa-chỉ-ipv4-vlsm--dual-stack-ipv6)
  - [2.4. Thiết kế Kết nối WAN, Overlay VPN & Internet](#24-thiết-kế-kết-nối-wan-overlay-vpn--internet)
  - [2.5. Thiết kế Định tuyến (`eBGP`, `OSPF Multi-Area`, `OSPFv3`, `RIPv2`) & Chuyển mạch](#25-thiết-kế-định-tuyến-ebgp-ospf-multi-area-ospfv3-ripv2--chuyển-mạch)
  - [2.6. Thiết kế Dự phòng & Độ sẵn sàng cao (`HA`)](#26-thiết-kế-dự-phòng--độ-sẵn-sàng-cao-ha)
  - [2.7. Thiết kế An toàn Bảo mật & Chất lượng Dịch vụ (`QoS`)](#27-thiết-kế-an-toàn-bảo-mật--chất-lượng-dịch-vụ-qos)
  - [2.8. Thiết kế Dịch vụ Hạ tầng & Quản trị Tập trung](#28-thiết-kế-dịch-vụ-hạ-tầng--quản-trị-tập-trung)
- [CHƯƠNG 3. THIẾT KẾ MỨC VẬT LÝ VÀ DỰ TOÁN](#chương-3-thiết-kế-mức-vật-lý-và-dự-toán)
  - [3.1. Tiêu chí Lựa chọn Thiết bị](#31-tiêu-chí-lựa-chọn-thiết-bị)
  - [3.2. Bảng So sánh & Lựa chọn Thiết bị Thương mại (Ánh xạ Packet Tracer 9.0.0)](#32-bảng-so-sánh--lựa-chọn-thiết-bị-thương-mại-ánh-xạ-packet-tracer-900)
  - [3.3. Sơ đồ Đi dây, Đấu nối Cổng & Bố trí Tủ Rack](#33-sơ-đồ-đi-dây-đấu-nối-cổng--bố-trí-tủ-rack)
  - [3.4. Dự toán Chi phí Đầu tư (`CAPEX`) & Vận hành (`OPEX`)](#34-dự-toán-chi-phí-đầu-tư-capex--vận-hành-opex)
- [CHƯƠNG 4. MÔ PHỎNG, KIỂM CHỨNG VÀ QUẢN TRỊ](#chương-4-mô-phỏng-kiểm-chứng-và-quản-trị)
  - [4.1. Môi trường Mô phỏng & Cấu trúc Mô hình Thực nghiệm (`Packet Tracer 9.0.0`)](#41-môi-trường-mô-phỏng--cấu-trúc-mô-hình-thực-nghiệm-packet-tracer-900)
  - [4.2. Triển khai Cấu hình Trọng tâm (Sau 5 Bản vá Kỹ thuật)](#42-triển-khai-cấu-hình-trọng-tâm-sau-5-bản-vá-kỹ-thuật)
  - [4.3. Kịch bản Kiểm thử & Mô phỏng Kiểm chứng Hệ thống](#43-kịch-bản-kiểm-thử--mô-phỏng-kiểm-chứng-hệ-thống)
  - [4.4. Quy trình Vận hành & Quản trị Mạng (`FCAPS`) và SOP Mở rộng Chi nhánh](#44-quy-trình-vận-hành--quản-trị-mạng-fcaps-và-sop-mở-rộng-chi-nhánh)
- [KẾT LUẬN, HƯỚNG PHÁT TRIỂN, TÀI LIỆU THAM KHẢO VÀ PHỤ LỤC](#kết-luận-hướng-phát-triển-tài-liệu-tham-khảo-và-phụ-lục)
  - [1. Tổng kết Kết quả Đạt được & Đối chiếu 25 Mã Yêu cầu (`R-*`)](#1-tổng-kết-kết-quả-đạt-được--đối-chiếu-25-mã-yêu-cầu-r-)
  - [2. Đánh giá Trung thực Hạn chế Khách quan & Cơ sở Thực tế](#2-đánh-giá-trung-thực-hạn-chế-khách-quan--cơ-sở-thực-tế)
  - [3. Hướng Phát triển Thực tế](#3-hướng-phát-triển-thực-tế)
  - [4. Tài liệu Tham khảo](#4-tài-liệu-tham-khảo)
  - [5. Phụ lục Dự án (Tài liệu & Mã nguồn Đi kèm)](#5-phụ-lục-dự-án-tài-liệu--mã-nguồn-đi-kèm)

---

## ĐỀ TÀI: THIẾT KẾ VÀ MÔ PHỎNG HỆ THỐNG MẠNG DOANH NGHIỆP CHO CHUỖI NHÀ THUỐC & DƯỢC PHẨM ĐA CHI NHÁNH (PHIÊN BẢN v2)

> **Đơn vị:** Trường Công nghệ Thông tin và Truyền thông (SoICT) — Đại học Bách khoa Hà Nội (HUST)  
> **Phương pháp luận áp dụng:** Thiết kế mạng theo hướng **Top-Down** (*Cài đặt và Quản trị mạng* — TS. Bùi Trọng Tùng)  
> **Kiến trúc mục tiêu:** `HQ + DR + 4 Chi nhánh đại diện (L / M / S / Kế thừa M&A)` — Quy hoạch mở rộng tới **64 chi nhánh**  
> **Bộ công cụ kiểm chứng:** **Cisco Packet Tracer 9.0.0** (Control Plane & Security — 57 thiết bị / 64 liên kết) kết hợp **`ns-3` Digital Twin WAN** (Data Plane & Tối ưu thuật toán AQM/QoS, TCP WAN)  
> **Bộ hồ sơ kỹ thuật tham chiếu trong dự án:**  
> - Đề cương chuẩn: Chuẩn đồ án thiết kế mạng Top-Down 5 chương (đã hợp nhất đầy đủ vào tài liệu báo cáo chính)  
> - Tài liệu kiến trúc v2: [Thiet_ke_mang_doanh_nghiep_v2.md](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Package_1_Cisco_PacketTracer/Thiet_ke_mang_doanh_nghiep_v2.md)  
> - Thuyết minh kỹ thuật & tham khảo thực tế: [Thuyet_minh_chi_tiet_he_thong_va_tham_khao_thuc_te_v2.md](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Package_1_Cisco_PacketTracer/Thuyet_minh_chi_tiet_he_thong_va_tham_khao_thuc_te_v2.md)  
> - Bảng quy hoạch IP/VLAN/Tunnel/Cổng: [PT_ke_hoach_IP_va_thiet_bi_v2.xlsx](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Package_1_Cisco_PacketTracer/PT_ke_hoach_IP_va_thiet_bi_v2.xlsx)

---

## MỞ ĐẦU

### 1. Bối cảnh thực tế và Đặt vấn đề

Trong những năm gần đây, ngành bán lẻ dược phẩm tại Việt Nam và trên thế giới chứng kiến sự chuyển dịch mạnh mẽ từ mô hình nhà thuốc đơn lẻ sang mô hình **chuỗi nhà thuốc bán lẻ hiện đại kết hợp hệ thống kho bảo quản thuốc, vắc-xin và sinh phẩm y tế đa điểm**. Khác với một mạng văn phòng hành chính thuần túy, hạ tầng công nghệ thông tin và truyền thông của một chuỗi nhà thuốc phải gánh vác đồng thời nhiều luồng nghiệp vụ có tính chất khắt khe, thậm chí xung đột nhau nếu triển khai trên cùng một mặt bằng vật lý thiếu quy hoạch:

1. **Giao dịch bán lẻ và liên thông Dược Quốc gia theo thời gian thực:** Tại mỗi điểm bán, hệ thống máy tính tiền (POS — *Point of Sale*) thực hiện hàng trăm giao dịch mỗi ngày gồm quét mã vạch, tra cứu tồn kho đa chi nhánh, kê khai đơn thuốc, thanh toán điện tử và phát hành hóa đơn. Theo quy định của **Thông tư 02/2018/TT-BYT (GPP)**, mọi cơ sở bán lẻ thuốc bắt buộc có phần mềm quản lý và kết nối liên thông dữ liệu xuất – nhập – tồn cũng như đơn thuốc lên Cơ sở dữ liệu Dược Quốc gia. Đồng thời, hoạt động thanh toán thẻ tại quầy chịu sự điều chỉnh của chuẩn an toàn dữ liệu thẻ **PCI-DSS v4.0**. Mọi sự cố đứt đường truyền hoặc rò rỉ mạng ngang đều tác động trực tiếp đến doanh thu, tuân thủ pháp lý và uy tín doanh nghiệp.
2. **Giám sát chuỗi cung ứng lạnh bảo quản thuốc và vắc-xin 24/7:** Theo **Thông tư 36/2018/TT-BYT (GSP)** và hướng dẫn **WHO TRS 961 Annex 9** đối với dược phẩm nhạy cảm với thời gian và nhiệt độ (*TTSPPs*), các kho lạnh bảo quản vắc-xin, sinh phẩm trong dải $+2^\circ\text{C}$ đến $+8^\circ\text{C}$ phải trang bị cảm biến tự ghi liên tục và hệ thống cảnh báo từ xa tức thì khi vượt ngưỡng nhiệt độ (kể cả ngoài giờ làm việc), đồng thời bảo toàn tính toàn vẹn của dữ liệu nhật ký phục vụ thanh tra.
3. **Hội tụ đa dịch vụ nhạy cảm trên cùng hạ tầng cửa hàng:** Một cửa hàng dược phẩm hiện đại vừa có điện thoại IP cho dược sĩ tư vấn (nhạy cảm với độ trễ và biến thiên độ trễ *jitter*), vừa có thiết bị Kiosk tra cứu y tế sảnh công cộng, camera giám sát an ninh (tốn băng thông tải lên), vừa phải cung cấp Wi-Fi miễn phí cho khách hàng chờ mua thuốc và vận hành cổng thương mại điện tử đặt thuốc trực tuyến (`shop.pharma.vn`) công khai trên Internet.
4. **Áp lực mở rộng nhanh và bài toán sáp nhập (M&A):** Chuỗi nhà thuốc liên tục mở mới hàng loạt chi nhánh theo các quy mô khác nhau (từ cửa hàng Flagship trung tâm tới quầy thuốc khu dân cư tối ưu chi phí), đồng thời thực hiện mua bán – sáp nhập các kho dược hoặc nhà thuốc hiện hữu vốn đang vận hành thiết bị thế hệ cũ với quy hoạch địa chỉ IP và giao thức không đồng nhất.

Những thách thức trên đặt ra yêu cầu cấp thiết phải xây dựng một kiến trúc mạng doanh nghiệp toàn diện, vừa bảo đảm tính khả thi khi vận hành ngoài thực tế, vừa đủ năng lực chịu lỗi, mở rộng quy mô và kế thừa hạ tầng mà vẫn kiểm soát hợp lý chi phí đầu tư.

---

### 2. Minh bạch Cơ sở Tham khảo Thực tế

Một vấn đề thực tiễn cần được làm rõ ngay từ đầu khi thực hiện đề tài thiết kế mạng doanh nghiệp là: **trên thực tế KHÔNG có doanh nghiệp hay chuỗi nhà thuốc nào (tại Việt Nam cũng như quốc tế) công bố công khai sơ đồ topology mạng nội bộ, bảng quy hoạch địa chỉ IP chi tiết hay tệp cấu hình thiết bị định tuyến/chuyển mạch/tường lửa ra môi trường công cộng (public)**. Nguyên nhân xuất phát từ ba ràng buộc cốt lõi trong an toàn thông tin doanh nghiệp:
- **An ninh mạng và chống lộ bề mặt tấn công (*Attack Surface*):** Việc công bố sơ đồ VLAN, quy hoạch IP, cấu trúc vùng đệm DMZ, quy tắc ACL/tường lửa hay chính sách định tuyến nội bộ sẽ cung cấp trực tiếp bản đồ trinh sát cho tin tặc thực hiện các cuộc tấn công có chủ đích (*APT*, *Lateral Movement*, *BGP Hijacking*).
- **Nghĩa vụ tuân thủ pháp lý và bảo mật dữ liệu:** Dữ liệu đơn thuốc, hồ sơ bệnh án liên quan và dữ liệu thanh toán thẻ tại quầy POS chịu ràng buộc nghiêm ngặt của quy định bảo vệ dữ liệu cá nhân, dữ liệu y tế và chuẩn **PCI-DSS v4.0** (nghiêm cấm tiết lộ kiến trúc chi tiết vùng môi trường dữ liệu thẻ — CDE).
- **Bí mật hạ tầng kinh doanh:** Cấu trúc kết nối trung tâm dữ liệu, năng lực đường truyền và mô hình dự phòng là tài sản kỹ thuật nội bộ của doanh nghiệp.

Do đó, thay vì sao chép một mô hình giả định thiếu căn cứ, toàn bộ hệ thống mạng trong báo cáo phiên bản `v2` được **tổng hợp có cơ sở khoa học và kiểm chứng chéo từ 4 nguồn thực tế công khai chính thống**:

1. **Thực tiễn nghiệp vụ công khai của các chuỗi bán lẻ dược phẩm lớn** (như **FPT Long Châu**, **Pharmacity**, **CVS Health**): tham chiếu qua mô hình phân tầng cửa hàng đa quy mô (*Flagship*, cửa hàng tiêu chuẩn, điểm bán tối ưu), quy trình đồng bộ đơn thuốc/tồn kho ERP theo thời gian thực, yêu cầu vận hành kho lạnh GSP $+2^\circ\text{C}$–$+8^\circ\text{C}$ tự ghi và cảnh báo từ xa 24/7, cũng như thực tế tích hợp các điểm bán/kho dược sau sáp nhập (M&A).
2. **Bộ tài liệu thiết kế chuẩn công nghiệp của hãng Cisco — Cisco Validated Designs (CVD):** bao gồm *Enterprise Campus 3.0 / Enterprise Composite Network Model (ECNM)*, *Campus LAN and Wireless LAN Solution Design Guide (Collapsed Core)*, *Cisco SAFE (Secure Campus & Secure Edge)*, *Cisco Unified Branch Design Guides (Small / Medium / Large)*, *Validated Profile: Retail & Cisco PCI Solution for Retail Design Guide*, cùng *Cisco VPN WAN Technology Design Guide* và *OSPF Design Guide*.
3. **Hành lang pháp lý ngành Dược và chuẩn an ninh thông tin bắt buộc:** gồm **Thông tư 36/2018/TT-BYT (GSP)**, **Thông tư 02/2018/TT-BYT (GPP)** của Bộ Y tế, **WHO TRS 961 Annex 9 (*TTSPPs*)**, **PCI-DSS v4.0**, **NIST SP 800-41 Rev. 1** (kiến trúc tường lửa & vùng đệm DMZ) và **NIST SP 800-82 Rev. 3** (cô lập hệ thống OT/cảm biến/giám sát vật lý).
4. **Hệ thống chuẩn giao thức mở quốc tế IETF RFC / IEEE** (`RFC 4271` BGP-4, `RFC 2328` OSPFv2, `RFC 5340` OSPFv3, `RFC 2453` RIPv2, `RFC 2784` GRE, `RFC 4301` IPsec, `RFC 2281` HSRP, `RFC 2131/1542` DHCP, `RFC 6950` Split-Horizon DNS, `RFC 4594` DiffServ QoS, `RFC 8907` TACACS+, `RFC 5905` NTPv4, `RFC 5424` Syslog, `RFC 4251` SSH, `RFC 3414` SNMPv3, `IEEE 802.1AX` LACP, `IEEE 802.1w` RSTP) kết hợp chặt chẽ với **Phương pháp luận thiết kế mạng Top-Down** trong giáo trình *Cài đặt và Quản trị mạng* (*TS. Bùi Trọng Tùng — SoICT, HUST*).

---

### 3. Mục tiêu Thiết kế

Đồ án hướng tới mục tiêu thiết kế một kiến trúc mạng doanh nghiệp chuỗi nhà thuốc thế hệ mới (phiên bản `v2`, khắc phục triệt để 10 lỗ hổng kỹ thuật thường gặp ở các mô hình đơn giản hóa `v1`), hội tụ đồng thời **4 tính chất trọng tâm** cùng **3 trụ cột kỹ thuật vận hành**:

- **Tính Thực tế (`REAL`):** Tách biệt hoàn toàn miền định tuyến Internet eBGP của hai nhà mạng độc lập (`ISP-A AS 100`, `ISP-B AS 200`) khỏi mạng nội bộ doanh nghiệp; sử dụng dải địa chỉ công cộng độc lập nhà mạng (PI) `45.120.88.0/28` công bố cổng đặt thuốc `shop.pharma.vn` qua Static NAT tại `DMZ` kết hợp *Split-Horizon DNS*; triển khai thoát Internet cục bộ (*Local DIA*) tại chi nhánh giảm tải đường hầm VPN; và chuẩn hóa **9 VLAN nghiệp vụ chi nhánh** đúng quy chuẩn GPP/GSP/PCI-DSS.
- **Tính Chịu lỗi và Sẵn sàng cao (`HA`):** Triệt tiêu mọi điểm lỗi đơn (*Zero SPOF*) từ lớp biên Internet (Dual-ISP + tuyến tĩnh `/32` khóa underlay) đến kiến trúc **Dual-Hub HQ (`EDGE1`/`EDGE2`) + Hub 3 DR (`DR-R`) + Dual-DCI (`Tunnel10/20`)**, cặp lõi `CORE1/2` ghép `LACP Po1` + HSRP Interface Tracking + `Rapid-PVST+` đồng bộ Root Bridge, vòng chữ U chịu lỗi kép tại chi nhánh Flagship `BR1`, cùng cơ chế cấp phát IP dự phòng *Split-Scope Dual DHCP* và *Local DHCP* giúp thu ngân bán hàng offline khi mất toàn bộ WAN.
- **Tính Mở rộng (`SCAL`):** Tổ chức Trụ sở chính HQ theo mô hình khối mô-đun (*Campus 3.0*); quy hoạch khối Supernet `/22` theo công thức toán học `10.100.(4×(n-1)).0/22` cho tối đa **64 chi nhánh**; phân tách mỗi chi nhánh thành một **OSPF Area độc lập** (`Area 10 + n`) kèm tóm tắt tuyến chính xác `area range /22` tại ABR nhằm giữ gọn bảng định tuyến `Area 0` và triệt tiêu hoàn toàn lỗi *Blackhole* lẫn *Spoke-Transit*.
- **Tính Kế thừa và Chuyển tiếp (`INH`):** Tích hợp mượt mà hạ tầng kho dược/kho lạnh cũ sau sáp nhập M&A tại **`BR4`** (Router `1941`, Switch `2950-24` chạy `802.1D PVST`, IP tĩnh `192.168.40.0/23`, định tuyến `RIPv2`) với hạ tầng chuẩn mới qua ranh giới L3 `VLAN 49` (`192.168.49.0/30`) với chi phí mua sắm thiết bị mới cho phần kế thừa bằng **0 VNĐ**; sử dụng 100% chuẩn mở IEEE/IETF; và triển khai sẵn **Dual-Stack IPv6 (`2001:DB8:10::/48`) + `OSPFv3 Area 0`** tại lõi HQ.
- **Ba trụ cột kỹ thuật vận hành (`PERF`, `SEC`, `MGMT`):** Bảo đảm chất lượng dịch vụ WAN qua hàng đợi ưu tiên `PM-WAN-QOS` (`LLQ 20%` VoIP, `CBWFQ 35%` POS/COLD, `45%` default) kèm `ip mtu 1400` / `ip tcp adjust-mss 1360`; xây dựng phòng thủ chiều sâu 4 lớp (*Defense-in-Depth* L2/L3/IPsec/VTY); và tập trung hóa quản trị FCAPS (`AAA TACACS+`, `NTPv4`, `Syslog`, `SNMP`, quy trình SOP nhân bản chi nhánh mới) về máy chủ `HQ-SRV2` (`10.10.20.11`).

---

### 4. Phạm vi Dự án và Ranh giới Thực hiện

- **Quy mô quy hoạch tổng thể:** Hệ thống được thiết kế nền tảng định tuyến và đánh địa chỉ cho phép mở rộng lên tới **64 chi nhánh** trên toàn quốc mà không cần quy hoạch lại trục lõi.
- **Quy mô triển khai chi tiết và mô phỏng thực nghiệm (`v2`):** Bao gồm **6 địa điểm doanh nghiệp** là **1 Trụ sở chính (`HQ` — `AS 65001`)**, **1 Trung tâm Dự phòng Thảm họa (`DR` — `AS 65002`)**, và **4 Chi nhánh đại diện cho 4 phân hạng chuẩn công nghiệp**:
  - **`BR1` (Phân hạng L — Flagship):** Chi nhánh trung tâm lưu lượng cao, chịu lỗi kép toàn diện.
  - **`BR2` (Phân hạng M — Tiêu chuẩn):** Chi nhánh quy mô trung bình, 2 Router HSRP + 1 Access Switch.
  - **`BR3` (Phân hạng S — Tối ưu chi phí):** Cửa hàng nhỏ, 1 Router Dual-WAN + Local DHCP + Local DIA.
  - **`BR4` (Phân hạng Kế thừa M&A):** Kết hợp quầy bán lẻ chuẩn mới và phân khu kho dược cũ sáp nhập.
  - Kèm **hệ sinh thái 2 nhà mạng độc lập (`ISP-A AS 100`, `ISP-B AS 200`)** và máy chủ công cộng **`INET-SRV` (`8.8.8.8/24`)**.
- **Tổng số phần tử trên mô hình kiểm chứng:** **57 thiết bị** (gồm **24 thiết bị mạng**, **5 máy chủ**, **28 thiết bị đầu cuối đại diện thuộc 8 nhóm nghiệp vụ**) kết nối qua **64 liên kết vật lý**.
- **Ranh giới công việc:**
  - *Phần thực hiện:* Khảo sát nghiệp vụ và mã hóa **25 yêu cầu định lượng (`R-*`)**; thiết kế logic hoàn chỉnh; lựa chọn thiết bị thương mại thực tế ánh xạ sang mô hình Packet Tracer 9.0.0 kèm dự toán **CAPEX/OPEX/TCO**; xây dựng, kiểm toán tĩnh và vá 5 điểm kỹ thuật trên toàn bộ bộ cấu hình 24 thiết bị + kịch bản dựng tự động; đặc tả đầy đủ **12 kịch bản kiểm thử Control Plane (`T1..T12`)** trên Packet Tracer 9.0.0; và thực hiện **mô phỏng định lượng Data Plane cùng 2 kịch bản tối ưu thuật toán (AQM/QoS và TCP WAN)** dựa trên thiết kế `ns-3` Digital Twin WAN.
  - *Phần không thực hiện:* Không triển khai thi công kéo cáp, lắp đặt tủ rack vật lý ngoài thực địa; chưa bấm chạy thu ảnh chụp màn hình GUI trực tiếp từng bước trong Packet Tracer 9.0.0 (đã cung cấp đầy đủ bộ script dựng, script vá nóng `patch_hotfix_v2.js` và hướng dẫn chi tiết từng bước `T1..T12` để nghiệm thu).

---

### 5. Phương pháp luận và Công cụ Sử dụng

Báo cáo tuân thủ nghiêm ngặt **Phương pháp luận Thiết kế mạng theo hướng Top-Down** gồm 4 giai đoạn liên hoàn, trong đó mọi quyết định kỹ thuật ở tầng dưới đều phải chứng minh khả năng thỏa mãn các mã yêu cầu định lượng (`R-REAL`, `R-HA`, `R-SCAL`, `R-INH`, `R-PERF`, `R-SEC`, `R-MGMT`) đã xác lập ở Chương 1:

```mermaid
flowchart LR
    C1["Chuong 1: Phan tich Yeu cau\n1.1-1.2 Nghiep vu GSP/GPP/PCI\n1.3 4 Tinh chat + PERF/SEC/MGMT\n1.6 Ma hoa 25 ma R-REAL..R-MGMT"] -->|"Truy vet xuoi"| C2["Chuong 2: Thiet ke Logic\n2.1-2.8 Topo, VLAN/IP, WAN,\nOSPF/BGP, HSRP, ACL, Dich vu"]
    C2 -->|"Truy vet xuoi"| C3["Chuong 3: Thiet ke Vat ly\n3.1-3.4 Thiet bi thuong mai\nanh xa PT 9.0.0 & Du toan TCO"]
    C3 -->|"Truy vet xuoi"| C4["Chuong 4: Mo phong & Kiem chung\n4.1-4.4 57 thiet bi / 64 lien ket\n12 Test Cases & ns-3 Data Plane"]
    C4 -->|"Doi chung nguoc: 25 ma R-*"| C1
```

*Hình 0.1. Chu trình thiết kế mạng theo hướng Top-Down gắn với cơ chế truy vết ngược 25 mã yêu cầu `R-*`.*

Về công cụ thực nghiệm, hệ thống áp dụng **chiến lược mô phỏng lai (*Hybrid Simulation*)** nhằm tận dụng tối đa ưu điểm của hai công cụ bổ trợ cho nhau:
- **Cisco Packet Tracer 9.0.0:** Chịu trách nhiệm dựng mô hình toàn cảnh **57 thiết bị / 64 liên kết**, kiểm chứng chính xác cấu hình Cisco IOS CLI, chuyển mạch L2/L3, OSPF Multi-Area, eBGP, GRE over IPsec, NAT/PAT, HSRP Tracking, LACP, ACL phân vùng, DHCP Snooping/DAI và tích hợp kế thừa `RIPv2 <-> OSPF`.
- **Trình mô phỏng `ns-3` (`Digital Twin WAN` 10 nút) & Bộ mô phỏng sự kiện rời rạc Python:** Bổ khuyết điểm mù của Packet Tracer ở tầng lưu lượng Data Plane — đo đạc định lượng hiện tượng tắc nghẽn *Bufferbloat*, độ trễ đuôi (`p95`/`p99`), *Jitter* thoại VoIP theo chuẩn ITU-T G.114, suy hao gói ngẫu nhiên/theo cụm và hiệu quả các thuật toán tối ưu `FQ-CoDel`/`COBALT` và `TCP BBR`.

---

### 6. Bố cục Báo cáo

Phần nội dung chính của báo cáo được tổ chức thành 4 chương và phần Kết luận – Phụ lục:
- **Chương 1. Phân tích Yêu cầu Hệ thống:** Khảo sát tổ chức, phân tích nghiệp vụ và hành lang pháp lý (GPP/GSP/WHO/PCI-DSS/NIST), định nghĩa 4 tính chất trọng tâm + 3 trụ cột kỹ thuật kèm mô hình toán học độ sẵn sàng, tính toán lưu lượng – băng thông cho từng hạng site, phân tích ràng buộc và bảng mã hóa **25 yêu cầu `R-*`**.
- **Chương 2. Thiết kế Mức Logic:** Trình bày thiết kế topo 7 phân vùng, giải trình kiến trúc Collapsed Core HQ và 4 mô hình chi nhánh, quy hoạch IPv4 VLSM mở rộng 64 nhánh + Dual-Stack IPv6, thiết kế kết nối WAN/IPsec/MTU-MSS/NAT, định tuyến đa vùng OSPF/eBGP/RIPv2 (triệt tiêu Blackhole & Spoke-Transit), dự phòng 5 lớp, bảo mật Defense-in-Depth 4 lớp + QoS `PM-WAN-QOS` (đã cập nhật 5 bản vá kỹ thuật) và dịch vụ Split-Horizon DNS / Split-Scope DHCP / FCAPS.
- **Chương 3. Thiết kế Mức Vật lý và Dự toán:** Xây dựng bộ 10 tiêu chí chọn thiết bị, bảng so sánh chọn thiết bị thương mại ánh xạ sang model Packet Tracer 9.0.0, sơ đồ tủ rack – đi dây và bảng 64 liên kết vật lý chuẩn xác, cùng dự toán CAPEX (ghi rõ **0 VNĐ** cho cụm kế thừa `BR4` và tách riêng hạ tầng ISP), OPEX đường truyền và TCO 12–36 tháng.
- **Chương 4. Mô phỏng, Kiểm chứng và Quản trị:** Mô tả môi trường mô phỏng 57 thiết bị trên Packet Tracer 9.0.0, trích đoạn CLI chuẩn sau khi áp dụng 5 bản vá, đặc tả chi tiết **12 kịch bản kiểm thử Control Plane (`T1..T12`)**, kết quả thực nghiệm định lượng Data Plane & tối ưu thuật toán với `ns-3` kèm bảng số liệu CSV và 3 biểu đồ phân tích, cùng quy trình quản trị FCAPS và SOP 5 bước mở rộng từ `BR5` đến `BR64`.
- **Kết luận, Tài liệu Tham khảo và Phụ lục:** Tổng kết đối chiếu hoàn chỉnh 25 mã `R-*`, phân tích trung thực các hạn chế khách quan và hướng phát triển thực tế (NGFW, SD-WAN, 802.1X NAC, SNMPv3, IPv6 toàn mạng), cùng danh mục 21 nhóm tài liệu tham khảo chính thống đã xác minh.

---

# CHƯƠNG 1. PHÂN TÍCH YÊU CẦU HỆ THỐNG

Trong quy trình thiết kế mạng theo hướng **Top-Down**, Chương 1 giữ vai trò nền tảng quyết định tính đúng đắn của toàn bộ kiến trúc logic (Chương 2), lựa chọn phần cứng (Chương 3) và tiêu chí nghiệm thu (Chương 4). Chương này trình bày kết quả khảo sát tổ chức, cơ sở thực tiễn – pháp lý ngành dược phẩm, định lượng các chỉ tiêu sẵn sàng và băng thông, phân tích ràng buộc, và chuẩn hóa **25 mã yêu cầu hệ thống (`R-*`)** làm trục truy vết xuyên suốt toàn báo cáo.

---

## 1.1. Khảo sát Tổ chức, Cơ sở Thực tiễn & Mô hình Site

### 1.1.1. Cơ sở thực tiễn tham khảo và mô hình vận hành chuỗi nhà thuốc

Như đã nêu tại phần Mở đầu, **trong thực tế không có doanh nghiệp bán lẻ dược phẩm nào công bố công khai sơ đồ topology nội bộ, quy hoạch địa chỉ IP hay cấu hình thiết bị mạng/tường lửa** vì lý do an ninh mạng, bí mật vận hành và tuân thủ các quy định bảo mật dữ liệu y tế cũng như chuẩn thanh toán **PCI-DSS v4.0**. Do đó, bối cảnh tổ chức và các thông số nghiệp vụ đầu vào của hệ thống được tổng hợp từ **4 nguồn chính thống công khai**:
1. **Thực tiễn vận hành công khai của các chuỗi nhà thuốc lớn** (*FPT Long Châu*, *Pharmacity*, *CVS Health*): mô hình cửa hàng đa quy mô từ *Flagship* trung tâm tới cửa hàng vệ tinh tối ưu diện tích; quy trình bán hàng ERP thời gian thực, thanh toán không tiền mặt, liên thông đơn thuốc quốc gia; giám sát kho lạnh vắc-xin $+2^\circ\text{C}$–$+8^\circ\text{C}$ 24/7; và bài toán sáp nhập (M&A) kho dược/điểm bán cũ.
2. **Cisco Validated Designs (CVD):** bộ khung *Enterprise Campus 3.0 / ECNM*, *Campus LAN Collapsed Core*, *Cisco SAFE*, *Unified Branch S/M/L* và *Retail & PCI Profile*.
3. **Hành lang pháp lý ngành Dược và chuẩn an ninh quốc tế:** **Thông tư 02/2018/TT-BYT (GPP)**, **Thông tư 36/2018/TT-BYT (GSP)**, **WHO TRS 961 Annex 9**, **PCI-DSS v4.0**, **NIST SP 800-41 Rev. 1** và **NIST SP 800-82 Rev. 3**.
4. **Chuẩn giao thức mở IETF RFC / IEEE** kết hợp phương pháp luận **Top-Down** (*TS. Bùi Trọng Tùng — SoICT, HUST*).

### 1.1.2. Cơ cấu tổ chức và các bên liên quan (*Stakeholders*)

Mạng doanh nghiệp phục vụ **6 nhóm đối tượng sử dụng và quản trị** với đặc quyền truy cập, yêu cầu SLA và mức độ tin cậy hoàn toàn khác nhau:

1. **Ban Giám đốc & Khối Quản lý Chuỗi:** Truy cập hệ thống báo cáo quản trị ERP, tồn kho đa điểm và dashboard giám sát tuân thủ GSP/GPP tại Trụ sở chính (HQ) hoặc từ các chi nhánh.
2. **Đội ngũ Quản trị Mạng & An ninh (Admin / NOC):** Quản trị tập trung toàn bộ thiết bị định tuyến, chuyển mạch, máy chủ thông qua **SSHv2**, xác thực **AAA TACACS+**, giám sát **Syslog/SNMP** từ phân vùng `VLAN 40 (OFFICE)` hoặc `VLAN 99 (MGMT)` (điển hình là máy trạm `HQ-ADMIN-PC`).
3. **Dược sĩ Trưởng, Nhân viên Văn phòng & Kế toán:** Vận hành phần mềm ERP, quản lý hạn dùng/lô thuốc, xuất hóa đơn điện tử, tư vấn khách hàng từ xa qua điện thoại IP (`VLAN 50 VOIP`) và tra cứu văn bản y tế công cộng trên Internet (`VLAN 40 OFFICE`).
4. **Thu ngân & Dược sĩ Quầy Bán hàng (POS):** Sử dụng máy tính tiền (`VLAN 10 POS`) kết nối liên tục về máy chủ ERP để bán hàng, thanh toán thẻ và đẩy dữ liệu liên thông CSDL Dược Quốc gia; không được phép truy cập Internet tự do nhằm giảm bề mặt tấn công mã độc.
5. **Nhân viên Vận hành Kho dược & Kho lạnh GSP:** Giám sát tủ lạnh/kho lạnh bảo quản vắc-xin và sinh phẩm (`VLAN 31 COLD`), vận hành cảm biến môi trường IoT (`VLAN 30 IOT`) và quản lý hệ thống camera an ninh/NVR (`VLAN 70 CAM`), bao gồm cả phân khu kho dược cũ sáp nhập tại `BR4`.
6. **Khách hàng:** Tương tác qua 3 điểm chạm độc lập gồm **Kiosk tra cứu thông tin thuốc** tại sảnh (`VLAN 80 KIOSK`), **Wi-Fi miễn phí tại cửa hàng** (`VLAN 60 GUEST`), và **Cổng thương mại điện tử đặt thuốc trực tuyến `shop.pharma.vn`** đặt tại vùng đệm DMZ (`VLAN 15 DMZ`) phục vụ khách từ Internet.

```mermaid
flowchart TD
    BGD["Ban Giam doc & Quan ly Chuoi\nBao cao ERP, Ton kho, Tuan thu GSP/GPP"] --> NOC["Doi ngu CNTT / NOC Admin\nVLAN 99 MGMT & VLAN 40 Admin\nSSHv2, AAA TACACS+, NTP, Syslog, SNMP"]
    BGD --> DS["Duoc si & Van phong / Ke toan\nVLAN 40 OFFICE & VLAN 50 VOIP\nERP, Hoa don dien tu, Tu van thoai IP"]
    BGD --> TN["Thu ngan Quay thuoc\nVLAN 10 POS\nBan le, Thanh toan PCI, Lien thong GPP"]
    BGD --> KHO["Van hanh Kho duoc & Kho lanh\nVLAN 31 COLD, VLAN 30 IOT, VLAN 70 CAM\nGiam sat 2-8 do C GSP & Kho cu BR4"]
    KH["Khach hang Ben ngoai\nVLAN 60 GUEST, VLAN 80 KIOSK,\nDMZ shop.pharma.vn"] -->|"Truy cap co lap"| DMZ["Dich vu Cong cong & Ban le\nStatic NAT DMZ / Local DIA Internet"]
```

*Hình 1.1. Sơ đồ tổ chức nghiệp vụ gắn với các nhóm người dùng và phân vùng mạng.*

### 1.1.3. Phân loại mô hình 6 Site doanh nghiệp và hiện trạng hạ tầng

Khác với các mô hình giả định đồng nhất mọi chi nhánh theo một khuôn mẫu duy nhất, kiến trúc `v2` phân tách rõ vai trò **6 địa điểm doanh nghiệp** (kèm hệ sinh thái mô phỏng **2 nhà mạng độc lập `ISP-A`, `ISP-B`** và **`INET-SRV`**):
- **Làm rõ vai trò Site Dự phòng `DR` vs Kho dược:** Trong mô hình `v2`, **`DR` (*Disaster Recovery*)** là **Trung tâm Dự phòng Thảm họa CNTT/ERP** (vận hành máy chủ bản sao `DR-SRV 10.11.20.10`, kết nối Dual-ISP và Dual-DCI về HQ), **không phải kho hàng vật lý**. Ngược lại, nghiệp vụ **kho dược và kho lạnh kế thừa** được đặt tại phân khu sáp nhập của chi nhánh **`BR4`** (`192.168.40.0/24` và `192.168.41.0/24`), đồng thời mọi chi nhánh chuẩn đều có phân vùng `VLAN 31 (COLD)` riêng cho tủ/kho lạnh bảo quản tại chỗ.
- **Hiện trạng hạ tầng (*Greenfield vs Brownfield*):**
  - *Xây mới chuẩn hóa (Greenfield):* Trụ sở chính `HQ`, Trung tâm `DR`, 3 chi nhánh mở mới đại diện 3 phân hạng chuẩn (`BR1` hạng L, `BR2` hạng M, `BR3` hạng S) và phân khu bán lẻ mới của `BR4`.
  - *Hạ tầng kế thừa sau M&A (Brownfield):* Phân khu kho dược và kho lạnh cũ tại `BR4` đang vận hành cặp thiết bị đời cũ **Router `Cisco 1941`** và **Switch 10/100 `Catalyst 2950-24`** chạy **`802.1D PVST`**, đánh địa chỉ tĩnh trên 2 lớp mạng `192.168.40.0/24` và `192.168.41.0/24`, định tuyến bằng **`RIPv2`**. Yêu cầu đặt ra là tích hợp thông suốt hai chiều với hệ thống mới mà **không cần đầu tư thay thế phần cứng cũ đang chạy ổn định**.

**Bảng 1.1. Đặc tả quy mô và hiện trạng 6 địa điểm doanh nghiệp (kèm phân khu mô phỏng Internet)**

| Mã Site | Vai trò & Phân hạng | Quy mô mặt bằng & Nhân sự/ca *(ước lượng thực tế)* | Đầu cuối triển khai thực tế (`v2`) & Quy hoạch tối đa/site | Hiện trạng & Giao thức chính |
| :--- | :--- | :--- | :--- | :--- |
| **`HQ`** | Trụ sở chính & Data Center (`AS 65001`) | Tòa nhà văn phòng + Phòng máy chủ tập trung (~600 m², 45 nhân sự CNTT/nghiệp vụ) | **10** đầu cuối/Server đại diện trên mô hình (`3` Server + `7` đầu cuối); Quy hoạch `/24` phục vụ > 250 thiết bị nội bộ | Xây mới chuẩn Modular Collapsed Core; `OSPF Area 0`, `OSPFv3 IPv6`, `eBGP`, `LACP Po1`, `HSRP Track` |
| **`DR`** | Trung tâm Dự phòng Thảm họa (`AS 65002`) | Cụm colocation / Data Center dự phòng (~40 m², vận hành từ xa bởi NOC HQ) | **1** máy chủ dự phòng `DR-SRV` (`10.11.20.10`) trên mô hình; sẵn sàng mở rộng tủ rack máy chủ dự phòng | Xây mới; Dual-ISP (`ISP-A/B`), `Dual-DCI`, `Hub 3 VPN`, `eBGP`, `OSPF Area 0 + ABR Area 11..14` |
| **`BR1`** | Chi nhánh **L — Flagship** | Nhà thuốc trung tâm lớn (~250 m², 12–15 nhân sự/ca, lưu lượng giao dịch cao) | **6** đầu cuối đại diện trên mô hình (`POS1`, `COLD1`, `PHONE1`, `OFF1`, `AP-GUEST`, `GUEST-TAB`); Quy hoạch `/22`: **1.022 IP khả dụng** (9 VLAN) | Xây mới chuẩn chịu lỗi kép vòng chữ U (`2` Router HSRP + `2` Switch `LACP Po1`); `OSPF Area 11` |
| **`BR2`** | Chi nhánh **M — Tiêu chuẩn** | Nhà thuốc phố quy mô vừa (~120 m², 6–8 nhân sự/ca) | **4** đầu cuối đại diện trên mô hình (`POS1`, `OFF1`, `AP-GUEST`, `GUEST-TAB`); Quy hoạch `/22`: **1.022 IP khả dụng** (9 VLAN) | Xây mới cân bằng HA & chi phí (`2` Router HSRP + `1` Switch); `OSPF Area 12` |
| **`BR3`** | Chi nhánh **S — Tối ưu CAPEX** | Điểm bán nhỏ / quầy thuốc dân cư (~50 m², 3–4 nhân sự/ca) | **5** đầu cuối đại diện trên mô hình (`POS1`, `COLD1`, `OFF1`, `AP-GUEST`, `GUEST-TAB`); Quy hoạch `/22`: **1.022 IP khả dụng** (9 VLAN) | Xây mới tối giản (`1` Router Dual-WAN + `1` Switch), `Local DHCP 8 pool` + `Local DIA`; `OSPF Area 13` |
| **`BR4`** | Chi nhánh **Kế thừa M&A** | Cửa hàng mới (~100 m²) kết hợp Kho dược/Kho lạnh cũ sáp nhập (~300 m², 8–10 nhân sự) | **6** đầu cuối đại diện (`4` đầu cuối mới + `2` máy tĩnh kho cũ `192.168.40.50`, `.41.50`); Quy hoạch `/22` mới + `/23` cũ | **Lai ghép:** Khu mới chuẩn `OSPF Area 14` + Khu cũ kế thừa `1941`/`2950-24`/`RIPv2`/`PVST` qua `VLAN 49` |
| *`Internet/ISP`* | *Hệ sinh thái ngoài DN* | *2 nhà mạng độc lập (`ISP-A AS 100`, `ISP-B AS 200`) + `INET-SRV` (`8.8.8.8`)* | *`3` thiết bị mô phỏng Internet công cộng (không thuộc tài sản mua sắm DN)* | *`eBGP Peering` tại `192.0.2.0/30`, Public DNS + HTTP kiểm chứng* |

> **Ghi chú quy mô mô hình kiểm chứng:** Tổng cộng trên toàn topology gồm **57 thiết bị** (**24 thiết bị mạng** gồm 22 thiết bị doanh nghiệp + 2 thiết bị ISP, **5 máy chủ** gồm 4 máy chủ doanh nghiệp + `INET-SRV`, và **28 đầu cuối đại diện**) đấu nối qua **64 liên kết vật lý**, trong đó phân hệ chi nhánh được quy hoạch sẵn cho tối đa **64 chi nhánh** (`BR1..BR64`).

---

## 1.2. Phân tích Nghiệp vụ, Ứng dụng & Cơ sở Pháp lý

Mỗi nhóm ứng dụng trong chuỗi nhà thuốc đều gắn với một hành lang pháp lý hoặc tiêu chuẩn kỹ thuật cụ thể. Việc phân tích đúng bản chất nghiệp vụ giúp tránh hai thái cực sai lầm: gộp chung mọi thiết bị vào một mạng phẳng gây mất an toàn thanh toán/y tế, hoặc chia cắt thiếu căn cứ gây tốn kém và cản trở vận hành.

1. **Phần mềm bán hàng POS & Liên thông CSDL Dược Quốc gia (`VLAN 10 POS`):**
   - *Căn cứ pháp lý:* **Thông tư 02/2018/TT-BYT (GPP)** yêu cầu nhà thuốc phải có phần mềm quản lý bán lẻ và kết nối liên thông dữ liệu mua bán thuốc, đơn thuốc với hệ thống dược quốc gia; đồng thời máy POS xử lý giao dịch thẻ phải tuân thủ **PCI-DSS v4.0 (Requirement 1)** về tách biệt phân vùng môi trường dữ liệu thẻ (*Cardholder Data Environment — CDE*) bằng các kiểm soát mạng nghiêm ngặt (*Deny by default*).
   - *Yêu cầu kỹ thuật:* Không được gián đoạn trong giờ mở cửa, truyền dữ liệu về máy chủ ERP `HQ-SRV1` (`10.10.20.10`) hoặc `DR-SRV` (`10.11.20.10`), bị cấm truy cập trực tiếp Internet từ máy quầy và được ưu tiên băng thông trên đường truyền WAN.
2. **Hệ thống giám sát chuỗi cung ứng lạnh vắc-xin $+2^\circ\text{C}$ đến $+8^\circ\text{C}$ (`VLAN 31 COLD`):**
   - *Căn cứ pháp lý:* **Thông tư 36/2018/TT-BYT (GSP)** và hướng dẫn quốc tế **WHO TRS 961 Annex 9** (*Model guidance for the storage and transport of time- and temperature-sensitive pharmaceutical products — TTSPPs*) quy định thiết bị theo dõi nhiệt độ kho lạnh phải ghi nhận dữ liệu tự động liên tục, có cơ chế phát cảnh báo tức thời khi nhiệt độ vượt ngưỡng (24/7) và bảo đảm tính toàn vẹn dữ liệu kiểm toán.
   - *Yêu cầu kỹ thuật:* Tách khỏi `VLAN 30 (IOT)` thông thường và khỏi mạng văn phòng; chỉ được phép gửi dữ liệu giám sát về `HQ-SRV2` (`10.10.20.11`) và `DR-SRV` (`10.11.20.10`), cấm hoàn toàn truy cập Internet trực tiếp nhằm ngăn tấn công giả mạo dữ liệu nhiệt độ hoặc ransomware làm tê liệt kho lạnh.
3. **Cổng thương mại điện tử đặt thuốc `shop.pharma.vn` (`VLAN 15 DMZ`):**
   - *Căn cứ tiêu chuẩn:* **NIST SP 800-41 Rev. 1** (*Guidelines on Firewalls and Firewall Policy*) quy định mọi máy chủ dịch vụ công cộng tiếp nhận kết nối trực tiếp từ Internet phải đặt trong vùng đệm **DMZ** độc lập, không cho phép khởi tạo kết nối ngược từ DMZ vào mạng lõi nội bộ (`ERP`, `SERVER`, `OFFICE`).
4. **Thoại IP tư vấn dược sĩ & điều phối nội bộ (`VLAN 50 VOIP`):**
   - *Căn cứ tiêu chuẩn:* Chuẩn **IETF RFC 4594** xếp thoại tương tác vào lớp *Telephony* sử dụng nhãn **DSCP EF** (*Expedited Forwarding*) và khuyến nghị chất lượng thoại **ITU-T G.114** đòi hỏi độ trễ một chiều $\le 150\text{ ms}$, biến thiên độ trễ (*Jitter*) $\le 30\text{ ms}$ và tỷ lệ mất gói $< 1\%$.
5. **Cảm biến môi trường (`VLAN 30 IOT`), Kiosk tra cứu (`VLAN 80 KIOSK`), Camera an ninh (`VLAN 70 CAM`), Văn phòng ERP/Kế toán (`VLAN 40 OFFICE`) & Wi-Fi Khách (`VLAN 60 GUEST`):**
   - *Căn cứ tiêu chuẩn:* **NIST SP 800-82 Rev. 3** (*Guide to Operational Technology Security*) và **Cisco SAFE / PCI Retail Profile** yêu cầu cách ly hoàn toàn các thiết bị nhúng/OT/công cộng (`IOT`, `CAM`, `KIOSK`) và mạng không tin cậy của khách (`GUEST`) khỏi mạng quản trị, POS và máy chủ. Luồng `GUEST` cần thoát Internet cục bộ để không chiếm dụng đường hầm VPN về HQ.
6. **Dịch vụ hạ tầng lõi & Quản trị tập trung (`VLAN 20 SERVER` & `VLAN 99 MGMT`):**
   - Gồm các dịch vụ sống còn: ERP (`HQ-SRV1`/`DR-SRV`), **Split-Horizon DNS**, **Split-Scope Dual DHCP**, và mặt phẳng quản trị tập trung trên `HQ-SRV2` (`AAA TACACS+` theo **RFC 8907**, `NTPv4` theo **RFC 5905**, `Syslog` theo **RFC 5424**, `SNMP`) phục vụ đối soát thời gian thực khi thanh tra GSP/PCI-DSS.

**Bảng 1.2. Ma trận Nghiệp vụ — Ứng dụng — Căn cứ Pháp lý/Tiêu chuẩn — Yêu cầu SLA**

| Nhóm Nghiệp vụ / Ứng dụng | Phân vùng (`VLAN`) | Căn cứ Pháp lý / Tiêu chuẩn | Mức độ quan trọng | Yêu cầu SLA (Sẵn sàng, Độ trễ, Bảo mật) |
| :--- | :--- | :--- | :---: | :--- |
| Bán hàng POS & Liên thông Dược Quốc gia | `VLAN 10 (POS)` | **TT 02/2018/TT-BYT (GPP)**; **PCI-DSS v4.0 (Req. 1)** | **Rất cao** | $A \ge 99{,}95\%$ (HQ/L), $\ge 99{,}9\%$ (M/S) + bán offline; RTT WAN $< 100\text{ ms}$; Cô lập 2 chiều khỏi Internet & Guest |
| Giám sát nhiệt độ kho lạnh vắc-xin `2–8°C` | `VLAN 31 (COLD)` | **TT 36/2018/TT-BYT (GSP)**; **WHO TRS 961 Annex 9**; **NIST SP 800-82r3** | **Rất cao** | Truyền cảnh báo 24/7 về `HQ-SRV2`/`DR-SRV`; ưu tiên WAN; cấm Internet & truy cập ngang |
| Kho dược/lạnh cũ sáp nhập M&A (`BR4`) | `VLAN 40/41 Legacy` | **TT 36/2018/TT-BYT (GSP)**; **Cisco SAFE** | **Cao** | Giữ IP tĩnh `192.168.40.0/23`, liên thông 2 chiều với ERP HQ/DR & Internet không gián đoạn |
| Máy chủ lõi ERP, DNS, DHCP, AAA, Syslog | `VLAN 20 (SERVER)` | **PCI-DSS v4.0**; **RFC 2131, 6950, 8907, 5905, 5424** | **Rất cao** | Tách 2 máy chủ `HQ-SRV1/2` + `DR-SRV` dự phòng; Split-Horizon DNS & Split-Scope DHCP không trùng IP |
| Cổng thương mại điện tử `shop.pharma.vn` | `VLAN 15 (DMZ)` | **NIST SP 800-41 Rev. 1**; **Cisco SAFE** | **Cao** | Truy cập Public qua `45.120.88.10` (2 ISP); chặn DMZ khởi tạo phiên vào mạng nội bộ |
| Thoại IP tư vấn dược sĩ | `VLAN 50 (VOIP)` | **IETF RFC 4594 (`EF`)**; **ITU-T G.114** | **Cao** | Độ trễ 1 chiều $\le 150\text{ ms}$, Jitter $\le 30\text{ ms}$, Loss $< 1\%$; ưu tiên hàng đợi LLQ `20%` |
| Văn phòng ERP, Kế toán, Hóa đơn ĐT, Admin | `VLAN 40 (OFFICE)` | **TT 02/2018/TT-BYT**; **Cisco SAFE** | **Cao** | Truy cập ERP, Internet công cộng (DIA) và SSH quản trị có kiểm soát `ACL-MGMT-VTY` |
| Cảm biến IoT chung & Kiosk tra cứu y tế | `VLAN 30 (IOT)`, `VLAN 80 (KIOSK)` | **NIST SP 800-82 Rev. 3**; **Cisco SAFE** | **Trung bình** | Tách khỏi POS/Office; áp dụng bảo vệ tầng Access (`DHCP Snooping`, `DAI`, `Port-Security`) |
| Camera giám sát an ninh & NVR | `VLAN 70 (CAM)` | **NIST SP 800-82 Rev. 3**; **RFC 4594** | **Trung bình** | Lưu trữ cục bộ NVR, chỉ đẩy stream xem từ xa hạn chế; không được chiếm băng thông POS/VoIP |
| Wi-Fi miễn phí cho khách hàng | `VLAN 60 (GUEST)` | **PCI-DSS v4.0**; **Cisco SAFE** | **Thấp** | Chỉ đi Internet (Local DIA) & DMZ Web; **chặn tuyệt đối 100%** truy cập `10/8`, `172.16/12`, `192.168/16` |
| Mặt phẳng điều khiển & Quản trị thiết bị | `VLAN 99 (MGMT)` | **Cisco SAFE**; **RFC 4251, 8907** | **Rất cao** | Chỉ quản trị qua `SSHv2` từ subnet cho phép; đồng bộ thời gian & nhật ký phục vụ kiểm toán |

---

## 1.3. Yêu cầu Hệ thống & Định hướng Kiến trúc (4 Tính chất Trọng tâm + 3 Trụ cột Kỹ thuật)

Để hiện thực hóa đồng bộ bài toán nghiệp vụ tại Mục 1.2, yêu cầu hệ thống được tổ chức thành **7 nhóm tiêu chí kỹ thuật định lượng**, trong đó **4 tính chất trọng tâm** (*Thực tế, Chịu lỗi, Mở rộng, Kế thừa*) làm trục kiến trúc và **3 trụ cột kỹ thuật** (*Hiệu năng, Bảo mật, Quản trị*) bảo đảm chất lượng vận hành:

### 1.3.1. Bốn tính chất trọng tâm

1. **Tính Thực tế (`REAL`):**
   - Hạ tầng Internet công cộng phải mô phỏng đúng thực tế đa nhà mạng độc lập (`ISP-A AS 100`, `ISP-B AS 200`) trao đổi tuyến qua **eBGP**; doanh nghiệp sử dụng dải Public PI riêng (`45.120.88.0/28`), tuyệt đối không rò rỉ địa chỉ Private `10.0.0.0/8` hay `192.168.0.0/16` ra bảng định tuyến BGP Internet.
   - Dịch vụ Web DMZ công khai (`shop.pharma.vn`) phải hỗ trợ *Split-Horizon DNS* để người dùng nội bộ truy cập thẳng IP nội bộ `10.10.15.10` (tránh *NAT Hairpinning*), trong khi khách bên ngoài truy cập Public IP `45.120.88.10`.
   - Chi nhánh phải triển khai *Local Internet Breakout* (**Local DIA**) cho Wi-Fi khách và truy cập web công cộng nhằm giảm tối thiểu $40\%$ lưu lượng đi vòng qua đường hầm VPN về HQ, đồng thời tự động chuyển sang Central NAT qua `EDGE2` khi mất WAN chính.
   - Phân vùng **9 VLAN chi nhánh** sát với nghiệp vụ thực tế ngành dược và chuẩn PCI-DSS/GSP/GPP.

2. **Tính Chịu lỗi / Độ sẵn sàng cao (`HA`) và Mô hình Toán học Kiểm chứng:**
   - **Kiến trúc Zero SPOF đa tầng:** Kết nối đồng thời 2 ISP tại mọi site; triển khai **Dual-Hub HQ (`EDGE1` / `EDGE2`) + Hub 3 DR (`DR-R`) + Dual-DCI (`Tunnel10/20`)** giúp đứt `EDGE1` chuyển thẳng sang `EDGE2` trong $\le 10\text{ s}$ (cấu hình thực tế $\approx 9\text{ s}$ với OSPF `hello 3s / dead 9s`) mà không *hairpin* qua DR; dự phòng Gateway HSRP có *Interface Tracking* tại lõi HQ và Flagship `BR1` / `BR2`; ghép kênh `LACP Po1` và `Rapid-PVST+` đồng bộ Root Bridge; cùng *Split-Scope Dual DHCP* và *Local DHCP* bảo đảm bán hàng offline tại chi nhánh nhỏ `BR3/BR4`.
   - **Công thức toán học đánh giá Độ sẵn sàng (Availability):**
     - Độ sẵn sàng của một thành phần đơn lẻ có thời gian trung bình giữa các lần hỏng $\text{MTBF}$ (*Mean Time Between Failures*) và thời gian khắc phục trung bình $\text{MTTR}$ (*Mean Time To Repair*):
       $$A = \frac{\text{MTBF}}{\text{MTBF} + \text{MTTR}}$$
     - Độ sẵn sàng của cụm dự phòng song song gồm $k$ nhánh độc lập (Dual-ISP, Dual-Edge, Dual-Core HSRP/LACP, Dual-Switch `BR1`, Dual-Site HQ+DR):
       $$A_{\text{parallel}} = 1 - \prod_{i=1}^{k} (1 - A_i)$$
     - Độ sẵn sàng đầu-cuối (*End-to-End*) trên chuỗi nối tiếp $m$ lớp mạng dữ liệu (Access Switch $\rightarrow$ Branch Router $\rightarrow$ WAN ISP $\rightarrow$ HQ Edge $\rightarrow$ Core L3 $\rightarrow$ Data Center/Server):
       $$A_{\text{e2e}} = \prod_{j=1}^{m} A_{\text{layer}, j}$$
     - Thời gian gián đoạn tối đa kỳ vọng trong 1 năm ($8760\text{ giờ} = 525.600\text{ phút}$):
       $$\text{Downtime/năm (phút)} = (1 - A_{\text{e2e}}) \times 8760 \times 60$$
   - **Ví dụ tính toán kiểm chứng sự cần thiết của kiến trúc `v2`:**
     Xét các thông số độ tin cậy thực tế điển hình cho thiết bị doanh nghiệp và đường truyền viễn thông: đường truyền ISP đơn $A_{\text{WAN}} = 99{,}5\%$ ($\text{MTBF} = 1.990\text{ h}, \text{MTTR} = 10\text{ h}$); Router biên/chi nhánh $A_{\text{R}} = 99{,}95\%$ ($\text{MTBF} = 40.000\text{ h}, \text{MTTR} = 20\text{ h}$); Switch Core/Access $A_{\text{SW}} = 99{,}96\%$ ($\text{MTBF} = 50.000\text{ h}, \text{MTTR} = 20\text{ h}$); cụm máy chủ/DC đơn $A_{\text{DC}} = 99{,}95\%$:
     - *Mô hình đơn lẻ không dự phòng (Single-WAN + Single-Router + Single-DC):*
       $$A_{\text{e2e, single}} = 0{,}995 \times 0{,}9995 \times 0{,}9996 \times 0{,}9996 \times 0{,}9995 \approx 0{,}99321 \ (99{,}3210\%)$$
       Tương ứng thời gian gián đoạn lên tới $\mathbf{3.568{,}7\text{ phút/năm}}$ ($\approx \mathbf{59{,}48\text{ giờ/năm}}$ — riêng đường WAN đơn đã mất $43{,}8\text{ giờ/năm}$), hoàn toàn không đạt chuẩn giao dịch bán lẻ/GSP!
     - *Mô hình dự phòng song song trong thiết kế `v2`:*
       $$A_{\text{WAN, par}} = 1 - (1 - 0{,}995)^2 = 0{,}999975 \ (99{,}9975\%)$$
       $$A_{\text{R, par}} = 1 - (1 - 0{,}9995)^2 = 0{,}99999975, \quad A_{\text{SW/Core, par}} = 1 - (1 - 0{,}9996)^2 = 0{,}99999984$$
       $$A_{\text{DC, par (HQ+DR)}} = 1 - (1 - 0{,}9995)^2 = 0{,}99999975$$
       Khi ghép thành chuỗi đầu-cuối cho Flagship `BR1 (L)`:
       $$A_{\text{e2e, BR1}} = 0{,}999975 \times 0{,}99999975 \times 0{,}99999984 \times 0{,}99999984 \times 0{,}99999975 \approx 0{,}999974 \ (99{,}9974\%)$$
       Downtime giảm từ $59{,}48\text{ giờ/năm}$ xuống chỉ còn **$\mathbf{13{,}6\text{ phút/năm}}$ ($0{,}23\text{ giờ/năm}$)** — vượt xa mục tiêu $\ge 99{,}95\%$.

**Bảng 1.3. Chỉ tiêu Độ sẵn sàng (Availability) mục tiêu theo từng phân hạng Site (`v2`)**

| Phân hạng Site | Cấu trúc dự phòng theo chuỗi End-to-End | Độ sẵn sàng $A_{\text{e2e}}$ ước tính | Downtime kỳ vọng/năm | Mục tiêu cam kết (`R-HA-05`) |
| :--- | :--- | :---: | :---: | :--- |
| **`HQ` (theo vùng Access)** | Dual-ISP + Dual-Edge + Dual-Core HSRP/LACP + 1 Access Switch/zone + HQ/DR | **$99{,}9574\%$** | $223{,}7\text{ phút}$ ($3{,}73\text{ giờ}$) | **$\ge 99{,}95\%$** *(Đạt)* |
| **`DR` (Backup DC)** | Dual-ISP + 1 Router `DR-R` + 1 Switch `DR-SW` (dự phòng cho HQ) | **$99{,}9075\%$** *(độc lập)* / **$99{,}9999\%$** *(cụm HQ+DR)* | $486{,}3\text{ phút}$ (độc lập) | Dự phòng thảm họa cho HQ |
| **`BR1` (Flagship L)** | Dual-ISP + Dual-Router HSRP Track + Dual-Switch `LACP Po1` + Dual-Core/Hub + Dual-DC | **$99{,}9974\%$** | $13{,}6\text{ phút}$ ($0{,}23\text{ giờ}$) | **$\ge 99{,}95\%$** *(Vượt chuẩn)* |
| **`BR2` (Chuẩn M)** | Dual-ISP + Dual-Router HSRP Track + 1 Access Switch + Dual-Core/Hub + Dual-DC | **$99{,}9574\%$** | $223{,}7\text{ phút}$ ($3{,}73\text{ giờ}$) | **$\ge 99{,}90\%$** *(Đạt $\ge 99{,}95\%$)* |
| **`BR3` (Nhỏ S)** | Dual-ISP + 1 Router Dual-WAN + 1 Access Switch + Dual-Hub + Dual-DC | **$99{,}9075\%$** *(WAN online)* | $486{,}3\text{ phút}$ ($8{,}10\text{ giờ}$) | **$\ge 99{,}90\%$** + Offline Local DHCP |
| **`BR4` (Kế thừa M&A)** | Khu mới tương đương hạng S ($99{,}9075\%$); nhánh kho cũ nối tiếp thêm `1941` + `2950-24` | **$99{,}9075\%$** *(mới)* / **$99{,}8176\%$** *(kho cũ)* | $486{,}3\text{ phút}$ (khu mới) | **$\ge 99{,}90\%$** (khu mới); duy trì kho cũ ổn định trước khi nâng cấp phần cứng |

3. **Tính Mở rộng (`SCAL`):**
   - Kiến trúc HQ phân khối mô-đun (*Campus 3.0*): việc mở rộng thêm tầng làm việc hay tủ máy chủ mới chỉ cần gắn thêm Access Switch vào các cổng trunk dự phòng trên `CORE1/2` mà không thay đổi lõi hoặc biên WAN.
   - Quy hoạch không gian địa chỉ IPv4 chi nhánh theo khối Supernet `10.100.0.0/16` và công thức $10.100.(4 \times (n-1)).0/22$ hỗ trợ mượt từ 4 lên **tối đa 64 chi nhánh** (mỗi chi nhánh 1.024 địa chỉ chia 9 VLAN) mà không phải quy hoạch lại bất kỳ bảng IP hiện hữu nào.
   - Phân tách mỗi chi nhánh một **OSPF Area độc lập** (`Area 10 + n`) kết hợp tóm tắt tuyến chính xác `/22` tại ABR (`EDGE1/2`, `DR-R`) giúp bảng LSDB của Backbone `Area 0` luôn tinh gọn và triệt tiêu $100\%$ lỗi **Blackhole** lẫn **Spoke-Transit**.

4. **Tính Kế thừa & Chuyển tiếp (`INH`):**
   - Tích hợp hạ tầng Brownfield sau sáp nhập M&A tại `BR4` (`Router 1941`, `Switch 2950-24` chạy `802.1D PVST`, IP tĩnh `192.168.40.0/23`, `RIPv2`) qua ranh giới L3 `VLAN 49` (`192.168.49.0/30`) với chi phí thiết bị mua mới bằng **0 VNĐ**.
   - 100% hạ tầng mới tuân thủ chuẩn mở **IEEE/IETF** (`802.1Q`, `802.3ad/802.1AX LACP`, `802.1w Rapid-PVST+`, `OSPFv2/v3`, `eBGP`, `GRE/IPsec`), loại bỏ giao thức độc quyền hãng (`EIGRP`, `VTP`, `PAgP`) để không bị khóa chặt nhà cung cấp (*Vendor Lock-in*).
   - Triển khai sẵn **Dual-Stack IPv6 (`2001:DB8:10::/48`)** cùng **`IPv6 OSPFv3 Area 0`** tại lõi HQ để chuyển tiếp mượt lên IPv6 mà không gián đoạn dịch vụ IPv4 hiện hành.

### 1.3.2. Ba trụ cột kỹ thuật vận hành

5. **Hiệu năng & Chất lượng Dịch vụ (`PERF`):** Cam kết RTT WAN cho ERP/POS $< 100\text{ ms}$; thoại VoIP có độ trễ một chiều $\le 150\text{ ms}$, Jitter $\le 30\text{ ms}$, mất gói $< 1\%$; áp dụng `PM-WAN-QOS` (`LLQ 20%` VoIP, `CBWFQ 35%` POS/COLD, `45%` default) kèm `ip mtu 1400` và `ip tcp adjust-mss 1360` chống phân mảnh gói trên đường hầm GRE/IPsec.
6. **An toàn Bảo mật (`SEC`):** Áp dụng phòng thủ chiều sâu 4 lớp (*Defense-in-Depth*): bảo mật cổng Access L2 (`DHCP Snooping` tắt Option 82, `DAI`, `Port-Security max 2 restrict`, `PortFast + BPDU Guard`); cô lập phân vùng L3 qua ACL biên (`GUEST`, `POS`, `COLD`, `DMZ`); mã hóa đường truyền liên site **GRE over IPsec AES-256 / SHA / DH Group 5**; và khóa quản trị qua `SSHv2 + ACL-MGMT-VTY`.
7. **Quản trị Tập trung (`MGMT`):** Tập trung hóa 5 chức năng FCAPS về `HQ-SRV2` (`10.10.20.11`) qua `AAA TACACS+` (có local fallback), `NTPv4`, `Syslog`, `SNMP`, và chuẩn hóa quy trình nhân bản nhanh chi nhánh mới (`BR5..BR64`).

---

## 1.4. Phân tích Lưu lượng & Ước tính Băng thông

### 1.4.1. Danh mục 8 nhóm người dùng/thiết bị và Ma trận luồng lưu lượng

Hệ thống phục vụ **8 nhóm người dùng/thiết bị** đã được chuẩn hóa ở cả tầng cấu hình thực tế lẫn kịch bản kiểm chứng:

**Bảng 1.4a. Danh mục 8 nhóm người dùng/thiết bị trong chuỗi nhà thuốc (`v2`)**

| STT | Nhóm người dùng / Thiết bị | VLAN | Vị trí xuất hiện | Ứng dụng & Giao thức sử dụng chính |
| :---: | :--- | :---: | :--- | :--- |
| **1** | **Quản trị & Nhân viên Văn phòng / Dược sĩ** | `40 (OFFICE)` | HQ, BR1..BR4 | ERP nội bộ (HTTP/HTTPS), DNS, In hóa đơn, Web y tế/Internet công cộng, riêng Admin dùng `SSHv2` quản trị thiết bị |
| **2** | **Máy thu ngân quầy thuốc (POS)** | `10 (POS)` | BR1..BR4 | Phần mềm bán hàng POS & Liên thông Dược Quốc gia về `HQ-SRV1`/`DR-SRV` (TCP/HTTPS), DHCP, DNS, NTP |
| **3** | **Cảm biến giám sát kho lạnh GSP** | `31 (COLD)` | BR1..BR4 | Gửi dữ liệu nhiệt độ `2–8°C` và cảnh báo tự động về `HQ-SRV2`/`DR-SRV`, DHCP, DNS, NTP |
| **4** | **Cảm biến & Gateway IoT chung** | `30 (IOT)` | HQ, BR1..BR4 | Giám sát độ ẩm/môi trường quầy thuốc & Kiosk phụ trợ về hệ thống quản lý nội bộ |
| **5** | **Camera IP & Đầu ghi NVR** | `70 (CAM)` | HQ, BR1..BR4 | Ghi hình an ninh cục bộ tại NVR chi nhánh (LAN) và truyền sub-stream xem tập trung khi cần về HQ |
| **6** | **Điện thoại IP VoIP** | `50 (VOIP)` | HQ, BR1..BR4 | Thoại tư vấn dược sĩ & tổng đài nội bộ (SIP/RTP `UDP`, chuẩn codec G.711, DSCP `EF`, DHCP Option 150) |
| **7** | **Khách hàng Wi-Fi & Kiosk công cộng** | `60 (GUEST)`, `80 (KIOSK)` | HQ, BR1..BR4 | Guest duyệt Internet, truy cập cổng `shop.pharma.vn`; Kiosk tra cứu danh mục thuốc tại sảnh |
| **8** | **Thiết bị tĩnh Kho dược/lạnh cũ (`BR4`)** | `40/41 Legacy` | Cụm cũ BR4 | Trao đổi dữ liệu kho dược với `HQ-SRV1`/`DR-SRV`, cảnh báo kho lạnh cũ với `HQ-SRV2`, tra cứu Internet |

**Bảng 1.4b. Ma trận luồng lưu lượng (*Traffic Flow Matrix*) & Phân loại đường đi**

| Luồng lưu lượng | Nguồn | Đích | Giao thức / Cổng | Hướng định tuyến | Lớp QoS (`PM-WAN-QOS`) |
| :--- | :--- | :--- | :--- | :--- | :--- |
| Giao dịch POS & ERP | `VLAN 10 POS`, `VLAN 40 OFF` | `HQ-SRV1 (10.10.20.10)` / `DR-SRV` | TCP `80/443`, SQL/API | **VPN Tunnel** (`Tunnel1xx/2xx/3xx`) | **`CM-POS-COLD` (`35%`)** |
| Giám sát kho lạnh GSP | `VLAN 31 COLD`, `LEG_CLD` | `HQ-SRV2 (10.10.20.11)` / `DR-SRV` | TCP/UDP IoT Telemetry | **VPN Tunnel** | **`CM-POS-COLD` (`35%`)** |
| Thoại tư vấn VoIP | `VLAN 50 VOIP` | Nội bộ HQ / Chi nhánh khác | UDP `RTP` (`DSCP EF`) | **VPN Tunnel** | **`CM-VOIP` LLQ (`20%`)** |
| Quản trị & Giám sát | Thiết bị mạng, `HQ-ADMIN` | `HQ-SRV2 (10.10.20.11)` | `SSH 22`, `TACACS+ 49`, `NTP 123`, `Syslog 514`, `SNMP 161` | **VPN Tunnel** | **`CM-POS-COLD` (`35%`)** / MGMT |
| Wi-Fi Khách & Duyệt Web NV | `VLAN 60 GUEST`, `VLAN 40 OFF` | `INET-SRV` / Internet (`8.8.8.8`) | HTTP/HTTPS `80/443`, DNS `53` | **Local DIA (PAT `Gi0/0`)** *(Fallback `EDGE2`)* | **`class-default` (`45%`)** |
| Truy cập Web `shop.pharma.vn` | Internet / Guest vs Nội bộ | `DMZ-WEB` (`45.120.88.10` / `10.10.15.10`) | TCP `80/443`, DNS Split-Horizon | Internet $\rightarrow$ Static NAT `EDGE1/2`; Nội bộ $\rightarrow$ VPN thẳng `10.10.15.10` | `class-default` (`45%`) |
| Camera an ninh chi nhánh | `VLAN 70 CAM` | NVR nội bộ (chính) + HQ xem từ xa (phụ) | RTSP / TCP / UDP | Chủ yếu **Nội bộ LAN**; sub-stream qua VPN | **`class-default` (`45%`)** |
| Đồng bộ dữ liệu HQ $\leftrightarrow$ DR | `HQ-SRV1/2` | `DR-SRV (10.11.20.10)` | TCP Replication / Backup | **Dual-DCI (`Tunnel10/20`)** | `class-default` / Replication |

### 1.4.2. Công thức tính toán và Ước tính Băng thông WAN

Để lựa chọn gói cước đường truyền hợp lý ở Chương 3 và xác định tải đầu vào cho mô phỏng `ns-3` ở Chương 4, mô hình ước tính băng thông tách rạch ròi lưu lượng đi qua **đường hầm VPN** (chịu thêm *overhead* đóng gói GRE + IPsec ESP) và lưu lượng **thoát Internet cục bộ (Local DIA)**:

- **Băng thông đường hầm VPN về HQ/DR của chi nhánh hạng $c \in \{L, M, S, BR4\}$:**
  $$BW_{\text{VPN}}(c) = \left( N_{\text{POS}} b_{\text{POS}} + N_{\text{COLD}} b_{\text{COLD}} + N_{\text{VoIP}} b_{\text{VoIP}} + N_{\text{OFF}} b_{\text{OFF, ERP}} + N_{\text{CAM}} b_{\text{CAM, remote}} + B_{\text{MGMT}} \right) \times (1 + \alpha_{\text{enc}}) \times (1 + \beta_{\text{res}})$$
  trong đó:
  - $\alpha_{\text{enc}} = 0{,}18$ ($18\%$) là hệ số tiêu đề đóng gói **GRE (4B) + IPsec ESP AES-256/SHA (~50–60B) + Outer IP (20B)** trên cỡ gói ứng dụng trung bình;
  - $\beta_{\text{res}} = 0{,}30$ ($30\%$) là hệ số dự phòng tránh bão hòa hàng đợi (*Headroom*);
  - $b_{\text{CAM, remote}}$ chỉ tính phần sub-stream xem từ xa về HQ (camera ghi hình HD liên tục trực tiếp vào đầu ghi NVR cục bộ tại chi nhánh để không làm nghẽn WAN).

- **Băng thông thoát Internet cục bộ (Local DIA) tại chi nhánh:**
  $$BW_{\text{DIA}}(c) = \left( N_{\text{GUEST}} b_{\text{GUEST}} + N_{\text{OFF}} b_{\text{OFF, INET}} + N_{\text{KIOSK}} b_{\text{KIOSK}} \right) \times (1 + \beta_{\text{res}})$$

- **Tổng băng thông WAN tối thiểu cần thuê trên mỗi cổng ISP tại chi nhánh:**
  $$BW_{\text{WAN, branch}}(c) = BW_{\text{VPN}}(c) + BW_{\text{DIA}}(c)$$

- **Tổng băng thông WAN quy hoạch tại HQ (`EDGE1/2`) cho $N$ chi nhánh hoạt động đồng thời (hệ số đồng thời $\gamma = 0{,}70$):**
  $$BW_{\text{HQ}} = \left( \gamma \sum_{i=1}^{N} BW_{\text{VPN}}(i) + BW_{\text{DMZ}} + BW_{\text{HQ-INET}} + BW_{\text{DCI, HQ-DR}} \right) \times (1 + \beta_{\text{res}})$$

- **Phân bổ băng thông hàng đợi QoS trên mỗi cổng WAN (`PM-WAN-QOS`):**
  $$BW_{\text{VoIP, LLQ}} = 0{,}20 \cdot BW_{\text{WAN}}, \qquad BW_{\text{POS+COLD}} = 0{,}35 \cdot BW_{\text{WAN}}, \qquad BW_{\text{default}} = 0{,}45 \cdot BW_{\text{WAN}}$$

**Giả định tải đơn vị thực tế cho một phiên hoạt động đồng thời tại giờ cao điểm:**
- Máy POS ($b_{\text{POS}} = 128\text{ kbps}$); Cảm biến kho lạnh GSP + IoT ($b_{\text{COLD}} = 32\text{ kbps}$); Cuộc gọi VoIP G.711 ($b_{\text{VoIP}} = 90\text{ kbps}$); Văn phòng ERP ($b_{\text{OFF, ERP}} = 256\text{ kbps}$); Camera sub-stream xem từ xa ($b_{\text{CAM, remote}} = 512\text{ kbps}$); Quản trị Syslog/NTP/TACACS/OSPF ($B_{\text{MGMT}} = 128\text{ kbps/site}$); Khách Wi-Fi có giới hạn băng thông AP ($b_{\text{GUEST}} = 1.500\text{ kbps}$); Văn phòng duyệt Web công cộng ($b_{\text{OFF, INET}} = 1.000\text{ kbps}$); Kiosk tra cứu ($b_{\text{KIOSK}} = 256\text{ kbps}$).
- Tại HQ: $BW_{\text{DMZ}} = 20\text{ Mbps}$ (phục vụ khách truy cập `shop.pharma.vn`), $BW_{\text{HQ-INET}} = 25\text{ Mbps}$ (văn phòng HQ), $BW_{\text{DCI, HQ-DR}} = 10\text{ Mbps}$ (đồng bộ ERP/DB sang DR).

**Bảng 1.4c. Kết quả ước tính băng thông WAN theo từng phân hạng Chi nhánh & Trụ sở HQ**

| Site / Hạng | Số phiên đồng thời giả định (`POS / COLD / VoIP / OFF / CAM_rem / GUEST / KIOSK`) | Tải thô VPN (`kbps`) | $BW_{\text{VPN}}$ (`Mbps`, gồm $+18\%$ IPsec & $+30\%$ dự phòng) | Tải thô DIA (`kbps`) | $BW_{\text{DIA}}$ (`Mbps`, gồm $+30\%$ dự phòng) | Tổng $BW_{\text{WAN}}$ tính toán (`Mbps`) | Gói kênh đề xuất mỗi ISP (Chương 3) |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| **`BR1` (Hạng L)** | `6 / 4 / 4 / 5 / 4 / 10 / 2` | $4.712$ | **$7{,}23$** | $20.512$ | **$26{,}67$** | **$33{,}89$** | **50 Mbps** ($\times 2$ ISP) |
| **`BR2` (Hạng M)** | `4 / 2 / 2 / 3 / 2 / 6 / 1` | $2.676$ | **$4{,}10$** | $12.256$ | **$15{,}93$** | **$20{,}04$** | **30 Mbps** ($\times 2$ ISP) |
| **`BR3` (Hạng S)** | `2 / 2 / 1 / 2 / 1 / 4 / 1` | $1.562$ | **$2{,}40$** | $8.256$ | **$10{,}73$** | **$13{,}13$** | **20 Mbps** ($\times 2$ ISP) |
| **`BR4` (M&A)** | `3 / 4 / 2 / 4 / 2 / 5 / 1` | $2.868$ | **$4{,}40$** | $11.756$ | **$15{,}28$** | **$19{,}68$** | **30 Mbps** ($\times 2$ ISP) |
| **HQ (4 nhánh hiện tại)** | $\sum BW_{\text{VPN}} = 18{,}13\text{ Mbps}$, $\gamma = 0{,}7$, $+55\text{ Mbps}$ DMZ/INET/DCI | — | $12{,}69$ *(hệ số $\gamma$)* | — | — | **$88{,}00$** | **100 Mbps** ($\times 2$ ISP) |
| **HQ (Mở rộng 64 nhánh)** | $64 \times 4{,}53\text{ Mbps}$ (TB) $\times 0{,}7 + 55\text{ Mbps}$ | — | $203{,}04$ *(hệ số $\gamma$)* | — | — | **$335{,}46$** | Nâng cấp gói $\ge 400$–$500\text{ Mbps}$ theo lộ trình |

> **Nhận xét kỹ thuật quan trọng từ Bảng 1.4c:** Nhờ triển khai **Local DIA**, từ $78\%$ đến $82\%$ lưu lượng Internet không nhạy cảm (`GUEST` + Web văn phòng) được thoát trực tiếp tại chi nhánh (vượt xa mục tiêu $\ge 40\%$ của `R-REAL-03`), giúp tổng lưu lượng VPN tập trung về `EDGE1/2` cho 4 chi nhánh chỉ là **$18{,}13\text{ Mbps}$** thay vì gần **$87\text{ Mbps}$**. Đồng thời, với tốc độ WAN chi nhánh phổ biến ở mức **$20\text{ Mbps}$ (`ISP-A` hạng S/M) và $10$–$20\text{ Mbps}$ (`ISP-B` dự phòng)**, phân bổ `PM-WAN-QOS` dành $20\%$ ($4\text{ Mbps}$) cho `VoIP` và $35\%$ ($7\text{ Mbps}$) cho `POS+COLD` dư sức bảo vệ cả hai luồng cốt lõi trước áp lực tải nền của Camera/Guest — kết luận này sẽ được kiểm chứng định lượng trực tiếp trên `ns-3` ở Chương 4.

---

## 1.5. Phân tích Các Ràng buộc

Việc thiết kế mạng doanh nghiệp thực tế chịu sự chi phối của 4 nhóm ràng buộc bắt buộc:

**Bảng 1.5. Phân tích 4 nhóm ràng buộc và tác động lên quyết định thiết kế**

| Nhóm ràng buộc | Nội dung ràng buộc cụ thể | Tác động trực tiếp lên quyết định thiết kế |
| :--- | :--- | :--- |
| **1. Ngân sách (`CAPEX` / `OPEX`)** | Không được đầu tư đồng loạt cấu hình đắt đỏ (*Flagship*) cho các cửa hàng nhỏ; phải tận dụng tối đa phần cứng hiện có sau sáp nhập (`BR4`). | Phân tầng chi nhánh **L / M / S** (`BR1` 2R-2SW, `BR2` 2R-1SW, `BR3` 1R-1SW); dùng **Collapsed Core 2 lớp** tại HQ; giữ nguyên `1941` + `2950-24` tại `BR4` (**0 VNĐ** mua mới phần kế thừa); dùng Dual-ISP FTTH/DIA + GRE/IPsec thay cho Leased Line MPLS đắt đỏ. |
| **2. Pháp lý & Kiểm toán** | Tuân thủ **TT 02/2018/TT-BYT (GPP)**, **TT 36/2018/TT-BYT (GSP)**, **WHO TRS 961 Annex 9**, **PCI-DSS v4.0**. | Tách cứng `VLAN 10 (POS)`, `VLAN 31 (COLD)`, `VLAN 15 (DMZ)`, `VLAN 60 (GUEST)`; áp dụng ACL chặn ngang; đồng bộ thời gian NTPv4 + lưu log tập trung Syslog trên `HQ-SRV2` phục vụ thanh tra. |
| **3. Nhân sự IT tại chi nhánh** | Dược sĩ và thu ngân tại cửa hàng không có chuyên môn mạng; không thể bố trí kỹ sư IT túc trực tại từng điểm bán. | Chi nhánh vận hành tự động *plug-and-play* (DHCP Relay/Local DHCP, HSRP/OSPF tự động chuyển mạch trong $\le 10\text{ s}$); quản trị từ xa 100% qua `SSHv2` + `AAA TACACS+` từ NOC HQ; `Port-Security` dùng `violation restrict` tránh làm sập cổng khi nhân viên cắm nhầm dây. |
| **4. Kỹ thuật giả lập (`Packet Tracer 9.0.0`)** | Phiên bản Cisco Packet Tracer 9.0.0 có các giới hạn phần cứng và tập lệnh riêng so với IOS-XE thực tế (không có Stateful ZBFW trên `3650`, `2950-24` chỉ chạy `PVST`, giới hạn HSRP IPv6, không đo được tắc nghẽn Data Plane nhiều Mbps). | Dùng `ACL-DMZ-ISOLATE` stateless `src eq 80/443 -> dst gt 1023` thay `established`; khai báo `dot1q` trước `channel-group` trên `3650`; tắt Option 82 trong `DHCP Snooping`; tách riêng `ns-3` Digital Twin WAN để kiểm chứng định lượng Data Plane (QoS/AQM & TCP WAN). |

---

## 1.6. Bảng Tổng hợp & Mã hóa Yêu cầu Hệ thống (`R-*`)

Toàn bộ yêu cầu từ Mục 1.1 đến 1.5 được chuẩn hóa thành **25 mã yêu cầu định lượng** có cấu trúc `R-<NHÓM>-<STT>`. Bảng 1.6 dưới đây là bản tham chiếu gốc để mọi mục thiết kế ở Chương 2, Chương 3 và kịch bản kiểm thử ở Chương 4 dẫn chiếu ngược:

**Bảng 1.6. Bảng tổng hợp và mã hóa 25 Yêu cầu Hệ thống (`R-REAL` .. `R-MGMT`)**

| Mã Yêu cầu | Nhóm | Mô tả yêu cầu định lượng | Cơ chế đáp ứng (Chương 2 & 3) | Kịch bản kiểm chứng (Chương 4) |
| :--- | :--- | :--- | :--- | :--- |
| **`R-REAL-01`** | Thực tế | Tách biệt hoàn toàn 2 nhà mạng Internet công cộng (`AS 100`, `AS 200`) khỏi mạng nội bộ; không rò rỉ Private IP `10/8`, `192.168/16` ra bảng BGP Internet. | `ISP-A` & `ISP-B` peer **eBGP** (`192.0.2.0/30`); `EDGE1/2` (`AS 65001`) & `DR-R` (`AS 65002`) chỉ quảng bá Public PI `45.120.88.0/28`. | `T10` |
| **`R-REAL-02`** | Thực tế | Công bố Web `shop.pharma.vn` ra Internet tại `45.120.88.10`; người dùng nội bộ truy cập thẳng IP DMZ tránh *NAT Hairpinning*. | `VLAN 15 DMZ` (`10.10.15.10`), Static NAT trên `EDGE1/2`, **Split-Horizon DNS** giữa `INET-SRV` (`8.8.8.8`) và `HQ-SRV1` (`10.10.20.10`). | `T2`, `T10` |
| **`R-REAL-03`** | Thực tế | Thoát Internet cục bộ (*Local DIA*) cho Guest & Web văn phòng giảm tải $\ge 40\%$ VPN về HQ; tự động chuyển Central NAT khi đứt WAN chính. | PAT Overload trên `Gi0/0` Router chi nhánh (`ACL-NAT-DIA` loại trừ `gre` & `10/8`, `192.168.40/23`), fallback qua `EDGE2`. | `T1`, `T10` |
| **`R-REAL-04`** | Thực tế | Chuẩn hóa 9 phân vùng chi nhánh (`10, 30, 31, 80, 40, 50, 60, 70, 99`) đáp ứng GPP (`TT 02/2018`), GSP (`TT 36/2018`, `WHO TRS 961`) và `PCI-DSS v4.0`. | Triển khai đủ 9 VLAN trên `BR1..BR4`, tách 3 Switch Access theo nhóm rủi ro tại HQ (`ACC-SW1`, `ACC-SW2`, `SRV-SW`). | `T10`, `T12` |
| **`R-HA-01`** | Chịu lỗi | Không có điểm lỗi đơn (*Zero SPOF*) tại kết nối Internet biên: mọi site (`HQ`, `DR`, `BR1..BR4`) đấu nối đồng thời 2 ISP độc lập. | Dual-ISP underlay tách biệt, khóa tuyến tĩnh `/32` cho endpoint từng Tunnel tránh định tuyến bất đối xứng. | `T1`, `T2`, `T4` |
| **`R-HA-02`** | Chịu lỗi | Kiến trúc **Dual-Hub HQ + Hub 3 DR + Dual-DCI**: mất `EDGE1` chuyển thẳng sang `EDGE2` trong $\le 10\text{ s}$ (không *hairpin* qua DR); sập toàn bộ HQ chuyển sang `DR-R` & `DR-SRV`. | Hub 1 `EDGE1` (`cost 10`) $\rightarrow$ Hub 2 `EDGE2` (`cost 50`) $\rightarrow$ Hub 3 `DR-R` (`cost 200`), timer OSPF `hello 3s / dead 9s` ($\approx 9\text{ s}$); Dual-DCI `Tunnel10/20`; `default-information originate` 3 bậc (`10/50/150`). | `T1`, `T2`, `T7` |
| **`R-HA-03`** | Chịu lỗi | Dự phòng Gateway nội bộ & chuyển mạch tại HQ và Flagship `BR1`: tự động đảo quyền Active ngay khi đứt WAN/Uplink, chia tải & đồng bộ STP Root. | `CORE1/2` `LACP Po1` + HSRP (`115/100` track 2 uplink `Gi1/0/1-2`) đồng bộ `Rapid-PVST+` Root; `BR1` 2 Router HSRP (`105/100` track `Gi0/0`) + 2 Switch `LACP Po1`. | `T3`, `T4`, `T5` |
| **`R-HA-04`** | Chịu lỗi | Cấp phát IP (`DHCP`) liên tục không trùng IP khi mất HQ/đứt 1 WAN; quầy nhỏ bán hàng offline khi mất hoàn toàn 2 WAN. | **Split-Scope Dual DHCP** có Guard Band giữa `HQ-SRV1` & `DR-SRV` cho `BR1/2` (Dual `ip helper-address`); **8 pool Local DHCP** trên `BR3-R` & `BR4-GW`. | `T6`, `T7` |
| **`R-HA-05`** | Chịu lỗi | Độ sẵn sàng dịch vụ cốt lõi (`POS`, `COLD`, `ERP`) đạt $\ge 99{,}95\%$ (HQ, L) và $\ge 99{,}9\%$ (M, S). | Tổng hợp Dual-ISP, Dual-Hub, HSRP Track, `LACP`, `Rapid-PVST+`, nguồn dự phòng kép và máy chủ `DR-SRV` (`10.11.20.10`). | `T1..T7` |
| **`R-SCAL-01`** | Mở rộng | Quy hoạch IP chi nhánh hỗ trợ mở rộng mượt lên tối thiểu **64 chi nhánh** (`1.024 IP/chi nhánh`, đủ 9 VLAN) không phải đánh lại IP lõi. | Khối Supernet `10.100.0.0/16` cấp theo công thức `10.100.(4×(n-1)).0/22` ($n=1..64$), tự động hóa trên Excel. | Chương 2 + `T9` |
| **`R-SCAL-02`** | Mở rộng | Tách biệt định tuyến từng chi nhánh giữ gọn LSDB `Area 0` và triệt tiêu $100\%$ lỗi **Blackhole** và **Spoke-Transit**. | Mỗi chi nhánh 1 **OSPF Area độc lập** (`Area 10 + n`: `Area 11..14`), tóm tắt chính xác `/22` (`area <id> range ...`) trên `EDGE1/2`, `DR-R`. | `T9` |
| **`R-SCAL-03`** | Mở rộng | Kiến trúc HQ dạng khối mô-đun và phân hạng chi nhánh `L / M / S` chuẩn hóa giúp nhân bản nhanh. | HQ modular (`CORE1/2` dư cổng nối Switch mới); bộ template chuẩn `L / M / S` cho Chương 3 & 4. | `T3`, `T5` |
| **`R-INH-01`** | Kế thừa | Tích hợp thành công hạ tầng kho dược/lạnh cũ sau M&A tại `BR4` (`1941`, `2950-24` `PVST`, `192.168.40.0/23`, `RIPv2`) thông suốt 2 chiều với HQ/DR/Internet với **chi phí phần cứng mới = 0 VNĐ**. | Kết nối qua ranh giới L3 `VLAN 49` (`192.168.49.0/30`), **Mutual Redistribution** có lọc `ACL 49` giữa `RIPv2` và `OSPF Area 14`; cô lập `PVST` sau Router L3; `ACL-NAT-DIA` không NAT nội bộ `192.168.40/23 -> 10/8`. | `T8` |
| **`R-INH-02`** | Kế thừa | $100\%$ hạ tầng mới dùng chuẩn mở IEEE/IETF, không khóa chặt vào giao thức độc quyền hãng (`EIGRP`, `VTP`, `PAgP`). | Dùng `802.1Q`, `802.3ad/802.1AX LACP`, `802.1w Rapid-PVST+`, `OSPFv2/v3`, `eBGP`, `GRE/IPsec`. | Mục 4.2 |
| **`R-INH-03`** | Kế thừa | Sẵn sàng chuyển tiếp thế hệ IPv6 (**Dual-Stack IPv6**) tại trục lõi HQ không gián đoạn IPv4. | Triển khai `2001:DB8:10::/48` + `IPv6 OSPFv3 (Area 0)` trên `CORE1`, `CORE2` (`Vlan20, 40, 99`, `Lo0`), `HQ-SRV1` và `HQ-ADMIN-PC`. | `T11` |
| **`R-PERF-01`** | Hiệu năng | RTT ứng dụng ERP/POS qua WAN $< 100\text{ ms}$; VoIP có độ trễ 1 chiều $\le 150\text{ ms}$, Jitter $\le 30\text{ ms}$, Loss $< 1\%$. | Collapsed Core 2 lớp giảm hop; Local DIA giảm nghẽn VPN; QoS `PM-WAN-QOS` + đề xuất `FQ-CoDel` & `TCP BBR`. | `T1`, `T2`, `T10` + `ns-3` (Mục 4.3.2) |
| **`R-PERF-02`** | Hiệu năng | Bảo đảm băng thông tối thiểu trên cổng WAN cho VoIP (`LLQ 20%`) và POS/COLD (`35%`) khi Camera/Guest tải cao bão hòa. | Áp dụng `PM-WAN-QOS` với `ACL-QOS-POS-COLD` thu hẹp chính xác 6 dòng (`10.10.20.10/11`, `10.11.20.10`) trên toàn bộ 9 Router `2911`. | Mục 4.2 + `ns-3` (Kịch bản 1) |
| **`R-PERF-03`** | Hiệu năng | Ngăn phân mảnh gói tin (*IP Fragmentation*) qua đường hầm GRE over IPsec trên WAN. | Chuẩn hóa `ip mtu 1400` và `ip tcp adjust-mss 1360` trên toàn bộ giao diện Tunnel DCI và Branch VPN. | `T1`, `T2`, `T7` + `ns-3` (Kịch bản 2) |
| **`R-SEC-01`** | Bảo mật | Cô lập hoàn toàn vùng nhạy cảm/không tin cậy: Guest (`60`) cấm vào `10/8`, `172.16/12`, `192.168/16`; `POS` & `COLD` cấm Internet; `DMZ` cấm khởi tạo phiên vào LAN. | 4 bộ Extended ACL (`ACL-GUEST-ISOLATE`, `ACL-POS-ISOLATE`, `ACL-COLD-ISOLATE`, `ACL-DMZ-ISOLATE` kèm mở HSRP `224.0.0.2:1985`). | `T10` |
| **`R-SEC-02`** | Bảo mật | Mã hóa $100\%$ lưu lượng liên chi nhánh và đồng bộ HQ $\leftrightarrow$ DR trên môi trường Internet công cộng. | **GRE over IPsec** (IKEv1 pre-share, `AES-256`, `SHA`, `DH Group 5`, `esp-aes 256 esp-sha-hmac`) trên toàn bộ Tunnel. | `T1`, `T2`, `T7` |
| **`R-SEC-03`** | Bảo mật | Bảo vệ tầng Access L2 chống Rogue DHCP, ARP Spoofing, switch lậu gây loop STP mà không đánh sập nhầm cổng bán hàng. | `ip dhcp snooping` (`no option 82`, tin cậy `SRV-SW Fa0/1`), `DAI`, `port-security max 2 violation restrict`, `portfast + bpduguard`. | `T12` |
| **`R-SEC-04`** | Bảo mật | Tắt hoàn toàn Telnet; chỉ cho phép quản trị qua `SSHv2` từ các subnet IT/MGMT được cấp phép. | Bật RSA 1024-bit + `ip ssh version 2` + `transport input ssh` + `ACL-MGMT-VTY` trên toàn bộ 22 thiết bị doanh nghiệp. | `T12` |
| **`R-MGMT-01`** | Quản trị | Xác thực & phân quyền quản trị viên tập trung tại `HQ-SRV2` (`10.10.20.11`), vẫn đăng nhập được khi mất kết nối HQ. | `AAA TACACS+` (phủ đủ IP Loopback, Tunnel & MGMT của thiết bị mạng) kết hợp `group tacacs+ local` fallback trên 12 thiết bị L3. | `T12` |
| **`R-MGMT-02`** | Quản trị | Đồng bộ thời gian, thu thập nhật ký sự cố và giám sát tập trung phục vụ thanh tra GSP/PCI và xử lý sự cố. | `NTPv4` + `Syslog` về `10.10.20.11` trên 21/22 thiết bị doanh nghiệp (trừ `2950-24`), `SNMP` trên toàn hệ thống. | `T12` |
| **`R-MGMT-03`** | Quản trị | Chuẩn hóa đặt tên, cấp phát IP và triển khai cấu hình cho chi nhánh mới trong $< 1\text{ giờ}$ (trên bộ template chuẩn). | Bảng công thức tự động `Chi nhánh-LAN` & `WAN & Overlay VPN` (Excel), bộ template `configs_v2` & SOP 5 bước. | Mục 4.4 |

---

# CHƯƠNG 2. THIẾT KẾ MỨC LOGIC

Chương 2 chuyển hóa trực tiếp **25 mã yêu cầu định lượng (`R-*`)** từ Chương 1 thành kiến trúc logic hoàn chỉnh gồm topology liên vùng, phân lớp thiết kế tại từng địa điểm, quy hoạch VLAN/IPv4/IPv6, thiết kế WAN/VPN/NAT, định tuyến đa vùng – chuyển mạch, dự phòng 5 lớp, bảo mật chiều sâu – QoS và dịch vụ hạ tầng tập trung. Tại cuối mỗi tiểu mục (`2.1`–`2.8`), báo cáo dẫn chiếu tường minh các mã yêu cầu `R-*` mà quyết định thiết kế đó thỏa mãn.

---

## 2.1. Kiến trúc Topo Tổng thể & Kết nối Liên vùng

Hệ thống mạng doanh nghiệp được tổ chức thành **7 phân vùng kiến trúc độc lập**, tách biệt rõ hạ tầng nhà mạng công cộng với mạng lõi và chi nhánh doanh nghiệp:
1. **Phân vùng Internet & Hai nhà mạng độc lập (`ISP-A AS 100`, `ISP-B AS 200`, `INET-SRV`):** Mô phỏng hai nhà cung cấp dịch vụ Internet độc lập trao đổi tuyến công cộng qua **eBGP Peering** (`192.0.2.0/30`), hoàn toàn tách rời khỏi mặt phẳng định tuyến OSPF nội bộ của doanh nghiệp. Máy chủ `INET-SRV` (`8.8.8.8/24`) cung cấp dịch vụ Public DNS và HTTP để kiểm chứng thực tế kết nối Internet và cổng thương mại điện tử.
2. **Trụ sở chính `HQ` (`AS 65001`):** Đóng vai trò trung tâm xử lý dữ liệu ERP (`HQ-SRV1`), quản trị tập trung FCAPS (`HQ-SRV2`), vùng đệm dịch vụ công cộng (`VLAN 15 DMZ` — `DMZ-WEB`), và cụm biên WAN kép **`EDGE1` (Hub 1)** – **`EDGE2` (Hub 2)**.
3. **Trung tâm Dự phòng Thảm họa `DR` (`AS 65002`):** Đấu nối kép cả `ISP-A` và `ISP-B` qua Router `DR-R`, vận hành **Dual-DCI (`Tunnel10/20`)** đồng bộ dữ liệu với HQ và đóng vai trò **Hub 3 VPN** tiếp quản toàn bộ chi nhánh qua máy chủ bản sao `DR-SRV` (`10.11.20.10`) khi HQ gặp sự cố nghiêm trọng.
4. **Bốn chi nhánh đại diện 4 phân hạng chuẩn và kế thừa (`BR1..BR4`):**
   - `BR1` (**Flagship L**, `Area 11`): Chi nhánh lớn chịu lỗi kép vòng chữ U (`BR1-R1/R2` + `BR1-SW1/SW2`).
   - `BR2` (**Chuẩn M**, `Area 12`): Chi nhánh vừa tối ưu hóa chuyển mạch (`BR2-R1/R2` + `BR2-SW`).
   - `BR3` (**Nhỏ S**, `Area 13`): Điểm bán tối ưu chi phí (`BR3-R` Dual-WAN + `BR3-SW`), bán hàng offline bằng Local DHCP.
   - `BR4` (**Kế thừa M&A**, `Area 14` $\leftrightarrow$ `RIPv2`): Kết hợp quầy bán lẻ mới (`BR4-GW`, `BR4-SW`) với kho dược cũ sáp nhập (`BR4-LEG-R`, `BR4-LEG-SW`).

**Lý do lựa chọn kiến trúc Hub-and-Spoke Phân cấp Đa Hub (Dual-Hub HQ + Hub 3 DR + Dual-DCI):**
- *So với Full-Mesh:* Khi chuỗi mở rộng lên $N = 64$ chi nhánh, mô hình Full-Mesh đòi hỏi duy trì $\frac{N(N-1)}{2} = \frac{64 \times 63}{2} = 2.016$ đường hầm IPsec, làm bùng nổ cấu hình, khóa bảo mật IKE và bộ nhớ định tuyến trên Router cửa hàng nhỏ. Mô hình Hub-and-Spoke chỉ cần $3N$ đường hầm định tuyến tập trung ($3$ tunnel/chi nhánh), hoàn toàn tuyến tính $O(N)$, đồng thời phù hợp bản chất lưu lượng chuỗi nhà thuốc (90% luồng nghiệp vụ POS/ERP/GSP tập trung về `HQ-SRV1/2` và `DR-SRV`).
- *Khắc phục triệt để nhược điểm Single-Hub của bản `v1`:* Ở bản tham khảo sơ khai `v1`, HQ chỉ đặt 1 Hub (`EDGE1`) và đẩy toàn bộ dự phòng sang `DR-R` (1 cổng ISP-B), gây hiện tượng **hairpinning** đi vòng qua DR mỗi khi `EDGE1` bảo trì hoặc đứt cáp. Trong kiến trúc `v2`, **`EDGE2` được nâng cấp thành Hub 2 ngay tại HQ** (`Tunnel201..204`, `cost 50`), kết hợp nâng cấp `DR-R` lên Dual-ISP (`ISP-A` + `ISP-B`) và **Dual-DCI (`Tunnel10/20`)**, bảo đảm mất `EDGE1` lưu lượng chuyển thẳng sang `EDGE2` trong nội bộ HQ mà không đi vòng qua DR.

```mermaid
flowchart TD
    INET["INET-SRV 8.8.8.8/24\nPublic DNS + HTTP"] ---|"Gi1/0/8"| ISPA["ISP-A AS 100\n203.0.113.0/24"]
    ISPA ---|"Gi1/0/7 eBGP 192.0.2.0/30"| ISPB["ISP-B AS 200\n198.51.100.0/24"]

    ISPA ---|"203.0.113.0/30"| EDGE1["HQ EDGE1 Hub 1\nAS 65001 | Cost 10"]
    ISPB ---|"198.51.100.0/30"| EDGE2["HQ EDGE2 Hub 2\nAS 65001 | Cost 50"]
    EDGE1 ---|"10.254.0.0/30 & .4/30"| CORE1["CORE1 & CORE2\nCollapsed Core LACP Po1"]
    EDGE2 ---|"10.254.0.8/30 & .12/30"| CORE1

    CORE1 ---|"VLAN 15,20,30..99"| HQZ["HQ Access & Servers\nACC-SW1, ACC-SW2, SRV-SW\nHQ-SRV1, HQ-SRV2, DMZ-WEB"]

    ISPA ---|"203.0.113.20/30"| DRR["DR-R Hub 3\nAS 65002 | Cost 200"]
    ISPB ---|"198.51.100.4/30"| DRR
    DRR ---|"VLAN 20,99"| DRS["DR-SW & DR-SRV\n10.11.20.10"]

    EDGE1 -.->|"DCI Tunnel10 Cost 20"| DRR
    EDGE2 -.->|"DCI Tunnel20 Cost 25"| DRR

    ISPA ---|"Underlay ISP-A"| BR1["BR1 Flagship L\nArea 11 | 10.100.0.0/22"]
    ISPB ---|"Underlay ISP-B"| BR1
    ISPA ---|"Underlay ISP-A"| BR2["BR2 Chuan M\nArea 12 | 10.100.4.0/22"]
    ISPB ---|"Underlay ISP-B"| BR2
    ISPA ---|"Underlay ISP-A"| BR3["BR3 Nho S\nArea 13 | 10.100.8.0/22"]
    ISPB ---|"Underlay ISP-B"| BR3
    ISPA ---|"Underlay ISP-A"| BR4["BR4 Ke thua M&A\nArea 14 | 10.100.12.0/22"]
    ISPB ---|"Underlay ISP-B"| BR4
    BR4 <-->|"VLAN 49 RIPv2"| BR4L["BR4 Legacy Warehouse\n192.168.40.0/23"]
```

*Hình 2.1. Sơ đồ topo logic tổng thể 7 phân vùng (Underlay Dual-ISP + Overlay Dual-Hub HQ + Hub 3 DR + Dual-DCI).*

> **Truy vết yêu cầu:** Quyết định thiết kế kiến trúc topo 7 phân vùng và Dual-Hub + DR Hub đáp ứng trực tiếp các mã yêu cầu **`R-REAL-01`**, **`R-HA-01`**, **`R-HA-02`**, và **`R-SCAL-03`**.

---

## 2.2. Mô hình Phân lớp Từng Site & Giải trình Lớp Core

### 2.2.1. Trụ sở chính HQ: Mô hình Modular & Collapsed Core 2 lớp

Dựa theo khung kiến trúc **Cisco Enterprise Composite Network Model (ECNM)** và **Campus LAN Collapsed Core CVD**, Trụ sở chính HQ tách biệt thành các khối mô-đun chức năng:
- **WAN Edge (`EDGE1`, `EDGE2` — `2911`):** Thực hiện định tuyến biên eBGP, kết thúc đường hầm GRE/IPsec, Static NAT cho DMZ, PAT Internet cho HQ và thực thi chính sách QoS `PM-WAN-QOS`.
- **Collapsed Core (`CORE1`, `CORE2` — `3650-24PS`):** Hợp nhất chức năng của lớp Distribution và Core trên cặp Switch đa lớp ghép **`LACP Port-Channel 1` (`Gi1/0/23-24`)** nhằm loại bỏ 1 tầng trễ chuyển mạch và tối ưu CAPEX so với mô hình 3 lớp tách rời (vốn chỉ cần thiết khi số lượng Access Switch lên tới hàng chục tủ rack).
- **Access & Server Farm phân tách theo vùng rủi ro (`2960-24TT`):** Thay vì dồn chung toàn bộ thiết bị HQ vào 1 Access Switch như bản `v1`, bản `v2` tách thành **3 Switch Access chuyên biệt** đều đấu nối kép (`Gi0/1 -> CORE1`, `Gi0/2 -> CORE2`):
  - `ACC-SW1` (`Gi1/0/3`): Phục vụ người dùng tin cậy và thoại (`VLAN 40 OFFICE`, `VLAN 50 VOIP`).
  - `ACC-SW2` (`Gi1/0/4`): Cô lập thiết bị nhúng/rủi ro cao/khách (`VLAN 30 IOT`, `VLAN 70 CAM`, `VLAN 60 GUEST`).
  - `SRV-SW` (`Gi1/0/5`): Tách riêng khu máy chủ lõi (`VLAN 20 SERVER`: `HQ-SRV1`, `HQ-SRV2`) và vùng đệm (`VLAN 15 DMZ`: `DMZ-WEB`).

### 2.2.2. Giải trình kỹ thuật 3 nguyên tắc vàng tại lớp Core (`CORE1`, `CORE2`)

Theo phương pháp luận thiết kế mạng chuẩn mực (*TS. Bùi Trọng Tùng*), lớp Core cần tuân thủ 3 nguyên tắc cốt lõi: *(1) Không đặt ACL/lọc nặng ở Core; (2) Không cắm trực tiếp máy trạm/server vào Core; (3) Không dùng Router ở lớp Access*. Vì trên cấu hình thực tế của `CORE1` và `CORE2` có gắn 2 danh sách kiểm soát truy cập (`ACL-DMZ-ISOLATE` trên `Vlan15` và `ACL-GUEST-ISOLATE` trên `Vlan60`), báo cáo giải trình rõ ràng tính tuân thủ chuẩn kỹ thuật như sau:

1. **Hợp nhất Distribution–Core (Collapsed Core) đặt SVI tại `CORE1/2`:** Khi dùng mô hình 2 lớp theo *Cisco Campus LAN CVD*, các giao diện định tuyến liên VLAN (**SVI**) và cổng HSRP mặc định nằm trên cặp Switch Collapsed Core (`CORE1/2`) thay vì đẩy lên Router biên (vốn gây nghẽn *Router-on-a-Stick*).
2. **Không đặt bất kỳ ACL nào trên 6 VLAN nội bộ tin cậy tại Core:** Toàn bộ 6 SVI nghiệp vụ nội bộ trên `CORE1` và `CORE2` — gồm **`Vlan20 (SERVER)`, `Vlan30 (IOT)`, `Vlan40 (OFFICE)`, `Vlan50 (VOIP)`, `Vlan70 (CAM)`, và `Vlan99 (MGMT)` — hoàn toàn KHÔNG gắn ACL**. Mọi lưu lượng nội bộ đi qua Core được chuyển mạch/định tuyến thuần phần cứng **ASIC L3 (`CEF` / `TCAM`)** ở tốc độ đường dây (*wire-speed*).
3. **Phân biệt "Lọc nặng (Stateful Inspection/DPI)" với "ACL biên tĩnh gọn nhẹ trên TCAM":** Trên `CORE1/2`, chỉ đặt **2 ACL tĩnh cực gọn** (`13` dòng ACE cho `ACL-DMZ-ISOLATE` trên `Vlan15` và `12` dòng ACE cho `ACL-GUEST-ISOLATE` trên `Vlan60`) để cô lập hai vùng rủi ro cao ngay tại ranh giới SVI đầu tiên. Cơ chế tra cứu ACL tĩnh trên Switch Catalyst L3 thực thi trong bộ nhớ **TCAM** phần cứng (độ trễ không đổi, không tiêu tốn CPU như kiểm tra trạng thái DPI/ZBFW). Toàn bộ các ACL phân vùng chi nhánh (`ACL-POS-ISOLATE`, `ACL-COLD-ISOLATE`, `ACL-GUEST-ISOLATE`) đều được đặt tại **Router chi nhánh (`BR1..BR4`)**. Đồng thời, báo cáo ghi nhận khuyến nghị thực tế: khi nâng cấp lên quy mô Production lớn hơn, vùng `DMZ` sẽ tách qua **Firewall/NGFW biên độc lập** theo chuẩn **NIST SP 800-41 Rev. 1**.
4. **Tuân thủ tuyệt đối 2 nguyên tắc còn lại:**
   - *Không nối đầu cuối vào Core:* Toàn bộ Server và máy trạm HQ chỉ đấu vào `SRV-SW`, `ACC-SW1`, `ACC-SW2`; các cổng `Gi1/0/3..5` của `CORE1/2` chỉ làm trunk xuống Switch Access.
   - *Không dùng Router ở lớp Access:* Tại phân khu kế thừa `BR4`, thiết bị `BR4-LEG-R` (`1941`) đứng **trên** `BR4-LEG-SW` (`2950-24`) để làm Gateway/Distribution L3 cho 2 VLAN kho cũ (`40`, `41`), không phải thiết bị lớp Access.

### 2.2.3. Phân lớp tại DR và 4 mô hình Chi nhánh (`BR1`..`BR4`)

- **Site `DR`:** Gồm `DR-R` (Router-on-a-Stick Dual-ISP `2911`) nối trunk `Gi0/2` xuống `DR-SW` (`2960-24TT`) phục vụ `DR-SRV`.
- **Chi nhánh chuẩn theo *Cisco Unified Branch Archetypes* (`S / M / L`) và *Brownfield M&A*:**
  - **`BR1` (Hạng L — Flagship):** Kiến trúc vòng chữ U chịu lỗi kép hoàn hảo gồm 2 Router (`BR1-R1`, `BR1-R2`) chạy HSRP Track WAN và 2 Access Switch (`BR1-SW1`, `BR1-SW2`) ghép **`LACP Po1`** (`Fa0/23-24`). Mất 1 Router, 1 dây WAN, 1 dây Po1 hoặc 1 Switch vẫn duy trì vận hành.
  - **`BR2` (Hạng M — Tiêu chuẩn):** Gồm 2 Router (`BR2-R1`, `BR2-R2`) chạy HSRP Track WAN nối chung xuống 1 Switch (`BR2-SW` `Gi0/1-2`), bảo toàn dự phòng Gateway/WAN ở mức chi phí Switch hợp lý.
  - **`BR3` (Hạng S — Tối ưu CAPEX):** Rút gọn còn 1 Router Dual-WAN (`BR3-R`) + 1 Switch (`BR3-SW`), bổ sung **Local DHCP Server** và **Local DIA** để tự chủ tài chính cho cửa hàng nhỏ.
  - **`BR4` (Hạng Kế thừa M&A):** Khu quầy bán lẻ mới sử dụng `BR4-GW` + `BR4-SW` (tương đương hạng S), bắc cầu L2 qua cổng riêng `Gi0/2 (VLAN 49)` xuống cổng WAN `Gi0/0` của Router cũ `BR4-LEG-R` (`1941`) và Switch cũ `BR4-LEG-SW` (`2950-24`).

```mermaid
flowchart TB
    subgraph HQ["HQ Collapsed Core 2-Tier"]
        E["EDGE1 / EDGE2 2911\nWAN Edge + BGP + IPsec"] --- C["CORE1 & CORE2 3650\nLACP Po1 + HSRP + SVI"]
        C --- A1["ACC-SW1\nOffice, VoIP"]
        C --- A2["ACC-SW2\nIoT, Cam, Guest"]
        C --- SV["SRV-SW\nServer, DMZ"]
    end

    subgraph L["BR1 Flagship L"]
        L_R1["BR1-R1 + BR1-R2\nHSRP Track"] --- L_SW["BR1-SW1 <--> BR1-SW2\nLACP Po1"]
    end

    subgraph M["BR2 Chuan M"]
        M_R["BR2-R1 + BR2-R2\nHSRP Track"] --- M_SW["BR2-SW"]
    end

    subgraph S["BR3 Nho S"]
        S_R["BR3-R Dual-WAN\nLocal DHCP + DIA"] --- S_SW["BR3-SW"]
    end

    subgraph MA["BR4 Ke thua M&A"]
        B4_GW["BR4-GW Dual-WAN\nASBR OSPF<->RIP"] --- B4_SW["BR4-SW\nVLAN 10..99 & 49"]
        B4_SW ---|"VLAN 49 L3 Transit"| B4_LR["BR4-LEG-R 1941\nRIPv2 RoAS"]
        B4_LR --- B4_LSW["BR4-LEG-SW 2950\n802.1D PVST"]
    end
```

*Hình 2.2. So sánh mô hình phân lớp tại HQ (Collapsed Core) và 4 cấu trúc chi nhánh `BR1..BR4`.*

> **Truy vết yêu cầu:** Mô hình phân lớp tại HQ, DR và 4 phân hạng chi nhánh thỏa mãn các mã yêu cầu **`R-HA-03`**, **`R-SCAL-03`**, và **`R-INH-01`**.

---

## 2.3. Quy hoạch VLAN, Địa chỉ IPv4 VLSM & Dual-Stack IPv6

### 2.3.1. Công thức quy hoạch Supernet `/22` mở rộng 64 chi nhánh

Toàn bộ không gian địa chỉ LAN của hệ thống chi nhánh được cấp phát từ khối gốc **`10.100.0.0/16`**. Để hỗ trợ mở rộng mượt lên tối đa **64 chi nhánh** (mỗi chi nhánh đủ 9 phân vùng VLAN) mà không gây phân mảnh bảng định tuyến hoặc phải đánh lại IP khi tăng trưởng, mỗi chi nhánh thứ $n$ ($n \in \{1, 2, \dots, 64\}$) được cấp cố định một khối **Supernet `/22`** ($4$ khối `/24` liên tiếp) theo công thức:

$$\text{Subnet\_Base}(n) = \text{10.100.} \big(4 \times (n - 1)\big) \text{.0/22}, \qquad n \in \{1, 2, \dots, 64\}$$

Giới hạn mở rộng tối đa trên octet thứ 3 của khối `/16` ($256$ giá trị):

$$N_{\max} = \frac{256}{4} = 64 \text{ chi nhánh (mỗi nhánh } 2^{10} - 2 = 1.022 \text{ IP trước khi chia VLSM)}$$

Số địa chỉ host khả dụng cho từng subnet có độ dài tiền tố $p$ được tính theo công thức:

$$H(p) = 2^{32 - p} - 2$$

Cụ thể: `/25` cho $126$ host (Guest Wi-Fi), `/26` cho $62$ host (POS, IoT, Office, VoIP, Camera), `/27` cho $30$ host (Kho lạnh GSP, Kiosk, MGMT), và `/30` cho $2$ host (liên kết điểm-điểm P2P).

**Quy ước đánh địa chỉ tĩnh nhất quán trên toàn hệ thống:**
- **`.1`** (hoặc `+1` so với Network Address của từng VLAN): **Gateway / Địa chỉ ảo HSRP VIP**.
- **`.2`** (`+2`): Router/Core thứ nhất (`CORE1`, `R1`).
- **`.3`** (`+3`): Router/Core thứ hai (`CORE2`, `R2`).
- **`.4` / `.5`** (`+4` / `+5` trên `VLAN 99 MGMT`): Access Switch chi nhánh (`SW1`, `SW2`); tại HQ dùng `.11`, `.12`, `.13` cho `ACC-SW1`, `ACC-SW2`, `SRV-SW`.
- Mọi pool DHCP đều cấu hình loại trừ 10 địa chỉ đầu tiên (`+1` đến `+10` thông qua `excluded-address`) để bảo vệ Gateway và thiết bị hạ tầng.

### 2.3.2. Bảng quy hoạch VLAN chuẩn và Bảng địa chỉ chi tiết toàn hệ thống

**Bảng 2.1. Quy hoạch 9 VLAN chuẩn chi nhánh + các VLAN chuyên biệt HQ/DR/Legacy**

| VLAN ID | Tên VLAN | Chức năng & Cơ sở phân tách | Offset Octet 3 (trong `/22`) | Offset Octet 4 | Prefix chi nhánh | Subnet Mask | Số Host khả dụng | Subnet tại HQ / DR | IPv6 Dual-Stack HQ |
| :---: | :--- | :--- | :---: | :---: | :---: | :--- | :---: | :--- | :--- |
| **10** | `POS` | Quầy bán hàng, liên thông GPP / PCI | $+0$ | $.0$ | `/26` | `255.255.255.192` | $62$ | `—` | `—` |
| **30** | `IOT` | Cảm biến môi trường & IoT chung | $+0$ | $.64$ | `/26` | `255.255.255.192` | $62$ | `10.10.30.0/24` | `—` |
| **31** | `COLD` | Cảm biến kho lạnh `2–8°C` (GSP) | $+0$ | $.128$ | `/27` | `255.255.255.224` | $30$ | `—` | `—` |
| **80** | `KIOSK` | Kiosk tra cứu y tế công cộng | $+0$ | $.160$ | `/27` | `255.255.255.224` | $30$ | `—` | `—` |
| **40** | `OFFICE` | PC Dược sĩ trưởng, Admin, Kế toán | $+1$ | $.0$ | `/26` | `255.255.255.192` | $62$ | `10.10.40.0/24` | `2001:DB8:10:40::/64` |
| **50** | `VOIP` | Điện thoại IP tư vấn (`LLQ 20%`) | $+1$ | $.64$ | `/26` | `255.255.255.192` | $62$ | `10.10.50.0/24` | `—` |
| **60** | `GUEST` | Wi-Fi khách hàng (`Local DIA`) | $+1$ | $.128$ | `/25` | `255.255.255.128` | $126$ | `10.10.60.0/24` | `—` |
| **70** | `CAM` | Camera giám sát & NVR | $+2$ | $.0$ | `/26` | `255.255.255.192` | $62$ | `10.10.70.0/24` | `—` |
| **99** | `MGMT` | Quản trị thiết bị (`SSHv2/TACACS/OSPF`) | $+3$ | $.0$ | `/27` | `255.255.255.224` | $30$ | `10.10.99.0/24` / `10.11.99.0/24` | `2001:DB8:10:99::/64` |
| **15** | `DMZ` | Web `shop.pharma.vn` (chỉ có tại HQ) | `—` | `—` | `—` | `255.255.255.0` | $254$ | `10.10.15.0/24` (NAT `45.120.88.10`) | `—` |
| **20** | `SERVER` | Máy chủ lõi ERP, DNS, DHCP, AAA, NTP | `—` | `—` | `—` | `255.255.255.0` | $254$ | `10.10.20.0/24` (HQ) / `10.11.20.0/24` (DR) | `2001:DB8:10:20::/64` |
| **49** | `LEG_TR` | Transit P2P `BR4-GW <-> BR4-LEG-R` | `—` | `—` | `—` | `255.255.255.252` | $2$ | `192.168.49.0/30` (chỉ tại `BR4`) | `—` |
| **40/41** | `LEG_WH/CLD` | Kho dược & Kho lạnh cũ kế thừa `BR4` | `—` | `—` | `—` | `255.255.255.0` | $254\times 2$ | `192.168.40.0/24` & `.41.0/24` (`BR4`) | `—` |

**Bảng 2.2. Bảng quy hoạch địa chỉ cụ thể cho `HQ`, `DR`, `BR1..BR4`, `BR4 Legacy` và mẫu mở rộng `BR5..BR8`**

| Site / Thành phần | Chỉ số $n$ | Khối tổng hợp | Chi tiết Subnet / Loopback / P2P |
| :--- | :---: | :--- | :--- |
| **HQ LAN & DMZ** | `—` | `10.10.0.0/16` + Public PI `45.120.88.0/28` | `VLAN 15`: `.15.0/24` (`DMZ-WEB .10` <-> `45.120.88.10`); `VLAN 20`: `.20.0/24` (`HQ-SRV1 .10`, `HQ-SRV2 .11`); `VLAN 30/40/50/60/70/99`: `10.10.{30,40,50,60,70,99}.0/24` (`HQ-ADMIN-PC .40.100`) |
| **HQ Edge–Core P2P & Loopback** | `—` | `10.254.0.0/28` & `10.255.0.0/24` | `EDGE1-CORE1`: `.0.0/30`; `EDGE1-CORE2`: `.0.4/30`; `EDGE2-CORE1`: `.0.8/30`; `EDGE2-CORE2`: `.0.12/30`; Loopback: `EDGE1` `.0.1`, `EDGE2` `.0.2`, `CORE1` `.0.11`, `CORE2` `.0.12` |
| **HQ IPv6 Dual-Stack** | `—` | `2001:DB8:10::/48` | `Vlan20`: `::20::/64` (`CORE1 ::2`, `CORE2 ::3`, `HQ-SRV1 ::10`); `Vlan40`: `::40::/64` (`HQ-ADMIN-PC ::100`); `Vlan99`: `::99::/64`; `Lo0`: `::255::11/128`, `::255::12/128` |
| **DR (`AS 65002`)** | `—` | `10.11.0.0/16` | `VLAN 20`: `10.11.20.0/24` (`DR-R .1`, `DR-SRV .10`); `VLAN 99`: `10.11.99.0/24` (`DR-SW .11`); `Lo0 DR-R`: `10.255.0.21/32` |
| **`BR1` (L — Area 11)** | `1` | `10.100.0.0/22` | `POS .0.0/26`, `IOT .0.64/26`, `COLD .0.128/27`, `KIOSK .0.160/27`, `OFF .1.0/26`, `VOIP .1.64/26`, `GUEST .1.128/25`, `CAM .2.0/26`, `MGMT .3.0/27`; `Lo0`: `10.255.1.1/32`, `.2/32` |
| **`BR2` (M — Area 12)** | `2` | `10.100.4.0/22` | `POS .4.0/26`, `IOT .4.64/26`, `COLD .4.128/27`, `KIOSK .4.160/27`, `OFF .5.0/26`, `VOIP .5.64/26`, `GUEST .5.128/25`, `CAM .6.0/26`, `MGMT .7.0/27`; `Lo0`: `10.255.2.1/32`, `.2/32` |
| **`BR3` (S — Area 13)** | `3` | `10.100.8.0/22` | `POS .8.0/26`, `IOT .8.64/26`, `COLD .8.128/27`, `KIOSK .8.160/27`, `OFF .9.0/26`, `VOIP .9.64/26`, `GUEST .9.128/25`, `CAM .10.0/26`, `MGMT .11.0/27`; `Lo0`: `10.255.3.1/32` |
| **`BR4` Mới (Area 14)** | `4` | `10.100.12.0/22` | `POS .12.0/26`, `IOT .12.64/26`, `COLD .12.128/27`, `KIOSK .12.160/27`, `OFF .13.0/26`, `VOIP .13.64/26`, `GUEST .13.128/25`, `CAM .14.0/26`, `MGMT .15.0/27`; `Lo0`: `10.255.4.1/32` |
| **`BR4` Kế thừa (`RIPv2`)** | `—` | `192.168.40.0/23` + Transit | `VLAN 49`: `192.168.49.0/30` (`BR4-GW .1`, `BR4-LEG-R .2`); `VLAN 40`: `192.168.40.0/24` (`SW .10`, `PC1 .50`); `VLAN 41`: `192.168.41.0/24` (`COLD1 .50`); `Lo0`: `10.255.4.2/32` |
| **`BR5`..`BR8` (Mở rộng)** | `5..8` | `10.100.{16,20,24,28}.0/22` | `BR5` (`Area 15`): `10.100.16.0/22`..`10.100.19.0/27`; `BR6` (`Area 16`): `10.100.20.0/22`; `BR7` (`Area 17`): `10.100.24.0/22`; `BR8` (`Area 18`): `10.100.28.0/22` |

> **Truy vết yêu cầu:** Quy hoạch địa chỉ IPv4 VLSM mở rộng 64 chi nhánh, dải Public PI, phân khu kế thừa và Dual-Stack IPv6 đáp ứng trực tiếp các mã yêu cầu **`R-REAL-01`**, **`R-REAL-04`**, **`R-SCAL-01`**, **`R-INH-01`**, và **`R-INH-03`**.

---

## 2.4. Thiết kế Kết nối WAN, Overlay VPN & Internet

### 2.4.1. So sánh và lựa chọn công nghệ kết nối WAN

**Bảng 2.3. So sánh các phương án kết nối WAN cho chuỗi nhà thuốc**

| Tiêu chí đánh giá | Kênh thuê riêng MPLS / Leased Line | **GRE over IPsec trên Dual-ISP (Phương án chọn)** | SD-WAN thương mại (Overlay Controller) |
| :--- | :--- | :--- | :--- |
| **Chi phí hàng tháng (OPEX)** | Rất cao (tính theo cự ly địa lý & SLA nhà mạng, tốn kém khi lên 64 chi nhánh) | **Thấp – Trung bình** (tận dụng đường FTTH/DIA doanh nghiệp từ 2 ISP phổ thông) | Cao (phải trả thêm bản quyền Controller/License định kỳ hàng năm cho từng node) |
| **Tính sẵn sàng & Độc lập ISP** | Phụ thuộc hạ tầng một nhà mạng cung cấp MPLS | **Cao** (kết hợp 2 nhà mạng độc lập `ISP-A` & `ISP-B`, tự động chuyển mạch theo OSPF) | **Rất cao** (tự động điều hướng theo độ trễ/mất gói thời gian thực) |
| **Bảo mật dữ liệu liên site** | Tin cậy lớp truyền dẫn MPLS nhưng mặc định không mã hóa đầu-cuối | **Rất cao** (mã hóa toàn bộ bằng IPsec `AES-256 / SHA / DH Group 5`) | Rất cao (IPsec tự động xoay khóa) |
| **Hỗ trợ mô phỏng Packet Tracer 9.0.0** | Không có MPLS PE/CE thực tế trong PT | **Hỗ trợ 100% chuẩn xác** trên Router `2911 (securityk9)` | Không hỗ trợ Cisco Catalyst SD-WAN vManage trong PT |
| **Định hướng phát triển** | Ít linh hoạt khi mở rộng nhanh | **Tối ưu hiện tại**; tạo nền tảng Underlay sẵn sàng nâng cấp lên SD-WAN ở giai đoạn sau | Mục tiêu lộ trình dài hạn (kiểm chứng sơ bộ qua `ns-3` ở Chương 4) |

Từ Bảng 2.3, kiến trúc **`v2` lựa chọn GRE over IPsec trên nền Dual-ISP**. Lý do dùng **GRE kết hợp IPsec** thay vì *IPsec Tunnel mode thuần túy (Policy-based crypto map)* là vì giao diện đường hầm GRE hỗ trợ truyền gói Multicast (`224.0.0.5`) cho **OSPFv2 chạy động**, trong khi lớp **IPsec Transport/Crypto Map (`CMAP-A`, `CMAP-B`)** đảm nhiệm mã hóa toàn bộ lưu lượng GRE (`permit gre host ... host ...`).

### 2.4.2. Underlay, Tuyến tĩnh `/32` khóa Tunnel, IPsec & Tính toán MTU/MSS

- **Quy hoạch Underlay Internet:**
  - `ISP-A` (`AS 100`, `Lo0 203.0.113.254/32`) sử dụng khối `203.0.113.0/24` chia `/30`: `.0/30` (`EDGE1`), `.4/30` (`BR1-R1`), `.8/30` (`BR2-R1`), `.12/30` (`BR3-R Gi0/0`), `.16/30` (`BR4-GW Gi0/0`), `.20/30` (`DR-R Gi0/0`), cùng dải dịch vụ công cộng `8.8.8.0/24` (`INET-SRV`).
  - `ISP-B` (`AS 200`, `Lo0 198.51.100.254/32`) sử dụng khối `198.51.100.0/24` chia `/30`: `.0/30` (`EDGE2`), `.4/30` (`DR-R Gi0/1`), `.8/30` (`BR1-R2`), `.12/30` (`BR2-R2`), `.16/30` (`BR3-R Gi0/1`), `.20/30` (`BR4-GW Gi0/1`).
  - Hai ISP kết nối trực tiếp eBGP Peering tại `192.0.2.0/30` (`ISP-A .1`, `ISP-B .2`).
- **Khóa tuyến tĩnh `/32` chống Recursive Routing:** Mỗi Router biên/chi nhánh cài đặt tuyến tĩnh host `/32` trỏ tới đầu xa của từng Tunnel qua đúng next-hop nhà mạng tương ứng (ví dụ trên `BR3-R`: `ip route 203.0.113.2 255.255.255.255 203.0.113.13` cho `Tunnel1` đi qua `ISP-A`; `ip route 198.51.100.2 255.255.255.255 198.51.100.17` cho `Tunnel2` đi qua `ISP-B`). Biện pháp này loại bỏ 100% nguy cơ đường hầm học chính địa chỉ đích của mình qua OSPF (**Recursive Routing Flap**) và ngăn định tuyến bất đối xứng giữa hai ISP.
- **Tham số mã hóa IPsec:** `crypto isakmp policy 10` (`encryption aes 256`, `hash sha`, `authentication pre-share`, `group 5`); `crypto ipsec transform-set TS esp-aes 256 esp-sha-hmac` bảo vệ $100\%$ gói tin GRE.
- **Công thức tính toán `MTU 1400` và `TCP MSS 1360` chống phân mảnh gói tin:**
  Trên giao diện Ethernet tiêu chuẩn có $\text{MTU}_{\text{phys}} = 1500\text{ bytes}$, khi gói IP nội bộ đi qua **GRE (4 bytes) + Outer IP (20 bytes) + IPsec ESP `AES-256/SHA` (lên tới 56–60 bytes kể cả ESP header, IV 16B, padding và ICV trailer)**, tổng phần đầu gói tăng thêm tối đa khoảng $80$–$84\text{ bytes}$ (hoặc $100\text{ bytes}$ khi dự phòng an toàn):
  $$\text{MTU}_{\text{Tunnel}} = 1500 - \text{IP(20)} - \text{ESP/IKE overhead}(\le 60) - \text{GRE(4)} \approx 1400 \text{ bytes}$$
  $$\text{MSS}_{\text{TCP}} = \text{MTU}_{\text{Tunnel}} - \text{IP(20)} - \text{TCP(20)} = 1400 - 40 = 1360 \text{ bytes}$$
  Do đó, toàn bộ giao diện Tunnel trên hệ thống được cấu hình đồng bộ **`ip mtu 1400`** và **`ip tcp adjust-mss 1360`**, triệt tiêu hiện tượng phân mảnh và tái hợp gói tin vốn làm sụt giảm mạnh hiệu năng TCP và tăng tải CPU Router.

### 2.4.3. Thiết kế Static NAT DMZ, PAT HQ và Local DIA tại Chi nhánh

- **Static NAT DMZ (`EDGE1`, `EDGE2`):** Cả hai biên WAN HQ đều ánh xạ `ip nat inside source static 10.10.15.10 45.120.88.10` và quảng bá khối Public PI `45.120.88.0/28` ra eBGP (`AS 65001`) kèm tuyến neo `ip route 45.120.88.0 255.255.255.240 Null0` (**RFC 4271**). Khi `EDGE1` sập, lưu lượng khách Internet tự động đi qua peering `ISP-A <-> ISP-B` vào `EDGE2` để mở `shop.pharma.vn` không gián đoạn.
- **PAT HQ (`ACL-NAT-HQ`) & Local DIA (`ACL-NAT-DIA`):**
  - Tại HQ: `ACL-NAT-HQ` chặn NAT cho `gre` (`deny gre any any`), chặn NAT cho IP DMZ `10.10.15.10` (đã có Static NAT), và chặn NAT đối với mọi lưu lượng nội bộ giữa `10.0.0.0/8`, `172.16.0.0/12`, `192.168.0.0/16` (kể cả `192.168.40.0/23` của kho cũ `BR4`).
  - Tại chi nhánh (`BR1..BR4`): Cấu hình PAT Overload trực tiếp trên cổng `Gi0/0` (`ISP-A`) với **`ACL-NAT-DIA`** (từ chối NAT gói GRE và mọi lưu lượng site-to-site, chỉ PAT khi đi Internet công cộng). Nhờ đó lưu lượng `VLAN 60 GUEST` và Web ngoài của `VLAN 40 OFFICE` thoát thẳng tại cửa hàng (**Local Internet Breakout**). Tại `BR3-R` và `BR4-GW`, `Gi0/0` đặt tuyến mặc định tĩnh `0.0.0.0/0 -> ISP-A`; khi đứt `Gi0/0`, tuyến tĩnh biến mất và lưu lượng tự động theo default route OSPF đi qua `Tunnel2 -> EDGE2` dùng **Central NAT** dự phòng.

**Bảng 2.4. Quy hoạch chi tiết các đường hầm Overlay GRE/IPsec (`DCI` & `Hub 1/2/3`)**

| Đường hầm | Đầu A (Hub) | IP Đầu A | Đầu B (Spoke/DR) | IP Đầu B | Subnet `/30` | OSPF Area | OSPF Cost |
| :--- | :--- | :--- | :--- | :--- | :--- | :---: | :---: |
| **`Tunnel10` (DCI1)** | `EDGE1` | `172.16.100.1` | `DR-R` (`Gi0/0`) | `172.16.100.2` | `172.16.100.0/30` | `Area 0` | **`20`** |
| **`Tunnel20` (DCI2)** | `EDGE2` | `172.16.100.5` | `DR-R` (`Gi0/1`) | `172.16.100.6` | `172.16.100.4/30` | `Area 0` | **`25`** |
| **`Tunnel101` / `T1`** | `EDGE1` | `172.16.1.1` | `BR1-R1` | `172.16.1.2` | `172.16.1.0/30` | `Area 11` | **`10`** |
| **`Tunnel201` / `T2`** | `EDGE2` | `172.16.2.1` | `BR1-R2` | `172.16.2.2` | `172.16.2.0/30` | `Area 11` | **`50`** |
| **`Tunnel301` / `T3`** | `DR-R` | `172.16.3.1` | `BR1-R2` | `172.16.3.2` | `172.16.3.0/30` | `Area 11` | **`200`** |
| **`Tunnel102` / `T1`** | `EDGE1` | `172.16.1.5` | `BR2-R1` | `172.16.1.6` | `172.16.1.4/30` | `Area 12` | **`10`** |
| **`Tunnel202` / `T2`** | `EDGE2` | `172.16.2.5` | `BR2-R2` | `172.16.2.6` | `172.16.2.4/30` | `Area 12` | **`50`** |
| **`Tunnel302` / `T3`** | `DR-R` | `172.16.3.5` | `BR2-R2` | `172.16.3.6` | `172.16.3.4/30` | `Area 12` | **`200`** |
| **`Tunnel103` / `T1`** | `EDGE1` | `172.16.1.9` | `BR3-R` (`Gi0/0`) | `172.16.1.10` | `172.16.1.8/30` | `Area 13` | **`10`** |
| **`Tunnel203` / `T2`** | `EDGE2` | `172.16.2.9` | `BR3-R` (`Gi0/1`) | `172.16.2.10` | `172.16.2.8/30` | `Area 13` | **`50`** |
| **`Tunnel303` / `T3`** | `DR-R` | `172.16.3.9` | `BR3-R` (`Gi0/1`) | `172.16.3.10` | `172.16.3.8/30` | `Area 13` | **`200`** |
| **`Tunnel104` / `T1`** | `EDGE1` | `172.16.1.13` | `BR4-GW` (`Gi0/0`) | `172.16.1.14` | `172.16.1.12/30` | `Area 14` | **`10`** |
| **`Tunnel204` / `T2`** | `EDGE2` | `172.16.2.13` | `BR4-GW` (`Gi0/1`) | `172.16.2.14` | `172.16.2.12/30` | `Area 14` | **`50`** |
| **`Tunnel304` / `T3`** | `DR-R` | `172.16.3.13` | `BR4-GW` (`Gi0/1`) | `172.16.3.14` | `172.16.3.12/30` | `Area 14` | **`200`** |

> **Truy vết yêu cầu:** Thiết kế WAN Overlay GRE/IPsec, khóa underlay `/32`, `MTU 1400 / MSS 1360`, Static NAT DMZ và Local DIA thỏa mãn trực tiếp các mã yêu cầu **`R-REAL-01`**, **`R-REAL-02`**, **`R-REAL-03`**, **`R-HA-01`**, **`R-PERF-03`**, và **`R-SEC-02`**.

---

## 2.5. Thiết kế Định tuyến (`eBGP`, `OSPF Multi-Area`, `OSPFv3`, `RIPv2`) & Chuyển mạch

### 2.5.1. So sánh giao thức định tuyến và phân vai theo miền

**Bảng 2.5. So sánh các giao thức định tuyến và phân công kiến trúc `v2`**

| Giao thức | Metric | Khả năng mở rộng | Chuẩn hóa (Open/Proprietary) | Vai trò lựa chọn trong Thiết kế `v2` |
| :--- | :--- | :--- | :--- | :--- |
| **Static Route** | Thủ công | Kém ($O(N)$ bảo trì thủ công) | Chuẩn chung | Chỉ dùng khóa tuyến host `/32` underlay Tunnel & tuyến neo `Null0` BGP/PI |
| **RIPv2** (`RFC 2453`) | Hop count ($\le 15$) | Thấp | Chuẩn mở IETF | **Chỉ giữ lại tại phân khu kế thừa `BR4-LEG-R`** (không phá vỡ hiện trạng sau M&A) |
| **EIGRP** | Băng thông, Trễ | Tốt | Độc quyền Cisco (trước RFC 7868) | **Loại bỏ** để tuân thủ yêu cầu chuẩn mở đa hãng (`R-INH-02`) |
| **OSPFv2 / OSPFv3** (`RFC 2328/5340`) | Cost (băng thông / tùy biến) | **Rất cao** (Multi-Area + ABR Summary) | **Chuẩn mở IETF** | **Giao thức định tuyến lõi & WAN doanh nghiệp** (`Area 0` + `Area 11..14`; `OSPFv3` IPv6 HQ) |
| **eBGP** (`RFC 4271`) | Path Attributes (AS-Path, MED...) | **Rất cao** (Internet toàn cầu) | **Chuẩn mở IETF** | **Định tuyến biên Internet** giữa `ISP-A (AS 100)`, `ISP-B (AS 200)`, `HQ (AS 65001)` và `DR (AS 65002)` |

### 2.5.2. Chuyên đề chống Blackhole & Spoke-Transit (`RFC 2328`) và Phân bổ Cost/Timer

Ở thiết kế tham khảo `v1`, toàn bộ 4 chi nhánh bị đặt chung vào một vùng `Area 1` và các Hub thực hiện tóm tắt `area 1 range 10.100.0.0 255.255.0.0`. Cơ chế này sinh ra hai lỗi nghiêm trọng:
- **Lỗi Blackhole:** Khi riêng `BR1` mất cả 2 kết nối nhưng `BR2..4` vẫn còn nối với `EDGE1`, trong `Area 1` vẫn còn tuyến thuộc `10.100.0.0/16` nên `EDGE1` tiếp tục quảng bá tuyến tổng hợp `/16` vào `Area 0` kèm tuyến loại bỏ `Null0` nội bộ. Mọi gói tin từ `HQ-SRV1` gửi tới `BR1` bị hút lên `EDGE1` rồi rơi thẳng vào `Null0` thay vì tìm đường khác!
- **Lỗi Spoke-Transit:** Do nằm chung `Area 1`, nếu mất đường về HQ tại một chi nhánh, Router chi nhánh nhỏ (`BR3-R`) có thể học đường đi xuyên qua vùng chung tới chi nhánh khác hoặc sang `DR-R`, biến đường truyền FTTH cửa hàng nhỏ thành cầu trung chuyển cho lưu lượng mạng lớn.

**Giải pháp triệt để trong `v2`:**
1. **Đánh số Area theo công thức tuyến tính:** Mỗi chi nhánh thứ $n$ sở hữu **1 OSPF Area độc lập**:
   $$\text{Area}(n) = 10 + n \qquad (n = 1..64 \Rightarrow \text{Area } 11, 12, 13, 14\dots)$$
   Tại các ABR (`EDGE1`, `EDGE2`, `DR-R`), chỉ tóm tắt chính xác từng khối `/22` của từng chi nhánh (ví dụ `area 11 range 10.100.0.0 255.255.252.0`). Nhờ đó, khi `BR1` mất kết nối về `EDGE1`, `Area 11` trên `EDGE1` không còn tiền tố nào sống nên `EDGE1` lập tức rút duy nhất tuyến `10.100.0.0/22` khỏi `Area 0` (triệt tiêu Blackhole $100\%$), đồng thời các chi nhánh khác thuộc `Area 12..14` không thấy LSDB của nhau nên không bao giờ xảy ra Spoke-Transit.
2. **Công thức bộ định thời và thứ tự ưu tiên Path Cost:**
   - Trên toàn bộ giao diện Tunnel, đặt `ip ospf hello-interval 3` và `ip ospf dead-interval 9`, cho thời gian phát hiện đứt đường hầm:
     $$T_{\text{dead}} = 3 \times T_{\text{hello}} = 3 \times 3 = 9 \text{ giây}$$
   - Thứ tự ưu tiên chi phí đường hầm tuân thủ bất đẳng thức nghiêm ngặt:
     $$C_{\text{Hub1 (EDGE1)}} = 10 < C_{\text{DCI1}} + C_{\text{DR}} = 20 + 200 \ \text{(chặn hairpinning)}, \qquad C_{\text{Hub2 (EDGE2)}} = 50 < C_{\text{Hub3 (DR-R)}} = 200$$
   - Tương tự, phát tuyến mặc định ra OSPF (`default-information originate`) từ eBGP tuân theo 3 bậc metric: $10 \ (\text{EDGE1}) < 50 \ (\text{EDGE2}) < 150 \ (\text{DR-R})$.

### 2.5.3. Tích hợp Kế thừa `RIPv2 <-> OSPF` (kèm Bản vá #3 trên `BR4-GW`) & Dual-Stack IPv6

- **Mutual Redistribution có kiểm soát tại `BR4-GW` (ASBR `Area 14`):**
  - Chiều `RIPv2 -> OSPF`: `BR4-GW` chạy `redistribute rip subnets metric 20` kèm lọc `distribute-list 49 out rip` (`access-list 49 permit 192.168.40.0 0.0.1.255`) để chỉ đưa đúng 2 mạng kho dược cũ (`192.168.40.0/24` và `.41.0/24`) vào OSPF dạng `O E2`.
  - **Cập nhật Bản vá #3 (`network 192.168.49.0 0.0.0.3 area 14`):** Trong quá trình kiểm toán cấu hình `BR4-GW`, phát hiện tuyến P2P `192.168.49.0/30` trên `Gi0/2.49` chưa được đưa vào `router ospf 1` (chỉ có trong `router rip`), khiến khi `BR4-LEG-R` (`192.168.49.2`) gửi gói `TACACS+`, `NTP`, `Syslog` hoặc `SSH` về `HQ-SRV2` (`10.10.20.11`), HQ/DR không có tuyến hồi đáp về `192.168.49.2`! Bản vá #3 bổ sung `network 192.168.49.0 0.0.0.3 area 14` trong `router ospf 1` trên `BR4-GW` (nhưng **vẫn giữ `passive-interface default`**, không bật `no passive-interface Gi0/2.49` để không phát gói OSPF Hello vào Router kế thừa `1941`).
  - Chiều `OSPF -> RIPv2`: `BR4-GW` cấu hình `redistribute ospf 1 metric 2` và `default-information originate` trên `router rip`, giúp `BR4-LEG-R` đi thông tới HQ, DR, các chi nhánh khác và Internet (kèm quy tắc không NAT `192.168.40.0/23 -> 10.0.0.0/8` trong `ACL-NAT-DIA`).
- **Dual-Stack IPv6 & `OSPFv3 Area 0`:** Trên `CORE1` và `CORE2`, bật `ipv6 unicast-routing`, gán IPv6 cho `Loopback0`, `Vlan20`, `Vlan40`, `Vlan99` thuộc dải `2001:DB8:10::/48` và thiết lập hàng xóm `ipv6 router ospf 6` (`Area 0`) qua `Vlan99`; kết hợp `HQ-SRV1` (`2001:DB8:10:20::10/64`) và `HQ-ADMIN-PC` (`2001:DB8:10:40::100/64`).

### 2.5.4. Thiết kế Chuyển mạch L2/L3 (`802.1w`, `802.1AX`, `802.1Q`) và Cô lập `802.1D PVST`

- Toàn bộ hệ thống Switch mới (`CORE1/2` `3650-24PS` và 9 Switch `2960-24TT`) chạy **`spanning-tree mode rapid-pvst` (`IEEE 802.1w`)** cho thời gian hội tụ STP $< 1$–$2\text{ giây}$; riêng trên `CORE1/2` và `BR1-SW1/2` ghép kênh **`IEEE 802.3ad / 802.1AX LACP` (`channel-group 1 mode active`)** nhân đôi băng thông liên kết lõi và dự phòng đứt cáp vật lý; toàn bộ cổng trunk sử dụng chuẩn đóng gói mở **`IEEE 802.1Q`** kèm `switchport trunk allowed vlan` giới hạn chính xác VLAN cần thiết.
- **Vị trí Inter-VLAN Routing:** Thực hiện bằng **SVI** tốc độ phần cứng trên `CORE1/2` tại HQ; dùng **Router-on-a-Stick (`Gi0/1.V` / `Gi0/2.V`)** tại `DR-R`, `BR1..BR3`, `BR4-GW` và `BR4-LEG-R`.
- **Cách ly miền `802.1D PVST` của `BR4-LEG-SW` (`2950-24`):** Do thiết bị cũ `2950-24` chỉ hỗ trợ `PVST` cổ điển (thời gian chuyển trạng thái Listening/Learning 30–50 giây), việc đặt `BR4-LEG-R` làm ranh giới L3 (`Gi0/0`) phía trên `BR4-LEG-SW` chặn hoàn toàn mọi khung BPDU `802.1D`, bảo vệ miền `Rapid-PVST+` (`802.1w`) của khu mới `BR4-SW` không bị giáng cấp hội tụ.

```mermaid
flowchart LR
    BGP["Internet eBGP\nISP-A AS100 <-> ISP-B AS200\nPI 45.120.88.0/28"] --- E1["EDGE1 AS65001\nABR Area 0, 11..14\nDefault metric 10"]
    BGP --- E2["EDGE2 AS65001\nABR Area 0, 11..14\nDefault metric 50"]

    subgraph A0["OSPFv2 Area 0 Backbone + OSPFv3 Area 0 Core"]
        E1 --- CORE["CORE1 & CORE2\nSVI 10.10.x.0/24\nIPv6 2001:DB8:10::/48"]
        E2 --- CORE
        E1 -.->|"Tunnel10 DCI1 Cost 20"| DR["DR-R AS65002\nABR Area 0, 11..14\nDefault metric 150"]
        E2 -.->|"Tunnel20 DCI2 Cost 25"| DR
    end

    E1 -->|"Area 11..14\nCost 10 | range /22"| BR["BR1..BR4\nArea 11..14"]
    E2 -.->|"Area 11..14\nCost 50 | range /22"| BR
    DR -.->|"Area 11..14\nCost 200 | range /22"| BR

    BR <-->|"BR4-GW VLAN 49\n192.168.49.0/30 OSPF<->RIPv2\nACL 49 loc 192.168.40.0/23"| LEG["BR4-LEG-R 1941\nRIPv2 192.168.40/24 & .41/24"]
```

*Hình 2.3. Kiến trúc định tuyến đa giao thức (`eBGP` Internet, `OSPF Multi-Area`, `OSPFv3` Core HQ và `Mutual Redistribution RIPv2 <-> OSPF` tại `BR4`).*

> **Truy vết yêu cầu:** Thiết kế định tuyến đa vùng, chống Blackhole/Spoke-Transit, Bản vá #3 `BR4-GW` và chuyển mạch chuẩn mở thỏa mãn trực tiếp các mã yêu cầu **`R-SCAL-02`**, **`R-HA-02`**, **`R-INH-01`**, **`R-INH-02`**, và **`R-INH-03`**.

---

## 2.6. Thiết kế Dự phòng & Độ sẵn sàng cao (`HA`)

Kiến trúc dự phòng của hệ thống được triển khai theo **5 lớp đồng bộ** từ biên Internet xuống tới lớp thiết bị đầu cuối:
1. **Lớp 1 — Dual-ISP & eBGP:** Mọi site (`HQ`, `DR`, `BR1..BR4`) kết nối song song cả `ISP-A` và `ISP-B` độc lập; tuyến host `/32` khóa chặt đường đi của từng Tunnel vào đúng nhà mạng.
2. **Lớp 2 — 3 tầng VPN Hub + Dual-DCI:** Ưu tiên `EDGE1` (`cost 10`) $\rightarrow$ `EDGE2` (`cost 50`, tại HQ, loại bỏ hairpin) $\rightarrow$ `DR-R` (`cost 200`, thảm họa toàn HQ) với thời gian phát hiện đứt Tunnel $9\text{ giây}$ (`hello 3 / dead 9`), cùng 2 tuyến `DCI` (`Tunnel10 cost 20`, `Tunnel20 cost 25`).
3. **Lớp 3 — HSRP Active/Active chia tải VLAN & Interface Tracking (`RFC 2281`):**
   - Tại **HQ (`CORE1`, `CORE2`)**: 8 VLAN được chia đôi cân tải Active/Active (`CORE1` Active `VLAN 15, 20, 40, 99`; `CORE2` Active `VLAN 30, 50, 60, 70`), đồng thời căn chỉnh **STP Root Bridge trùng khớp HSRP Active** để triệt tiêu lưu lượng đi ngang qua liên kết lõi `Po1` (*Trombone Traffic*). Mỗi Core theo dõi đồng thời **cả 2 cổng uplink L3 (`Gi1/0/1` sang `EDGE1` và `Gi1/0/2` sang `EDGE2`)** với mức ưu tiên **`115` / `100`** (mức giảm mặc định trên Cisco IOS/PT là $10$/cổng):
     $$P_{\text{1-uplink-down}} = 115 - 10 = 105 > 100 \ (\text{giữ nguyên Active}), \qquad P_{\text{2-uplink-down}} = 115 - 2 \times 10 = 95 < 100 \ (\text{nhường Active cho đối tác})$$
     Nhờ giá trị $115$, nếu chỉ hỏng 1 Edge hoặc đứt 1 cáp uplink, Core đó vẫn còn đường lên Edge kia nên **không gây đảo quyền HSRP thừa**; chỉ khi mất hoàn toàn cả 2 uplink ra biên WAN mới chuyển quyền tức thì sang Core còn lại.
   - Tại **`BR1` & `BR2`**: Mỗi Router chỉ nối 1 đường WAN `Gi0/0`, do đó mức ưu tiên đặt **`105` / `100`** (`standby <V> track Gi0/0`):
     $$P_{\text{WAN-down}} = 105 - 10 = 95 < 100 \ (\text{chuyển quyền tức thì sang R2 dự phòng})$$
4. **Lớp 4 — `LACP Po1` + `Rapid-PVST+`:** Ghép đôi cổng quang/đồng giữa `CORE1<->CORE2` và `BR1-SW1<->BR1-SW2`; toàn bộ Access Switch HQ đều có 2 uplink `Gi0/1-2` nối kép lên cả `CORE1` và `CORE2`.
5. **Lớp 5 — Dịch vụ DHCP & Nguồn dự phòng:** *Split-Scope Dual DHCP* có khoảng đệm (`HQ-SRV1` + `DR-SRV`) cho `BR1/2`, *8 pool Local DHCP* trên `BR3-R` và `BR4-GW` giúp bán hàng offline khi mất cả 2 WAN, cùng bộ nguồn phụ `AC-POWER-SUPPLY` cho dòng Switch lõi `3650-24PS` (khuyến nghị Dual PSU cho thiết bị Core/Edge thực tế).

**Bảng 2.6. Ma trận cơ chế dự phòng 5 lớp & Phân bổ HSRP/STP Root trên 8 VLAN tại HQ**

| VLAN HQ | Tên VLAN | Subnet / VIP HSRP | HSRP Active (`Pri 115`) & STP Root Primary | HSRP Standby (`Pri 100`) & STP Root Secondary | Điều kiện chuyển quyền |
| :---: | :--- | :--- | :---: | :---: | :--- |
| **15** | `DMZ` | `10.10.15.1` | **`CORE1`** (`.2`) | `CORE2` (`.3`) | Track `Gi1/0/1` & `Gi1/0/2` (`115 -> 95 < 100`) |
| **20** | `SERVER` | `10.10.20.1` | **`CORE1`** (`.2`) | `CORE2` (`.3`) | Track `Gi1/0/1` & `Gi1/0/2` (`115 -> 95 < 100`) |
| **40** | `OFFICE` | `10.10.40.1` | **`CORE1`** (`.2`) | `CORE2` (`.3`) | Track `Gi1/0/1` & `Gi1/0/2` (`115 -> 95 < 100`) |
| **99** | `MGMT` | `10.10.99.1` | **`CORE1`** (`.2`) | `CORE2` (`.3`) | Track `Gi1/0/1` & `Gi1/0/2` (`115 -> 95 < 100`) |
| **30** | `IOT` | `10.10.30.1` | **`CORE2`** (`.3`) | `CORE1` (`.2`) | Track `Gi1/0/1` & `Gi1/0/2` (`115 -> 95 < 100`) |
| **50** | `VOIP` | `10.10.50.1` | **`CORE2`** (`.3`) | `CORE1` (`.2`) | Track `Gi1/0/1` & `Gi1/0/2` (`115 -> 95 < 100`) |
| **60** | `GUEST` | `10.10.60.1` | **`CORE2`** (`.3`) | `CORE1` (`.2`) | Track `Gi1/0/1` & `Gi1/0/2` (`115 -> 95 < 100`) |
| **70** | `CAM` | `10.10.70.1` | **`CORE2`** (`.3`) | `CORE1` (`.2`) | Track `Gi1/0/1` & `Gi1/0/2` (`115 -> 95 < 100`) |

> **Truy vết yêu cầu:** Hệ thống dự phòng 5 lớp từ biên tới dịch vụ DHCP đáp ứng trực tiếp các mã yêu cầu **`R-HA-01`**, **`R-HA-02`**, **`R-HA-03`**, **`R-HA-04`**, và **`R-HA-05`**.

---

## 2.7. Thiết kế An toàn Bảo mật & Chất lượng Dịch vụ (`QoS`)

### 2.7.1. Kiến trúc Phòng thủ Chiều sâu 4 lớp (*Defense-in-Depth*)

Hệ thống áp dụng chiến lược bảo vệ nhiều lớp độc lập theo chuẩn **Cisco SAFE**, **PCI-DSS v4.0**, **NIST SP 800-41 Rev. 1** và **NIST SP 800-82 Rev. 3**:

```mermaid
flowchart LR
    END["Thiet bi Dau cuoi & Internet\nPOS, COLD, Guest, DMZ"] --> L1["Lop 1: Access Switch L2 2960\nDHCP Snooping no option 82\nSRV-SW Fa0/1 Trust | DAI\nPort-Sec max 2 restrict | BPDU Guard"]
    L1 --> L2["Lop 2: Phan vung L3 ACL\nCORE1/2 & BR1..BR4\nACL-GUEST / POS / COLD / DMZ-ISOLATE\nMo HSRP 224.0.0.2:1985"]
    L2 --> L3["Lop 3: WAN Edge & QoS\nEDGE1/2, DR-R, Branch 2911\nIPsec AES-256 + SHA + DH5\nStatic NAT DMZ | Local DIA | PM-WAN-QOS"]
    L3 --> L4["Lop 4: Control & Management\n22 Thiet bi <-> HQ-SRV2\nSSHv2 RSA 1024 + ACL-MGMT-VTY\nAAA TACACS+ | NTPv4 | Syslog | SNMP"]
```

*Hình 2.4. Kiến trúc phòng thủ chiều sâu 4 lớp (Defense-in-Depth) tích hợp 5 bản vá kiểm toán.*

#### Lớp 1: Bảo vệ tầng Access L2 (Switch `2960-24TT`)
- **Chống giả mạo DHCP Server (`DHCP Snooping`) & Giải mã Option 82 (`RFC 3046`):** Kích hoạt `ip dhcp snooping` trên mọi Access Switch và **`no ip dhcp snooping information option`**. Theo mặc định Cisco IOS, Switch bật Option 82 sẽ chèn trường Relay Agent Information vào gói `DHCPDISCOVER` nhưng vẫn giữ `giaddr = 0.0.0.0`, khiến Router Relay (`ip helper-address`) hoặc Local DHCP Server đánh rớt toàn bộ gói xin IP! Lệnh tắt Option 82 bảo đảm hoạt động cấp IP Relay trơn tru đồng thời xây dựng bảng *DHCP Snooping Binding Table* làm cơ sở cho DAI.
- **Cập nhật Bản vá #1 (`SRV-SW Fa0/1` `ip dhcp snooping trust`):** Trên `SRV-SW`, `ip dhcp snooping vlan 20` được bật nhưng ban đầu cổng `Fa0/1` nối tới Central DHCP Server `HQ-SRV1` (`10.10.20.10`) lại là cổng *untrusted*, dẫn đến `SRV-SW` chặn các gói `DHCPOFFER`/`DHCPACK` phát ra từ `HQ-SRV1` (khiến máy HQ không nhận được IP, còn `BR1/2` nhận nhầm IP dự phòng từ `DR-SRV`). Bản vá #1 bổ sung tường minh **`ip dhcp snooping trust`** trên **`SRV-SW FastEthernet0/1`**, khôi phục hoàn toàn luồng cấp phát IP trung tâm.
- **Chống giả mạo ARP (`DAI — Dynamic ARP Inspection`):** Bật `ip arp inspection vlan ...` trên các Switch Access đầu cuối. Riêng cổng **`ACC-SW1 Fa0/1`** nối `HQ-ADMIN-PC` (IP tĩnh `10.10.40.100`) được đặt ngoại lệ `ip arp inspection trust`; còn `SRV-SW` và `DR-SW` (chứa toàn bộ Server IP tĩnh) không bật DAI trên VLAN Server.
- **Chống cắm thiết bị lạ & Switch lậu (`Port-Security` + `PortFast/BPDU Guard`):** Áp dụng `switchport port-security maximum 2` (đủ cho `1 IP Phone 7960 + 1 PC` trên cùng 1 cổng) với hành động **`violation restrict`** thay vì `shutdown` để không đánh sập cổng bán hàng khi nhân viên vô ý cắm nhầm dây, nhưng vẫn drop gói vi phạm và gửi cảnh báo Syslog/SNMP về `HQ-SRV2`. Các cổng nối Access Point Guest (`VLAN 60`) không giới hạn `port-security` để phục vụ nhiều thiết bị khách Wi-Fi. Riêng cổng `BR4-SW Gi0/2` (`VLAN 49`) nối sang `BR4-LEG-R` giữ `portfast` nhưng không bật `bpduguard` và loại khỏi Snooping/DAI để tránh khóa liên kết P2P kế thừa.

#### Lớp 2: Kiểm soát truy cập phân vùng L3 (5 bộ ACL)
- **Mở HSRP `permit udp any host 224.0.0.2 eq 1985`:** Mọi ACL gắn chiều **`in`** trên SVI (`CORE1/2`) và subinterface (`BR1/BR2`) đều đặt quy tắc cho phép gói Hello multicast HSRP ngay trên dòng đầu. Nếu thiếu dòng này, các ACL kết thúc bằng `deny ip any any` (`ACL-POS-ISOLATE`, `ACL-COLD-ISOLATE`) sẽ chặn gói HSRP giữa 2 Router/Core dự phòng, gây lỗi **Split-Brain (Dual-Active)**!
- **Chiến lược Stateless cho `ACL-DMZ-ISOLATE` (`Vlan15 in` trên `CORE1/2`):** Vì Switch `3650` trong Packet Tracer 9.0.0 không có Stateful Firewall/ZBFW và hạn chế từ khóa `established` trên SVI, `ACL-DMZ-ISOLATE` áp dụng quy tắc đối xứng cổng **`permit tcp any eq www/443 <LAN> gt 1023`** kết hợp `icmp echo-reply` và chỉ mở `udp eq syslog/ntp` về `10.10.20.11`. Cách viết này chặt hơn `established` thuần túy vì ngăn chặn được kẻ tấn công giả mạo TCP ACK quét các cổng dịch vụ nội bộ $\le 1023$ (`SSH 22`, `TACACS+ 49`, `SNMP 161`), đồng thời báo cáo ghi nhận rõ rủi ro tồn dư nếu kẻ tấn công chiếm `root` DMZ giả mạo source port `80/443` tấn công cổng `> 1023` — do đó ngoài môi trường thật cần đặt Stateful NGFW bảo vệ vùng DMZ.

#### Lớp 3: Bảo mật WAN IPsec & Chính sách QoS `PM-WAN-QOS` (kèm Bản vá #4)
- Toàn bộ lưu lượng liên site qua Internet được mã hóa bằng **IPsec (`AES-256`, `SHA`, `DH Group 5`)** (`R-SEC-02`).
- Trên cổng WAN `Gi0/0` (và `Gi0/1` tại `DR-R`, `BR3-R`, `BR4-GW`) của tất cả **9 Router `2911`**, áp dụng `service-policy output PM-WAN-QOS` theo chuẩn **IETF RFC 4594**:
  - `CM-VOIP` (`match ip dscp ef` / `match protocol rtp`): **`priority percent 20`** (**LLQ** — ưu tiên độ trễ tuyệt đối nhưng có giới hạn *policing* 20% để không bỏ đói dữ liệu).
  - `CM-POS-COLD` (`match access-group name ACL-QOS-POS-COLD`): **`bandwidth percent 35`** (**CBWFQ** — bảo vệ giao dịch POS và cảm biến kho lạnh GSP).
  - `class-default`: **`bandwidth percent 45`** (lưu lượng Camera, Guest, Office thông thường).
- **Cập nhật Bản vá #4 (Thu hẹp chính xác `ACL-QOS-POS-COLD`):** Trong cấu hình ban đầu trước kiểm toán, dòng thứ 4 của `ACL-QOS-POS-COLD` viết quá rộng (`permit ip 10.100.0.0 0.0.255.255 any`), vô tình đưa toàn bộ lưu lượng `Camera (VLAN 70)` và `Guest (VLAN 60)` của mọi chi nhánh chui vào hàng đợi ưu tiên $35\%$ của POS/COLD! Bản vá #4 thay thế dòng rộng đó trên **cả 9 Router `2911`** thành bộ **6 quy tắc chính xác hai chiều** trỏ đúng tới 3 máy chủ cốt lõi (`HQ-SRV1 10.10.20.10`, `HQ-SRV2 10.10.20.11`, `DR-SRV 10.11.20.10`):
  - Chiều tới máy chủ: `permit ip any host 10.10.20.10`, `10.10.20.11`, `10.11.20.10`;
  - Chiều hồi đáp từ máy chủ: `permit ip host 10.10.20.10 any`, `10.10.20.11 any`, `10.11.20.10 any`.
  Nhờ đó, 100% lưu lượng Camera và Guest rơi đúng về `class-default` ($45\%$), trả lại đường ưu tiên sạch sẽ cho POS, kho lạnh GSP và quản trị.

#### Lớp 4: Bảo vệ Mặt phẳng Quản trị (Management Plane)
- Tắt hoàn toàn Telnet không mã hóa trên tất cả **22 thiết bị doanh nghiệp**; kích hoạt cặp khóa RSA 1024-bit, `ip ssh version 2` (**RFC 4251**), `transport input ssh`, và gắn **`ACL-MGMT-VTY`** chỉ cho phép SSH từ dải quản trị/văn phòng (`10.10.40.0/24`, `10.10.99.0/24`, `10.100.0.0/16`, `192.168.40.0/24`).

**Bảng 2.7. Ma trận kiểm soát truy cập theo vùng bảo mật & Chính sách QoS**

| Chính sách / ACL | Vị trí áp dụng | Quy tắc cho phép | Quy tắc chặn & Mục đích |
| :--- | :--- | :--- | :--- |
| **`ACL-DMZ-ISOLATE`** | `CORE1/2` (`Vlan15 in`) | HSRP `224.0.0.2:1985`; TCP `src 80/443 -> dst >1023` & `echo-reply` về `10/8`, `192.168/16`; `Syslog/NTP` về `10.10.20.11`; Internet | Chặn DMZ chủ động khởi tạo phiên vào bất kỳ VLAN nội bộ nào (`10/8`, `172.16/12`, `192.168/16`) |
| **`ACL-GUEST-ISOLATE`** | `CORE1/2` & `BR1..4` (`VLAN 60 in`) | HSRP, DHCP (`bootps/bootpc`), DNS (`8.8.8.8`, `10.10.20.10`, `10.11.20.10`), Web DMZ (`10.10.15.10`, `45.120.88.0/28`), Internet | Chặn tuyệt đối toàn bộ dải Private (`10/8`, `172.16/12`, `192.168/16`) |
| **`ACL-POS-ISOLATE`** | `BR1..4` (`VLAN 10 in`) | HSRP, DHCP, DNS nội bộ, NTP (`10.10.20.11`), ERP (`10.10.20.10`, `10.11.20.10`), Ping VIP Gateway | `deny ip any any` ở cuối — cấm ra Internet trực tiếp và cấm sang mọi VLAN khác (GPP/PCI-DSS) |
| **`ACL-COLD-ISOLATE`** | `BR1..3` (`VLAN 31 in`) | HSRP, DHCP, DNS nội bộ, NTP, Giám sát (`10.10.20.11`, `10.11.20.10`), Ping VIP Gateway | `deny ip any any` ở cuối — cô lập hệ thống kho lạnh vắc-xin 2–8°C (GSP/WHO) |
| **`ACL-MGMT-VTY`** | `line vty 0 4` (22 thiết bị DN) | SSHv2 từ `10.10.40.0/24`, `10.10.99.0/24`, `10.100.0.0/16`, `192.168.40.0/24` | `deny any` — chặn Telnet và chặn SSH từ Internet, DMZ, Guest |
| **`PM-WAN-QOS`** | Output `Gi0/0`/`Gi0/1` (9 Router `2911`) | `CM-VOIP` (`20% LLQ`), `CM-POS-COLD` (`35% CBWFQ` — 6 dòng host `10.10.20.10/11`, `10.11.20.10`), `class-default` (`45%`) | Chống đói băng thông cho VoIP và giao dịch POS/GSP khi Camera/Guest tải cao |

> **Truy vết yêu cầu:** Kiến trúc phòng thủ chiều sâu 4 lớp và chính sách `PM-WAN-QOS` sau Bản vá #1 và #4 đáp ứng trực tiếp các mã yêu cầu **`R-SEC-01`**, **`R-SEC-02`**, **`R-SEC-03`**, **`R-SEC-04`**, **`R-PERF-01`**, và **`R-PERF-02`**.

---

## 2.8. Thiết kế Dịch vụ Hạ tầng & Quản trị Tập trung

### 2.8.1. Phân tách 5 máy chủ và Cơ chế Split-Horizon DNS (`RFC 6950`)

Để tránh xung đột tài nguyên và cô lập bán kính ảnh hưởng khi có sự cố an ninh, 5 máy chủ trong hệ thống đảm nhiệm 5 vai trò tách biệt:
1. **`INET-SRV` (`8.8.8.8/24`, nối `ISP-A Gi1/0/8`):** Máy chủ mô phỏng Internet công cộng, chạy Public DNS (`moh.gov.vn -> 8.8.8.8`, `shop.pharma.vn -> 45.120.88.10`) và HTTP kiểm chứng.
2. **`HQ-SRV1` (`10.10.20.10/24`, IPv6 `2001:DB8:10:20::10/64`, nối `SRV-SW Fa0/1`):** Đảm nhiệm **ERP Primary**, **Internal Split-Horizon DNS** (`erp.pharma.vn -> 10.10.20.10`, `dr-erp.pharma.vn -> 10.11.20.10`, **`shop.pharma.vn -> 10.10.15.10`**, `syslog.pharma.vn -> 10.10.20.11`, `moh.gov.vn -> 8.8.8.8`) và **Central DHCP Server 21 Pool** (`5` HQ + `8` BR1 + `8` BR2).
3. **`HQ-SRV2` (`10.10.20.11/24`, nối `SRV-SW Fa0/2`):** Đảm nhiệm mặt phẳng quản trị tập trung gồm **AAA TACACS+ Server** (`key Tacacs@2026`, tài khoản `netadmin`), **NTPv4 Server**, **Syslog Server**, và **IoT/Cold Chain Monitoring Server** tiếp nhận cảnh báo kho lạnh `VLAN 31`.
4. **`DMZ-WEB` (`10.10.15.10/24`, nối `SRV-SW Fa0/9`):** Máy chủ Web công cộng `shop.pharma.vn` đặt sau Static NAT `45.120.88.10`.
5. **`DR-SRV` (`10.11.20.10/24`, nối `DR-SW Fa0/1`):** Máy chủ dự phòng thảm họa gồm **ERP DR Replica**, **Backup DNS** (được cập nhật **Bản vá #5** đồng bộ thêm `moh.gov.vn -> 8.8.8.8` và `syslog.pharma.vn -> 10.10.20.11` tương đương `HQ-SRV1`), và **Backup DHCP Server 16 Pool** cho `BR1` và `BR2`.

Nhờ **Split-Horizon DNS (`RFC 6950`)**, cùng một tên miền `shop.pharma.vn` sẽ được `INET-SRV` (`8.8.8.8`) phân giải thành **`45.120.88.10`** cho khách từ Internet/Wi-Fi Guest, nhưng được `HQ-SRV1`/`DR-SRV` phân giải thành **`10.10.15.10`** cho nhân viên nội bộ đi thẳng qua đường hầm VPN tới DMZ mà không bị vòng ngược NAT (*NAT Hairpinning*).

### 2.8.2. Cơ chế Split-Scope Dual DHCP (`RFC 2131 / 1542`) vs Local DHCP

Tại hai chi nhánh có 2 Router dự phòng (`BR1` và `BR2`), mỗi subinterface VLAN gắn đồng thời **2 địa chỉ Relay (`Dual ip helper-address`)** trỏ về `10.10.20.10` (`HQ-SRV1`) và `10.11.20.10` (`DR-SRV`). Để hai máy chủ DHCP không bao giờ cấp trùng IP cho hai máy khách khác nhau, dải địa chỉ mỗi VLAN được chia đôi với **khoảng đệm an toàn (Guard Band)**:
- **Subnet `/26` (`POS`, `IOT`, `OFFICE`, `VOIP`, `CAM` — 62 host):** `.1–.10` loại trừ tĩnh; `HQ-SRV1` cấp **25 IP đầu** (offset `+11` đến `+35`); **Guard Band 4 IP** (`+36..+39`); `DR-SRV` cấp **20 IP sau** (`+40` đến `+59`).
- **Subnet `/27` (`COLD`, `KIOSK` — 30 host):** `.1–.10` loại trừ tĩnh; `HQ-SRV1` cấp **10 IP đầu** (`+11` đến `+20`); **Guard Band 1 IP** (`+21`); `DR-SRV` cấp **8 IP sau** (`+22` đến `+29`).
- **Subnet `/25` (`GUEST` — 126 host):** `.1–.10` loại trừ tĩnh; `HQ-SRV1` cấp **50 IP đầu** (`+11` đến `+60`); **Guard Band 9 IP** (`+61..+69`); `DR-SRV` cấp **40 IP sau** (`+70` đến `+109`), cấp DNS `8.8.8.8`.
- Riêng các pool `VOIP` (`HQ_VOIP`, `BR1_VOIP`, `BR2_VOIP`, `BR3_VOIP`, `BR4_VOIP`) đều cấu hình **`option 150 ip 10.10.20.10`** (trên `DR-SRV` trỏ `10.11.20.10`) để IP Phone `7960` nhận cấu hình thoại.
- Tại `BR3` và `BR4`, để bảo đảm chi nhánh nhỏ vẫn thu ngân offline khi đứt hoàn toàn 2 WAN, **8 pool Local DHCP** được cấu hình trực tiếp trên `BR3-R` và `BR4-GW`.

### 2.8.3. Quản trị tập trung FCAPS về `HQ-SRV2` (kèm Bản vá #5)

- **AAA TACACS+ (`RFC 8907`):** Kích hoạt trên toàn bộ **12 thiết bị L3** (`EDGE1/2`, `DR-R`, `CORE1/2`, `BR1-R1/2`, `BR2-R1/2`, `BR3-R`, `BR4-GW`, `BR4-LEG-R`) với cơ chế fallback `aaa authentication login default group tacacs+ local` (vẫn đăng nhập được bằng tài khoản `admin` cục bộ khi mất đường truyền về HQ). **Bản vá #5** bổ sung đầy đủ các IP VLAN 99 quản trị của cặp Router chi nhánh (`BR1-R1-MGT 10.100.3.2`, `BR1-R2-MGT 10.100.3.3`, `BR2-R1-MGT 10.100.7.2`, `BR2-R2-MGT 10.100.7.3`) vào bảng Network Configuration trên `HQ-SRV2` (song song với IP Loopback `10.255.x.x` và Tunnel `172.16.x.x`) để bảo đảm xác thực TACACS+ thành công từ bất kỳ giao diện nguồn nào.
- **NTPv4 (`RFC 5905`) & Syslog (`RFC 5424`):** Triển khai đồng bộ trên **21/22 thiết bị doanh nghiệp** (trừ switch cũ `2950-24`) trỏ về `10.10.20.11`. Do gói tin TACACS+ và Syslog đi qua WAN đều nằm bên trong đường hầm mã hóa IPsec AES-256, nhược điểm mã hóa yếu/truyền rõ của giao thức gốc trên Internet được khắc phục hoàn toàn.
- **SNMP:** Mở `PharmaRO` trên 22 thiết bị doanh nghiệp và `PharmaRW` trên 10 Router L3 phục vụ thu thập trạng thái giao diện; khuyến nghị nâng cấp lên **SNMPv3 `authPriv` (`RFC 3414`)** khi triển khai thực tế trên phần cứng IOS-XE.

**Bảng 2.8. Phân công dịch vụ trên 5 máy chủ & Quy hoạch phân chia dải IP Split-Scope DHCP**

| Máy chủ | IP & Vị trí | Dịch vụ đảm nhiệm chính | Chi tiết dải IP / Bản ghi đặc thù (đã cập nhật Bản vá #5) |
| :--- | :--- | :--- | :--- |
| **`INET-SRV`** | `8.8.8.8/24` (`ISP-A Gi1/0/8`) | Public DNS + HTTP Test | `moh.gov.vn -> 8.8.8.8`, `shop.pharma.vn -> 45.120.88.10` |
| **`HQ-SRV1`** | `10.10.20.10/24` & `::10/64` (`SRV-SW Fa0/1`) | ERP Primary + Internal Split-DNS + Central DHCP (21 pools) | DNS nội bộ `shop.pharma.vn -> 10.10.15.10`; DHCP **5 pool HQ** (`.20+`, max 100) + **16 pool BR1/BR2** dải đầu (`/26`: `+11..+35`; `/27`: `+11..+20`; `/25`: `+11..+60`) |
| **`HQ-SRV2`** | `10.10.20.11/24` (`SRV-SW Fa0/2`) | AAA TACACS+ + NTP + Syslog + Cold Monitor | Phủ đầy đủ Client TACACS+ (`HQ`, `DR`, `BR1..BR4`, gồm cả `BR1/BR2-R1/R2-MGT`, Loopback, Tunnel) với key `Tacacs@2026` |
| **`DMZ-WEB`** | `10.10.15.10/24` (`SRV-SW Fa0/9`) | Public E-Commerce `shop.pharma.vn` | Static NAT `45.120.88.10` trên `EDGE1/2`, cô lập bởi `ACL-DMZ-ISOLATE` |
| **`DR-SRV`** | `10.11.20.10/24` (`DR-SW Fa0/1`) | ERP DR Replica + Backup DNS + Backup DHCP (16 pools) | Đồng bộ đủ 5 bản ghi DNS (`erp`, `dr-erp`, `shop -> 10.10.15.10`, `syslog`, `moh.gov.vn`); DHCP dải sau sau Guard Band (`/26`: `+40..+59`; `/27`: `+22..+29`; `/25`: `+70..+109`) |

> **Truy vết yêu cầu:** Kiến trúc phân tách 5 máy chủ, Split-Horizon DNS, Split-Scope Dual DHCP, Local DHCP và quản trị tập trung FCAPS (kèm Bản vá #5) đáp ứng trực tiếp các mã yêu cầu **`R-REAL-02`**, **`R-HA-04`**, **`R-MGMT-01`**, và **`R-MGMT-02`**.

---

# CHƯƠNG 3. THIẾT KẾ MỨC VẬT LÝ VÀ DỰ TOÁN

Nếu Chương 2 xác lập cấu trúc logic, giao thức và chính sách bảo mật cho toàn chuỗi, thì Chương 3 chuyển hóa các yêu cầu đó thành **lựa chọn phần cứng thương mại thực tế** (kèm ánh xạ tương đương sang các model được hỗ trợ trên **Cisco Packet Tracer 9.0.0**), thiết kế hạ tầng đi dây – bố trí tủ rack cho đủ **64 liên kết vật lý**, và lập **dự toán chi phí đầu tư (CAPEX), chi phí vận hành (OPEX) và tổng chi phí sở hữu (TCO)** có định lượng rõ giá trị kinh tế của Tính Kế thừa tại `BR4`.

---

## 3.1. Tiêu chí Lựa chọn Thiết bị

Để bảo đảm thiết bị phần cứng ngoài thực tế vừa đáp ứng đúng kiến trúc logic Chương 2, vừa phù hợp ngân sách phân tầng `L / M / S` của chuỗi nhà thuốc, nhóm thiết kế xây dựng **bộ 10 tiêu chí kỹ thuật – kinh tế** kèm trọng số ưu tiên theo từng vai trò thiết bị:

1. **Mật độ, tốc độ cổng & Cấp nguồn PoE+:** Hỗ trợ tối thiểu 1 Gbps cho toàn bộ liên kết lõi/uplink; hỗ trợ chuẩn PoE/PoE+ (`IEEE 802.3at`) tại các Switch Access khu văn phòng và chi nhánh để cấp nguồn trực tiếp cho điện thoại IP (`VLAN 50`) và Access Point Wi-Fi (`VLAN 60`).
2. **Thông lượng chuyển mạch/định tuyến kèm mã hóa IPsec (*Crypto Throughput*):** Router biên `EDGE1/2` và `DR-R` phải xử lý thông suốt hàng trăm Mbps lưu lượng mã hóa **IPsec AES-256/SHA** đồng thời cho 64 chi nhánh trong tương lai mà không nghẽn CPU.
3. **Hỗ trợ chuẩn mở & Dual-Stack IPv6:** Đầy đủ `OSPFv2/v3`, `eBGP`, `RIPv2`, `IEEE 802.1Q`, `802.3ad/802.1AX LACP`, `802.1w Rapid-PVST+`; không khóa chặt tính năng vào giao thức độc quyền.
4. **Tính năng bảo mật L2/L3 phần cứng:** Hỗ trợ `DHCP Snooping`, `DAI`, `Port-Security`, `BPDU Guard`, `Extended ACL` trên TCAM và `SSHv2` RSA.
5. **Chất lượng dịch vụ (QoS phần cứng):** Hỗ trợ lập lịch hàng đợi ưu tiên **LLQ/CBWFQ** trên cổng WAN Router (`PM-WAN-QOS`) và đánh dấu/tin cậy DSCP trên Switch.
6. **Độ tin cậy (`MTBF/MTTR`) & Nguồn dự phòng:** Thiết bị lõi HQ/DR bắt buộc hỗ trợ **nguồn đôi dự phòng (Dual PSU / Hot-swap)** hoặc xếp chồng linh hoạt nhằm đạt mục tiêu Availability $\ge 99{,}95\%$.
7. **Khả năng mở rộng mô-đun (*Modularity*):** Đủ khe/cổng mở rộng để gắn thêm Access Switch hoặc Server mới tại HQ.
8. **Hiệu quả chi phí (`CAPEX / OPEX`):** Phù hợp cấu trúc phân tầng `L / M / S`, tránh đầu tư lãng phí phần cứng quá cỡ cho cửa hàng nhỏ `BR3`.
9. **Tính sẵn có & Bảo hành chính hãng tại Việt Nam:** Dễ dàng thay thế linh kiện nhanh (*MTTR* thấp) tại các tỉnh/thành phố nơi đặt chi nhánh.
10. **Mức độ tương thích kế thừa (`BR4`) & Ánh xạ kiểm chứng trên Packet Tracer 9.0.0:** Cho phép liên thông chuẩn mực với thiết bị cũ `Cisco 1941` + `2950-24` và có model tương đương trong thư viện Packet Tracer 9.0.0 để kiểm chứng toàn bộ tập lệnh CLI.

**Bảng 3.1. Ma trận trọng số tiêu chí lựa chọn thiết bị theo vai trò hạ tầng**

| STT | Tiêu chí đánh giá | Router Biên HQ / DR (`EDGE1/2`, `DR-R`) | Core L3 Switch HQ (`CORE1/2`) | Router Chi nhánh (`BR1..BR4`) | Access Switch mới (`ACC`, `SRV`, `BR*`) |
| :---: | :--- | :---: | :---: | :---: | :---: |
| **1** | Thông lượng & Crypto IPsec | **25%** | 15% *(L3 CEF)* | **20%** | 10% *(Wire-speed)* |
| **2** | Mật độ cổng & PoE+ | 10% | **20%** | 10% | **25%** |
| **3** | Chuẩn mở & Dual-Stack IPv6 | 15% | **20%** | 15% | 15% |
| **4** | Độ tin cậy & Dual PSU / Hot-swap | **15%** | **20%** | 10% | 10% |
| **5** | Bảo mật L2/L3 & QoS | **20%** | 15% | **20%** | **20%** |
| **6** | Tối ưu CAPEX/OPEX & Sẵn có | 10% | 5% | **20%** | **15%** |
| **7** | Kế thừa `BR4` & Tương thích PT 9.0.0 | 5% | 5% | 5% | 5% |
| — | **Tổng trọng số** | **100%** | **100%** | **100%** | **100%** |

> **Truy vết yêu cầu:** Bộ 10 tiêu chí lựa chọn phần cứng đáp ứng trực tiếp các mã yêu cầu **`R-HA-05`**, **`R-INH-02`**, và **`R-PERF-01`**.

---

## 3.2. Bảng So sánh & Lựa chọn Thiết bị Thương mại (Ánh xạ Packet Tracer 9.0.0)

Trong mô hình mô phỏng Packet Tracer 9.0.0 (Chương 4), thư viện thiết bị chuẩn cung cấp các model kinh điển (`2911`, `3650-24PS`, `2960-24TT`) nhằm giả lập trung thực hệ điều hành Cisco IOS CLI. Tuy nhiên, khi lập thiết kế vật lý triển khai thực tế tại Việt Nam ở Chương 3, các thiết bị mua mới được lựa chọn từ các dòng **sản phẩm thương mại hiện hành**, kèm **ánh xạ tường minh 1:1 sang model Packet Tracer 9.0.0**. Riêng 2 thiết bị kế thừa tại kho dược sáp nhập **`BR4`** (`Cisco 1941` và `Catalyst 2950-24`) giữ nguyên model thực tế hiện hữu theo đúng yêu cầu `R-INH-01`.

> **Ghi chú phân tách ranh giới sở hữu:** Ba phần tử **`ISP-A`**, **`ISP-B`** (`3650-24PS`) và **`INET-SRV`** thuộc hạ tầng của nhà mạng viễn thông và Internet công cộng; chúng chỉ hiện diện trên sơ đồ mô phỏng kiểm chứng ở Chương 4 và **không đưa vào danh mục mua sắm CAPEX của doanh nghiệp**.

**Bảng 3.2. So sánh lựa chọn thiết bị thương mại thực tế & Ánh xạ mô phỏng Packet Tracer 9.0.0**

| Vai trò & Vị trí (SL trong DN) | Các phương án thương mại so sánh | Thông số & Đánh giá ưu/nhược điểm | **Model Thương mại Chọn** | **Ánh xạ trên PT 9.0.0** | **Đáp ứng mã `R-*`** |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **1. Router Biên WAN HQ & DR** (`EDGE1`, `EDGE2`, `DR-R` — **3 chiếc**) | - **Cisco Catalyst 8200-1N-4T**<br>- Cisco ISR 4331/K9<br>- FortiGate 100F | - *C8200-1N-4T:* Thông lượng IPsec tới $1\text{ Gbps}$, 4 cổng 1G WAN/LAN, hỗ trợ IOS-XE, eBGP, OSPF, DMVPN/SD-WAN ready; giá cao hơn ISR 4331 nhưng vòng đời dài.<br>- *ISR 4331:* 3 cổng 1G, IPsec ~100–300 Mbps (lộ trình EoS).<br>- *FortiGate 100F:* NGFW rất mạnh nhưng không đồng bộ Cisco IOS/OSPF/GRE-IPsec tiêu chuẩn khóa học. | **Cisco Catalyst 8200-1N-4T** | **`Cisco 2911`** (`securityk9`, 3 cổng GE) | `R-REAL-01`, `R-HA-01`, `R-HA-02`, `R-PERF-01`, `R-PERF-03`, `R-SEC-02` |
| **2. Core Switch L3 HQ** (`CORE1`, `CORE2` — **2 chiếc**) | - **Cisco Catalyst 9300-24P/T**<br>- Cisco Catalyst 3650-24PS<br>- Aruba CX 6300M 24G | - *Cat 9300-24P:* Switching 208 Gbps, Dual Hot-swap PSU, StackWise-480, hỗ trợ đầy đủ IPv4 OSPF, IPv6 OSPFv3, HSRP, LACP, TCAM ACL lớn.<br>- *Cat 3650-24PS:* Hỗ trợ tốt nhưng đã chuyển giai đoạn EoL/EoS.<br>- *Aruba CX 6300M:* Mạnh mẽ, giá tương đương nhưng khác cú pháp quản trị tập trung so với Router biên Cisco. | **Cisco Catalyst 9300-24P** (Dual PSU) | **`Cisco 3650-24PS`** (`AC-POWER-SUPPLY`) | `R-HA-03`, `R-HA-05`, `R-SCAL-03`, `R-INH-02`, `R-INH-03`, `R-SEC-01` |
| **3. Router Chi nhánh mới** (`BR1-R1/2`, `BR2-R1/2`, `BR3-R`, `BR4-GW` — **6 chiếc**) | - **Cisco C1111-4P (ISR 1100)** *(hạng M/S/BR4)* & **C8200L-1N-4T** *(hạng L)*<br>- MikroTik RB5009UG+S+IN | - *C8200L-1N-4T (BR1):* IPsec ~500 Mbps, 4 cổng 1G, dư năng lực cho Flagship L.<br>- *ISR 1100 C1111-4P (BR2/3/4):* 2 cổng WAN (GE+SFP) + 4 cổng LAN tích hợp, IPsec ~150–250 Mbps, nhỏ gọn, giá tối ưu.<br>- *MikroTik RB5009:* Rất rẻ nhưng thiếu TACACS+ Cisco chuẩn hóa & hỗ trợ PT. | **Cisco C8200L-1N-4T** (`BR1`) & **C1111-4P** (`BR2/3/4`) | **`Cisco 2911`** (`securityk9`, 3 cổng GE) | `R-REAL-03`, `R-HA-01`, `R-HA-03`, `R-HA-04`, `R-PERF-02`, `R-SEC-02` |
| **4. Access Switch mới** (`ACC-SW1/2`, `SRV-SW`, `DR-SW`, `BR1-SW1/2`, `BR2/3/4-SW` — **9 chiếc**) | - **Cisco Catalyst 9200L-24P-4G** (PoE+) & **9200L-24T-4G** (`SRV/DR`)<br>- Cisco Catalyst 2960-X/L<br>- Aruba CX 6100 24G | - *Cat 9200L:* 24 cổng 1G + 4 uplink SFP 1G, công suất PoE+ 370W cho IP Phone & AP, hỗ trợ đầy đủ `DHCP Snooping`, `DAI`, `Port-Security`, `802.1w`, `LACP`.<br>- *2960-X/L:* Bền bỉ nhưng thế hệ cũ.<br>- *Aruba CX 6100:* Tốt ở phân khúc giá rẻ nhưng không đồng bộ quản trị Cisco. | **Catalyst 9200L-24P-4G** (7 chiếc) & **9200L-24T-4G** (2 chiếc) | **`Cisco 2960-24TT`** | `R-REAL-04`, `R-HA-03`, `R-INH-02`, `R-SEC-03`, `R-SEC-04` |
| **5. Cụm Kế thừa M&A tại `BR4`** (`BR4-LEG-R`, `BR4-LEG-SW` — **2 chiếc**) | — *(Tài sản hiện hữu sau sáp nhập, không mua mới)* | - *`Cisco 1941`:* 2 cổng GE, hỗ trợ `RIPv2`, `SSHv2`, `AAA TACACS+`, `NTP`, `Syslog`.<br>- *`Catalyst 2950-24`:* 24 cổng `10/100 Mbps`, chỉ hỗ trợ `802.1D PVST` (tách ly sau cổng L3 của `1941`). | **Giữ nguyên `Cisco 1941` & `Catalyst 2950-24`** | **`Cisco 1941`** & **`Cisco 2950-24`** | **`R-INH-01`** *(0 VNĐ mua mới)* |
| **6. Access Point Wi-Fi Khách** (`5` điểm: HQ, BR1..BR4) | - **Cisco Catalyst 9105AXI**<br>- Aruba Instant On AP22<br>- UniFi U6 Pro | - *C9105AXI:* Wi-Fi 6 (802.11ax), hỗ trợ nhiều SSID cô lập VLAN 60, cấp nguồn PoE trực tiếp từ `9200L-24P`. | **Cisco Catalyst 9105AXI** | **`AccessPoint-PT`** | `R-REAL-04`, `R-SEC-01` |
| **7. Điện thoại IP VoIP** (`HQ-PHONE1`, `BR1-PHONE1`) | - **Cisco IP Phone 7821 / 7960**<br>- Yealink SIP-T31P | - *Cisco 7821/7960:* Hỗ trợ cổng PC passthrough (`voice vlan 50` + PC `VLAN 40` trên 1 dây cáp), nhận DHCP `Option 150`, gán nhãn DSCP EF cho LLQ. | **Cisco IP Phone 7821** | **`Cisco 7960`** (`IP_PHONE_POWER_ADAPTER`) | `R-PERF-01`, `R-PERF-02`, `R-SEC-03` |
| **8. Máy chủ Doanh nghiệp** (`HQ-SRV1/2`, `DMZ-WEB`, `DR-SRV` — **4 chiếc**) | - **Dell PowerEdge R450 / R650**<br>- HPE ProLiant DL360 Gen10 | - *Dell R450 (1U):* 2×Intel Xeon Silver, 64GB RAM ECC, RAID 10 SSD, 2 nguồn Hot-swap, đủ năng lực ERP, DHCP, DNS, AAA TACACS+, Syslog và Web DMZ. | **Dell PowerEdge R450** | **`Server-PT`** | `R-REAL-02`, `R-HA-04`, `R-MGMT-01`, `R-MGMT-02` |

---

## 3.3. Sơ đồ Đi dây, Đấu nối Cổng & Bố trí Tủ Rack

### 3.3.1. Chuẩn hóa cáp vật lý và bố trí tủ Rack mẫu (`HQ`, `BR1`, `BR4`)

Hệ thống cáp cấu trúc tuân thủ chuẩn **ANSI/TIA-568**:
- **Cáp đồng Cat6 / Cat6A UTP (tối đa $100\text{ m}$):** Dùng cho toàn bộ kết nối từ Access Switch tới máy POS, cảm biến kho lạnh, IP Phone, Access Point và các patch cord trong tủ rack. Trên các thiết bị hiện đại đều hỗ trợ Auto-MDIX, tuy nhiên trong bản vẽ logic/PT quy ước rõ cáp thẳng (*Copper Straight-Through*) cho kết nối khác tầng (`Router <-> Switch`, `Switch <-> PC/Server`) và cáp chéo (*Copper Cross-Over*) cho kết nối cùng loại (`CORE1 <-> CORE2`, `BR1-SW1 <-> BR1-SW2`).
- **Cáp quang Multi-Mode OM3 / OM4 (hoặc Cat6A ngắn trong phòng máy):** Dùng cho các đường trunk `CORE1/2 <-> ACC-SW1/2, SRV-SW` khi khoảng cách giữa các tầng tại HQ vượt quá bán kính tủ rack trung tâm.
- **Bố trí tủ Rack mẫu:**
  - **Phòng máy chủ HQ (Tủ Rack 42U chuẩn):** Bố trí theo luồng lạnh–nóng gồm *Patch Panel Cat6/Fiber (trên cùng)* $\rightarrow$ `EDGE1`, `EDGE2` $\rightarrow$ `CORE1`, `CORE2` (kết nối `LACP Po1` bằng 2 sợi nhảy ngắn) $\rightarrow$ `SRV-SW` $\rightarrow$ 3 máy chủ Rack 1U (`HQ-SRV1`, `HQ-SRV2`, `DMZ-WEB`) $\rightarrow$ *UPS Online 6kVA* ở đáy tủ. Hai tủ Access tầng (`ACC-SW1` khu văn phòng/thoại và `ACC-SW2` khu IoT/Camera/Guest) đặt ở hộp kỹ thuật hành lang tầng với dây uplink kép về `CORE1` và `CORE2`.
  - **Chi nhánh Flagship `BR1` (Tủ Rack 12U) & Chi nhánh Kế thừa `BR4`:** Tại `BR4`, tủ Rack mới 12U chứa `BR4-GW` và `BR4-SW` đặt cạnh tủ hiện hữu của kho dược cũ chứa `BR4-LEG-R (1941)` và `BR4-LEG-SW (2950-24)`; hai tủ chỉ liên kết bằng **duy nhất 1 sợi dây nhảy đồng Cat6** từ `BR4-SW Gi0/2` (`VLAN 49`) sang `BR4-LEG-R Gi0/0`, giúp thi công tích hợp dưới $30\text{ phút}$ mà không phải kéo lại bất kỳ sợi cáp kho lạnh nào!

```mermaid
flowchart TB
    subgraph RACK_HQ["Tu Rack Trung tam HQ 42U"]
        PP["Patch Panel 48-port Cat6 & ODF Quang"]
        ED["EDGE1 & EDGE2 2911 / C8200"]
        CR["CORE1 & CORE2 3650 / C9300 LACP Po1"]
        SW["SRV-SW 2960 / C9200L-24T"]
        SV["HQ-SRV1 | HQ-SRV2 | DMZ-WEB Dell R450 1U"]
        UP["UPS Online 6kVA & Thanh nguon PDU kep"]
        PP --- ED --- CR --- SW --- SV --- UP
    end

    subgraph RACK_BR4["Chi nhanh BR4: Tich hop Tu Moi 12U & Tu Cu"]
        NEW["Tu Moi 12U: BR4-GW + BR4-SW + UPS 2kVA"]
        OLD["Tu Cu Ke thua: BR4-LEG-R 1941 + BR4-LEG-SW 2950"]
        NEW ---|"1 day nhay Cat6 duy nhat\nBR4-SW Gi0/2 VLAN49 <-> BR4-LEG-R Gi0/0"| OLD
    end
```

*Hình 3.1. Mô hình bố trí Tủ Rack 42U tại Trụ sở chính HQ và Tủ tích hợp Brownfield tại `BR4`.*

### 3.3.2. Ma trận đấu nối cổng vật lý toàn hệ thống (64 liên kết)

Bảng 3.3 dưới đây tổng hợp đầy đủ toàn bộ **64 liên kết vật lý có dây** trên mô hình thiết kế `v2` (đã cập nhật **Bản vá #2**: chuyển `BR4-OFF1` về `BR4-SW Fa0/11` thuộc `VLAN 40` và `BR4-AP-GUEST` về `BR4-SW Fa0/15` thuộc `VLAN 60`), cộng thêm 5 liên kết không dây Wi-Fi `Pharma-Guest` tới các `TabletPC-PT`:

**Bảng 3.3. Bảng đấu nối cổng vật lý chi tiết toàn hệ thống (`64` liên kết có dây)**

| Nhóm / Site | STT | Thiết bị & Cổng Đầu A | Thiết bị & Cổng Đầu B | Mục đích / VLAN / Subnet |
| :--- | :---: | :--- | :--- | :--- |
| **Biên ISP & Internet** (`14` liên kết) | `1–2` | `ISP-A Gi1/0/8` / `ISP-A Gi1/0/7` | `INET-SRV Fa0` / `ISP-B Gi1/0/7` | Public `8.8.8.0/24`; eBGP Peering `192.0.2.0/30` |
| — | `3–8` | `ISP-A Gi1/0/1..6` | `EDGE1 Gi0/0`, `BR1-R1 Gi0/0`, `BR2-R1 Gi0/0`, `BR3-R Gi0/0`, `BR4-GW Gi0/0`, `DR-R Gi0/0` | Đường truyền WAN chính `ISP-A` (`203.0.113.{0,4,8,12,16,20}/30`) |
| — | `9–14` | `ISP-B Gi1/0/1..6` | `EDGE2 Gi0/0`, `DR-R Gi0/1`, `BR1-R2 Gi0/0`, `BR2-R2 Gi0/0`, `BR3-R Gi0/1`, `BR4-GW Gi0/1` | Đường truyền WAN dự phòng `ISP-B` (`198.51.100.{0,4,8,12,16,20}/30`) |
| **HQ Core–Edge & LACP** (`6` liên kết) | `15–18` | `EDGE1 Gi0/1-2`, `EDGE2 Gi0/1-2` | `CORE1 Gi1/0/1-2`, `CORE2 Gi1/0/1-2` | 4 đường P2P `10.254.0.{0,4,8,12}/30` (`OSPF Area 0`) |
| — | `19–20` | `CORE1 Gi1/0/23`, `Gi1/0/24` | `CORE2 Gi1/0/23`, `Gi1/0/24` | Cặp cáp chéo `LACP Port-Channel 1` (`VLAN 15..99`) |
| **HQ Core–Access** (`6` liên kết) | `21–26` | `CORE1 Gi1/0/3..5`, `CORE2 Gi1/0/3..5` | `ACC-SW1 Gi0/1-2`, `ACC-SW2 Gi0/1-2`, `SRV-SW Gi0/1-2` | Trunk 802.1Q kép dự phòng xuống 3 Switch Access HQ |
| **HQ Đầu cuối & Server** (`9` liên kết) | `27–29` | `ACC-SW1 Fa0/1, Fa0/2, Fa0/11` | `HQ-ADMIN-PC`, `HQ-OFF-PC1`, `HQ-PHONE1` | `VLAN 40` (`OFFICE`), `VLAN 40+50` (`VOIP`) |
| — | `30–32` | `ACC-SW2 Fa0/1, Fa0/7, Fa0/13` | `HQ-IOT-GW`, `HQ-CAM1`, `HQ-AP-GUEST` | `VLAN 30` (`IOT`), `VLAN 70` (`CAM`), `VLAN 60` (`GUEST`) |
| — | `33–35` | `SRV-SW Fa0/1, Fa0/2, Fa0/9` | `HQ-SRV1`, `HQ-SRV2`, `DMZ-WEB` | `VLAN 20` (`Fa0/1` bật **Snooping Trust**), `VLAN 15` (`DMZ`) |
| **Site DR** (`2` liên kết) | `36–37` | `DR-R Gi0/2` / `DR-SW Fa0/1` | `DR-SW Gi0/1` / `DR-SRV Fa0` | Trunk `VLAN 20, 99` (`10.11.x.0/24`); `DR-SRV` (`10.11.20.10`) |
| **Chi nhánh `BR1` (L)** (`9` liên kết) | `38–41` | `BR1-R1 Gi0/1`, `BR1-R2 Gi0/1`, `BR1-SW1 Fa0/23-24` | `BR1-SW1 Gi0/1`, `BR1-SW2 Gi0/1`, `BR1-SW2 Fa0/23-24` | Trunk 9 VLAN + cặp cáp chéo `LACP Port-Channel 1` |
| — | `42–46` | `BR1-SW1 Fa0/1,5,11`, `BR1-SW2 Fa0/5,9` | `BR1-POS1`, `BR1-COLD1`, `BR1-PHONE1`, `BR1-OFF1`, `BR1-AP-GUEST` | `VLAN 10`, `31`, `40+50`, `40`, `60` |
| **Chi nhánh `BR2` (M)** (`5` liên kết) | `47–51` | `BR2-R1/R2 Gi0/1`, `BR2-SW Fa0/1,11,15` | `BR2-SW Gi0/1-2`, `BR2-POS1`, `BR2-OFF1`, `BR2-AP-GUEST` | Trunk kép 9 VLAN + `VLAN 10`, `40`, `60` |
| **Chi nhánh `BR3` (S)** (`5` liên kết) | `52–56` | `BR3-R Gi0/2`, `BR3-SW Fa0/1,5,11,15` | `BR3-SW Gi0/1`, `BR3-POS1`, `BR3-COLD1`, `BR3-OFF1`, `BR3-AP-GUEST` | Trunk 9 VLAN + `VLAN 10`, `31`, `40`, `60` |
| **Chi nhánh `BR4` (M&A)** (`8` liên kết) | `57–59` | `BR4-GW Gi0/2`, `BR4-SW Gi0/2`, `BR4-LEG-R Gi0/1` | `BR4-SW Gi0/1`, `BR4-LEG-R Gi0/0`, `BR4-LEG-SW Fa0/24` | Trunk 9 VLAN + `VLAN 49` (`192.168.49.0/30`) + Trunk `40,41` cũ |
| — | `60–64` | `BR4-SW Fa0/1, Fa0/11, Fa0/15`, `BR4-LEG-SW Fa0/1,13` | `BR4-POS1`, **`BR4-OFF1`**, **`BR4-AP-GUEST`**, `BR4-LEG-PC1`, `BR4-LEG-COLD1` | `VLAN 10`, **`40` (`Fa0/11`)**, **`60` (`Fa0/15`)** + Kho cũ `.40.50`, `.41.50` |

> *(Ngoài 64 liên kết có dây trên, 5 máy tính bảng khách `HQ/BR1/BR2/BR3/BR4-GUEST-TAB` kết nối không dây tới 5 `AccessPoint-PT` qua SSID `Pharma-Guest`.)*

> **Truy vết yêu cầu:** Thiết kế đi dây, bố trí tủ rack và ma trận 64 liên kết vật lý đáp ứng trực tiếp các mã yêu cầu **`R-REAL-04`**, **`R-HA-03`**, và **`R-INH-01`**.

---

## 3.4. Dự toán Chi phí Đầu tư (`CAPEX`) & Vận hành (`OPEX`)

### 3.4.1. Công thức Tổng chi phí sở hữu (`TCO`) và Lợi ích Kế thừa (`BR4`)

Tổng chi phí sở hữu trong thời gian vận hành $T$ tháng (khảo sát $T = 12\text{ tháng}$ và $T = 36\text{ tháng}$) bao gồm chi phí mua sắm đầu tư ban đầu (**CAPEX**) cho **20 thiết bị mạng mới** (không tính `ISP-A/B` của nhà mạng, ghi **0 VNĐ** cho 2 thiết bị kế thừa `BR4`), **4 máy chủ doanh nghiệp**, AP/IP Phone đại diện và hạ tầng tủ rack/UPS/cáp, cộng với chi phí thuê bao hàng tháng (**OPEX**) cho **12 đường truyền Internet doanh nghiệp** (6 sites $\times$ 2 ISP):

$$\text{TCO}_{T\text{ tháng}} = \sum_{i \in \text{New}} Q_i \cdot P_{\text{CAPEX}, i} + \underbrace{0}_{\text{BR4 Legacy}} + C_{\text{Install/Rack/UPS}} + T \cdot \sum_{s=1}^{6} \left( C_{\text{ISP-A}, s} + C_{\text{ISP-B}, s} \right)$$

Khoản tiết kiệm trực tiếp từ **Tính Kế thừa (`BR4`)** được định lượng theo công thức:

$$\text{Tiết kiệm Kế thừa (BR4)} = P_{\text{Router mới}} + P_{\text{Switch mới}} - C_{\text{Tích hợp L3}}$$

> **Lưu ý về nguồn đơn giá:** Các đơn giá phần cứng Cisco/Dell và gói cước FTTH/DIA doanh nghiệp trong Bảng 3.4a–b là **mức giá tham khảo thị trường Việt Nam tại thời điểm lập báo cáo** phục vụ hoạch định ngân sách (chưa bao gồm chi phí máy tính PC/POS/Camera vốn thuộc ngân sách thiết bị đầu cuối IT/Bán lẻ). Khi đấu thầu triển khai thực tế cần lấy báo giá chính thức có chiết khấu dự án từ nhà phân phối ủy quyền.

### 3.4.2. Bảng dự toán chi tiết CAPEX, OPEX và Tổng hợp TCO

**Bảng 3.4a. Bảng dự toán Chi phí Đầu tư Ban đầu (CAPEX Hạ tầng Mạng & Máy chủ)**

| STT | Hạng mục & Vị trí trong mô hình | Model Thương mại chọn | Ánh xạ PT 9.0.0 | SL | Đơn giá tham khảo (VNĐ) | Thành tiền (VNĐ) | Đáp ứng mã `R-*` |
| :---: | :--- | :--- | :--- | :---: | :---: | :---: | :--- |
| **1** | Router biên HQ & DR (`EDGE1`, `EDGE2`, `DR-R`) | Cisco Catalyst 8200-1N-4T | `Cisco 2911` | $3$ | $68.000.000$ | $204.000.000$ | `R-REAL-01`, `R-HA-02`, `R-SEC-02` |
| **2** | Core Switch L3 HQ (`CORE1`, `CORE2` + Dual PSU) | Cisco Catalyst 9300-24P | `Cisco 3650-24PS` | $2$ | $135.000.000$ | $270.000.000$ | `R-HA-03`, `R-SCAL-03`, `R-INH-03` |
| **3** | Router chi nhánh hạng L (`BR1-R1`, `BR1-R2`) | Cisco Catalyst 8200L-1N-4T | `Cisco 2911` | $2$ | $42.000.000$ | $84.000.000$ | `R-HA-01`, `R-HA-03`, `R-PERF-02` |
| **4** | Router chi nhánh hạng M/S/BR4 (`BR2-R1/2`, `BR3-R`, `BR4-GW`) | Cisco C1111-4P (ISR 1100) | `Cisco 2911` | $4$ | $24.000.000$ | $96.000.000$ | `R-REAL-03`, `R-HA-04`, `R-SCAL-03` |
| **5** | Access Switch PoE+ (`ACC-SW1/2`, `BR1-SW1/2`, `BR2/3/4-SW`) | Cisco Catalyst 9200L-24P-4G | `Cisco 2960-24TT` | $7$ | $36.000.000$ | $252.000.000$ | `R-REAL-04`, `R-SEC-03`, `R-SEC-04` |
| **6** | Access Switch Server/DR non-PoE (`SRV-SW`, `DR-SW`) | Cisco Catalyst 9200L-24T-4G | `Cisco 2960-24TT` | $2$ | $26.000.000$ | $52.000.000$ | `R-REAL-04`, `R-HA-05`, `R-SEC-03` |
| **7** | **Router kế thừa `BR4` (`BR4-LEG-R`)** | **Cisco 1941 (Tài sản M&A)** | `Cisco 1941` | $1$ | **`0`** | **`0`** | **`R-INH-01`** *(Tiết kiệm 24 triệu)* |
| **8** | **Switch kế thừa `BR4` (`BR4-LEG-SW`)** | **Cisco Catalyst 2950-24 (M&A)** | `Cisco 2950-24` | $1$ | **`0`** | **`0`** | **`R-INH-01`** *(Tiết kiệm 26 triệu)* |
| **9** | Máy chủ Doanh nghiệp (`HQ-SRV1/2`, `DMZ-WEB`, `DR-SRV`) | Dell PowerEdge R450 | `Server-PT` | $4$ | $75.000.000$ | $300.000.000$ | `R-REAL-02`, `R-HA-04`, `R-MGMT-01/02` |
| **10** | Access Point Wi-Fi Khách (`HQ`, `BR1..BR4`) | Cisco Catalyst 9105AXI | `AccessPoint-PT` | $5$ | $11.000.000$ | $55.000.000$ | `R-REAL-04`, `R-SEC-01` |
| **11** | Điện thoại IP đại diện (`HQ-PHONE1`, `BR1-PHONE1`) | Cisco IP Phone 7821 | `Cisco 7960` | $2$ | $4.500.000$ | $9.000.000$ | `R-PERF-01`, `R-PERF-02` |
| **12** | Hạ tầng phụ trợ (Tủ Rack 42U/12U, UPS Online, Patch Panel, Cáp Cat6/OM3, Công lắp đặt) | Trọn gói 6 site | — | $1$ | $145.000.000$ | $145.000.000$ | `R-HA-05`, `R-INH-01` |
| — | **TỔNG CỘNG CAPEX (Loại trừ `ISP-A/B`, `INET-SRV`)** | **22 TB mạng (20 mới + 2 cũ) + 4 Server + 7 đầu cuối/AP** | — | — | — | **`1.467.000.000`** | — |

**Bảng 3.4b. Bảng dự toán Chi phí Vận hành (OPEX 12 đường truyền) và Tổng hợp TCO 12 / 36 tháng**

| Site | Gói đường truyền `ISP-A` + `ISP-B` (khớp Bảng 1.4c) | Số đường | Đơn giá/đường/tháng (VNĐ) | Tổng OPEX/tháng (VNĐ) | Tổng OPEX/năm (VNĐ) | Đáp ứng mã `R-*` |
| :--- | :--- | :---: | :---: | :---: | :---: | :--- |
| **`HQ`** | 2 kênh FTTH/DIA Doanh nghiệp $\ge 100\text{ Mbps}$ cam kết | $2$ | $3.500.000$ | $7.000.000$ | $84.000.000$ | `R-REAL-01`, `R-HA-01` |
| **`DR`** | 2 kênh FTTH/DIA Doanh nghiệp $50\text{ Mbps}$ | $2$ | $2.200.000$ | $4.400.000$ | $52.800.000$ | `R-HA-01`, `R-HA-02` |
| **`BR1` (L)** | 2 kênh FTTH Doanh nghiệp $50\text{ Mbps}$ | $2$ | $1.800.000$ | $3.600.000$ | $43.200.000$ | `R-HA-01`, `R-PERF-01` |
| **`BR2` (M)** | 2 kênh FTTH Doanh nghiệp $30\text{ Mbps}$ | $2$ | $1.200.000$ | $2.400.000$ | $28.800.000$ | `R-HA-01`, `R-PERF-01` |
| **`BR3` (S)** | 2 kênh FTTH Doanh nghiệp $20\text{ Mbps}$ | $2$ | $800.000$ | $1.600.000$ | $19.200.000$ | `R-HA-01`, `R-PERF-01` |
| **`BR4` (M&A)** | 2 kênh FTTH Doanh nghiệp $30\text{ Mbps}$ | $2$ | $1.200.000$ | $2.400.000$ | $28.800.000$ | `R-HA-01`, `R-INH-01` |
| — | **Tổng OPEX đường truyền (12 kênh / 6 sites)** | **$12$** | — | **`21.400.000`** | **`256.800.000`** | — |
| — | **Tổng chi phí sở hữu $\text{TCO}_{12\text{ tháng}}$ ($\text{CAPEX} + 12 \times \text{OPEX}$)** | — | — | — | **`1.723.800.000`** | — |
| — | **Tổng chi phí sở hữu $\text{TCO}_{36\text{ tháng}}$ ($\text{CAPEX} + 36 \times \text{OPEX}$)** | — | — | — | **`2.237.400.000`** | — |

### 3.4.3. Định lượng Lợi ích Kinh tế của Tính Kế thừa (`BR4`) và Phân tầng Chi nhánh (`L/M/S`)

1. **Giá trị kinh tế trực tiếp từ Tính Kế thừa tại `BR4` (`R-INH-01`):** Thay vì loại bỏ hoàn toàn cặp thiết bị kho dược cũ và mua mới $1$ Router (`24.000.000 VNĐ`) + $1$ Switch non-PoE (`26.000.000 VNĐ`), doanh nghiệp chỉ tốn chi phí dây nhảy Cat6 và nhân công cấu hình tích hợp L3 (`~2.000.000 VNĐ`, đã nằm trong gói thi công), thu về khoản **tiết kiệm trực tiếp lên tới $48.000.000\text{ VNĐ}$** ngay tại 1 chi nhánh sáp nhập và **triệt tiêu thời gian ngừng hoạt động kho lạnh trong giai đoạn chuyển đổi**.
2. **Giá trị kinh tế từ mô hình phân tầng `L / M / S` (`R-SCAL-03`):** Nếu áp đặt rập khuôn cấu hình Flagship `BR1` ($2 \times 42\text{ triệu} + 2 \times 36\text{ triệu} = 156\text{ triệu/chi nhánh}$) cho cả 3 chi nhánh `BR2`, `BR3`, `BR4`, tổng CAPEX phần cứng cho 3 site này sẽ lên tới **$468.000.000\text{ VNĐ}$**. Nhờ phân tầng hợp lý (`BR2` $84\text{ triệu}$, `BR3` $60\text{ triệu}$, `BR4` $60\text{ triệu}$ = **$204.000.000\text{ VNĐ}$**), chuỗi tiết kiệm được **$264.000.000\text{ VNĐ}$** ($56{,}4\%$ chi phí thiết bị chi nhánh). Khi nhân rộng lên quy mô **64 chi nhánh** (chủ yếu hạng M và S), chiến lược phân tầng giúp tiết kiệm hàng chục tỷ đồng vốn đầu tư ban đầu mà vẫn bảo đảm $100\%$ yêu cầu sẵn sàng và bảo mật.

---

# CHƯƠNG 4. MÔ PHỎNG, KIỂM CHỨNG VÀ QUẢN TRỊ

Chương 4 trình bày quá trình hiện thực hóa thiết kế vào môi trường mô phỏng lai (*Hybrid Simulation*), gồm: (1) xây dựng và chuẩn hóa toàn bộ **57 thiết bị / 64 liên kết** trên **Cisco Packet Tracer 9.0.0** (sau khi áp dụng đồng bộ 5 bản vá kiểm toán), (2) trích đoạn cấu hình CLI chuẩn, (3) kịch bản nghiệm thu **12 Test Cases (`T1..T12`)** cho Control Plane & Security kết hợp **mô phỏng định lượng Data Plane và tối ưu thuật toán với `ns-3`**, và (4) quy trình quản trị vận hành FCAPS cùng hướng dẫn nhân bản nhanh chi nhánh mới từ `BR5` đến `BR64`.

---

## 4.1. Môi trường Mô phỏng & Cấu trúc Mô hình Thực nghiệm (`Packet Tracer 9.0.0`)

### 4.1.1. Công cụ, Quy mô đầy đủ và Chiến lược Mô phỏng Lai

Hệ thống sử dụng **hai lớp mô phỏng bổ trợ nhau** để khắc phục giới hạn cố hữu của từng công cụ:
- **Cisco Packet Tracer 9.0.0** ([Pharma_Enterprise_Network_v2.pkt](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Package_1_Cisco_PacketTracer/Pharma_Enterprise_Network_v2.pkt)): Mô hình được dựng tự động hoàn toàn bằng mã script ES5 ([build_pharma_v2.js](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Package_1_Cisco_PacketTracer/build_pharma_v2.js)) và đồng bộ cập nhật trực tiếp 5 bản vá qua [patch_hotfix_v2.js](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Package_1_Cisco_PacketTracer/patch_hotfix_v2.js). Toàn bộ **7 phân khu** (`Internet/ISP`, `HQ`, `DR`, `BR1`, `BR2`, `BR3`, `BR4`) được triển khai **đầy đủ 100%, không cắt bỏ chi nhánh**, gồm **57 thiết bị** (**24** thiết bị mạng, **5** máy chủ, **28** thiết bị đầu cuối đại diện) đấu nối qua **64 liên kết vật lý** (cộng 5 kết nối Wi-Fi `Pharma-Guest`).
- **Trình mô phỏng `ns-3` (`Digital Twin WAN` 10 vai trò) & Bộ mô phỏng sự kiện rời rạc Python** (trong thư mục `ns3_simulation\`): Kiểm chứng định lượng tầng Data Plane (nghẽn hàng đợi *Bufferbloat*, *Sojourn Time*, *Jitter/Loss* VoIP, suy hao ngẫu nhiên/cụm và hiệu quả tối ưu `FQ-CoDel`/`COBALT`, `TCP BBR`) mà Packet Tracer 9.0.0 không mô phỏng vật lý được ở tốc độ nhiều Mbps.

### 4.1.2. Các điều chỉnh tương thích Cisco Packet Tracer 9.0.0 và Đơn giản hóa có kiểm soát

Trong quá trình dựng và kiểm thử cú pháp CLI trên Cisco Packet Tracer 9.0.0, mô hình đã chuẩn hóa 7 điểm kỹ thuật sau:
1. **Lắp nguồn cho Switch `3650-24PS`:** Gắn module **`AC-POWER-SUPPLY`** vào khe nguồn cho cả 4 thiết bị `ISP-A`, `ISP-B`, `CORE1`, `CORE2`; gắn **`IP_PHONE_POWER_ADAPTER`** cho `HQ-PHONE1` và `BR1-PHONE1` (`7960`).
2. **Kích hoạt gói bảo mật `securityk9` trên 9 Router `2911`:** Chạy `license boot module c2900 technology-package securityk9` $\rightarrow$ `write memory` $\rightarrow$ `reload` trước khi nạp khối cấu hình IPsec/crypto map (`EDGE1/2`, `DR-R`, `BR1-R1/2`, `BR2-R1/2`, `BR3-R`, `BR4-GW`).
3. **Tối ưu cú pháp IPSec/NAT/Trunking cho PT 9.0.0:** Bỏ lệnh `mode transport` trong `crypto ipsec transform-set`; tách rõ `ip nat inside`/`outside` không dùng `route-map`; trên `3650` luôn khai báo `switchport trunk encapsulation dot1q` trước `switchport mode trunk` và trước `channel-group 1 mode active`; tách `crypto key generate rsa` thành 2 dòng (`1024`).
4. **Tắt DHCP Snooping Option 82:** Bật `no ip dhcp snooping information option` trên mọi Switch `2960` để không làm rớt gói DHCP Relay (`ip helper-address`) và Local DHCP.
5. **Tương thích thiết bị kế thừa `2950-24` (`BR4-LEG-SW`):** Dùng `spanning-tree mode pvst` (`2950-24` không hỗ trợ `rapid-pvst`) và không gõ lệnh `switchport trunk encapsulation dot1q`.
6. **Đơn giản hóa có kiểm soát ở lớp đầu cuối:** Tại mỗi site, mô hình đặt 1–2 thiết bị đầu cuối đại diện cho từng VLAN nghiệp vụ (`POS1`, `COLD1`, `OFF1`, `IOT-GW`, `CAM1`, `PHONE1`, `AP-GUEST + TabletPC`) thay vì hàng chục máy trạm giống nhau để tối ưu hiệu năng mô phỏng mà vẫn kiểm chứng trọn vẹn VLAN, ACL, NAT và định tuyến.
7. **Giới hạn CallManager & HSRP IPv6 trên PT:** Hai IP Phone `7960` kiểm chứng nhận đúng IP `VLAN 50` và `Option 150 TFTP = 10.10.20.10` (chưa dựng `telephony-service`); `HQ-SRV1` và `HQ-ADMIN-PC` dùng IPv6 gateway tĩnh trỏ `CORE1` (`::2`) do PT hạn chế HSRP IPv6 trên `3650`.

```mermaid
flowchart TD
    INET["1. Phan khu Internet\nISP-A AS100 | ISP-B AS200 | INET-SRV 8.8.8.8\n3 thiet bi | eBGP 192.0.2.0/30"] --- HQ["2. Tru so chinh HQ AS65001\nEDGE1/2 + CORE1/2 + ACC-SW1/2 + SRV-SW\nHQ-SRV1/2 + DMZ-WEB + 7 Dau cuoi\n17 thiet bi | Area 0 + IPv6 OSPFv3"]
    INET --- DR["3. Trung tam Du phong DR AS65002\nDR-R Dual-ISP + DR-SW + DR-SRV\n3 thiet bi | Dual-DCI + Hub 3"]
    INET --- BR1["4. Chi nhanh BR1 Flagship L\nBR1-R1/2 + BR1-SW1/2 LACP + 6 Dau cuoi\n10 thiet bi | Area 11 | 10.100.0.0/22"]
    INET --- BR2["5. Chi nhanh BR2 Chuan M\nBR2-R1/2 + BR2-SW + 4 Dau cuoi\n7 thiet bi | Area 12 | 10.100.4.0/22"]
    INET --- BR3["6. Chi nhanh BR3 Nho S\nBR3-R + BR3-SW + 5 Dau cuoi\n7 thiet bi | Area 13 | 10.100.8.0/22"]
    INET --- BR4["7. Chi nhanh BR4 Ke thua M&A\nBR4-GW + BR4-SW + BR4-LEG-R 1941 + BR4-LEG-SW 2950\n+ 4 Dau cuoi moi + 2 May tinh cu\n10 thiet bi | Area 14 <-> RIPv2"]
```

*Hình 4.1. Cấu trúc toàn cảnh mô hình thực nghiệm 57 thiết bị / 64 liên kết trên Cisco Packet Tracer 9.0.0.*

**Bảng 4.1. Phân bổ toàn bộ 57 thiết bị mô phỏng theo 7 phân khu (`build_pharma_v2.js`)**

| Phân khu | Thiết bị mạng (`24`) | Máy chủ (`5`) | Thiết bị đầu cuối đại diện (`28`) | Tổng (`57`) |
| :--- | :--- | :--- | :--- | :---: |
| **1. Internet / ISP** | `ISP-A`, `ISP-B` (`3650-24PS`) | `INET-SRV` (`8.8.8.8`) | — | **$3$** |
| **2. Trụ sở chính HQ** | `EDGE1`, `EDGE2` (`2911`); `CORE1`, `CORE2` (`3650`); `ACC-SW1`, `ACC-SW2`, `SRV-SW` (`2960`) | `HQ-SRV1` (`10.10.20.10`), `HQ-SRV2` (`.11`), `DMZ-WEB` (`10.10.15.10`) | `HQ-ADMIN-PC`, `HQ-OFF-PC1`, `HQ-IOT-GW`, `HQ-CAM1` (`PC-PT`); `HQ-PHONE1` (`7960`); `HQ-AP-GUEST` (`AP-PT`); `HQ-GUEST-TAB` (`TabletPC`) | **$17$** |
| **3. Site Dự phòng DR** | `DR-R` (`2911`), `DR-SW` (`2960`) | `DR-SRV` (`10.11.20.10`) | — | **$3$** |
| **4. Chi nhánh `BR1` (L)** | `BR1-R1`, `BR1-R2` (`2911`); `BR1-SW1`, `BR1-SW2` (`2960`) | — | `BR1-POS1`, `BR1-COLD1`, `BR1-OFF1` (`PC-PT`); `BR1-PHONE1` (`7960`); `BR1-AP-GUEST` (`AP-PT`); `BR1-GUEST-TAB` (`TabletPC`) | **$10$** |
| **5. Chi nhánh `BR2` (M)** | `BR2-R1`, `BR2-R2` (`2911`); `BR2-SW` (`2960`) | — | `BR2-POS1`, `BR2-OFF1` (`PC-PT`); `BR2-AP-GUEST` (`AP-PT`); `BR2-GUEST-TAB` (`TabletPC`) | **$7$** |
| **6. Chi nhánh `BR3` (S)** | `BR3-R` (`2911`), `BR3-SW` (`2960`) | — | `BR3-POS1`, `BR3-COLD1`, `BR3-OFF1` (`PC-PT`); `BR3-AP-GUEST` (`AP-PT`); `BR3-GUEST-TAB` (`TabletPC`) | **$7$** |
| **7. Chi nhánh `BR4` (M&A)** | `BR4-GW` (`2911`), `BR4-SW` (`2960`), `BR4-LEG-R` (`1941`), `BR4-LEG-SW` (`2950-24`) | — | `BR4-POS1`, `BR4-OFF1`, `BR4-LEG-PC1`, `BR4-LEG-COLD1` (`PC-PT`); `BR4-AP-GUEST` (`AP-PT`); `BR4-GUEST-TAB` (`TabletPC`) | **$10$** |

> **Truy vết yêu cầu:** Mô hình thực nghiệm 57 thiết bị / 64 liên kết trên PT 9.0.0 đáp ứng trực tiếp các mã yêu cầu **`R-REAL-01..04`** và **`R-INH-01`**.

---

## 4.2. Triển khai Cấu hình Trọng tâm (Sau 5 Bản vá Kỹ thuật)

Toàn bộ cấu hình CLI của 24 thiết bị mạng đã được đồng bộ nhất quán 100% giữa thư mục [configs_v2](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Package_1_Cisco_PacketTracer/configs_v2), tệp [PT_cau_hinh_chi_tiet_v2.txt](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Package_1_Cisco_PacketTracer/PT_cau_hinh_chi_tiet_v2.txt) và [build_pharma_v2.js](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Package_1_Cisco_PacketTracer/build_pharma_v2.js). Dưới đây là 6 trích đoạn cấu hình cốt lõi đại diện (toàn văn 24 file xem tại Phụ lục B):

### 4.2.1. VLAN, `LACP Po1`, `Rapid-PVST+` & HSRP Interface Tracking (`CORE1`)
- **Mục đích (`R-HA-03`, `R-INH-02`):** Đồng bộ STP Root Primary trùng HSRP Active (`115` track cả 2 uplink `Gi1/0/1` và `Gi1/0/2`), ghép `LACP Po1` với `CORE2` (khai báo `dot1q` trước `channel-group` chuẩn PT 9.0.0 trên `3650`).

```ios
! Trích từ configs_v2/CORE1.txt
spanning-tree mode rapid-pvst
spanning-tree vlan 15,20,40,99 root primary
spanning-tree vlan 30,50,60,70 root secondary
interface range GigabitEthernet1/0/23 - 24
 switchport trunk encapsulation dot1q
 switchport mode trunk
 channel-group 1 mode active
interface Port-channel1
 switchport trunk encapsulation dot1q
 switchport mode trunk
 switchport trunk allowed vlan 15,20,30,40,50,60,70,99
interface Vlan20
 ip address 10.10.20.2 255.255.255.0
 ipv6 address 2001:DB8:10:20::2/64
 ipv6 ospf 6 area 0
 standby 20 ip 10.10.20.1
 standby 20 priority 115
 standby 20 preempt
 standby 20 track GigabitEthernet1/0/1
 standby 20 track GigabitEthernet1/0/2
```
- *Lệnh xác minh:* `show standby brief`, `show etherchannel summary`, `show spanning-tree root`.

### 4.2.2. eBGP Internet, Public PI & GRE over IPsec Dual-Hub (`EDGE1`, `ISP-A`)
- **Mục đích (`R-REAL-01`, `R-HA-01`, `R-PERF-03`, `R-SEC-02`):** Tách miền eBGP Internet (`AS 100/200`), quảng bá khối Public PI `45.120.88.0/28` (không rò rỉ `10/8`), dựng đường hầm GRE/IPsec (`AES-256/SHA/DH5`), khóa tuyến tĩnh `/32` và chống phân mảnh bằng `ip mtu 1400` + `ip tcp adjust-mss 1360`.

```ios
! Trích từ configs_v2/EDGE1.txt
crypto isakmp policy 10
 encryption aes 256
 hash sha
 authentication pre-share
 group 5
crypto isakmp key Pharma@2026 address 203.0.113.22
crypto ipsec transform-set TS esp-aes 256 esp-sha-hmac
ip access-list extended VPN-BR1
 permit gre host 203.0.113.2 host 203.0.113.6
crypto map CMAP-A 20 ipsec-isakmp
 set peer 203.0.113.6
 set transform-set TS
 match address VPN-BR1
interface Tunnel101
 ip address 172.16.1.1 255.255.255.252
 ip nat inside
 ip mtu 1400
 ip tcp adjust-mss 1360
 tunnel source GigabitEthernet0/0
 tunnel destination 203.0.113.6
 ip ospf cost 10
 ip ospf hello-interval 3
 ip ospf dead-interval 9
ip route 203.0.113.6 255.255.255.255 203.0.113.1
ip route 45.120.88.0 255.255.255.240 Null0
router bgp 65001
 bgp router-id 10.255.0.1
 neighbor 203.0.113.1 remote-as 100
 network 45.120.88.0 mask 255.255.255.240
```
- *Lệnh xác minh:* `show ip bgp summary`, `show crypto isakmp sa`, `show crypto ipsec sa`.

### 4.2.3. OSPF Multi-Area, ABR `/22` & Tích hợp Kế thừa `BR4` (gồm Bản vá #3)
- **Mục đích (`R-SCAL-02`, `R-HA-02`, `R-INH-01`):** Tách `Area 11..14` kèm `area range /22` chống Blackhole/Spoke-Transit; trên `BR4-GW` thực hiện Mutual Redistribution `RIPv2 <-> OSPF` có lọc `ACL 49` và bổ sung **`network 192.168.49.0 0.0.0.3 area 14`** (Bản vá #3) để HQ/DR có đường hồi đáp về `BR4-LEG-R` (`192.168.49.2`).

```ios
! Trích từ configs_v2/EDGE1.txt (ABR Area 11..14)
router ospf 1
 router-id 10.255.0.1
 area 11 range 10.100.0.0 255.255.252.0
 area 12 range 10.100.4.0 255.255.252.0
 area 13 range 10.100.8.0 255.255.252.0
 area 14 range 10.100.12.0 255.255.252.0
 default-information originate metric 10

! Trích từ configs_v2/BR4-GW.txt (ASBR Area 14 <-> RIPv2 + Bản vá #3)
access-list 49 permit 192.168.40.0 0.0.1.255
router ospf 1
 router-id 10.255.4.1
 network 10.255.4.1 0.0.0.0 area 14
 network 10.100.12.0 0.0.3.255 area 14
 network 192.168.49.0 0.0.0.3 area 14
 redistribute rip subnets metric 20
 distribute-list 49 out rip
 passive-interface default
 no passive-interface Tunnel1
 no passive-interface Tunnel2
 no passive-interface Tunnel3
router rip
 version 2
 no auto-summary
 network 192.168.49.0
 redistribute ospf 1 metric 2
 default-information originate
 passive-interface default
 no passive-interface GigabitEthernet0/2.49
```
- *Lệnh xác minh:* `show ip ospf neighbor`, `show ip route ospf`, `show ip route rip`.

### 4.2.4. Dual-Stack IPv6 & `OSPFv3` tại Lõi HQ (`CORE1`, `CORE2`)
- **Mục đích (`R-INH-03`):** Triển khai song song địa chỉ IPv6 `2001:DB8:10::/48` và `ipv6 router ospf 6` (`Area 0`) qua `Vlan99` giữa `CORE1` và `CORE2`.

```ios
! Trích từ configs_v2/CORE1.txt
ipv6 unicast-routing
interface Loopback0
 ipv6 address 2001:DB8:10:255::11/128
 ipv6 ospf 6 area 0
interface Vlan40
 ipv6 address 2001:DB8:10:40::2/64
 ipv6 ospf 6 area 0
interface Vlan99
 ipv6 address 2001:DB8:10:99::2/64
 ipv6 ospf 6 area 0
ipv6 router ospf 6
 router-id 10.255.0.11
```
- *Lệnh xác minh:* `show ipv6 ospf neighbor`, `show ipv6 route ospf`.

### 4.2.5. Static NAT DMZ, Local DIA PAT & Local DHCP (`EDGE1`, `BR3-R`)
- **Mục đích (`R-REAL-02`, `R-REAL-03`, `R-HA-04`):** Công bố `DMZ-WEB` (`10.10.15.10 <-> 45.120.88.10`), thoát Internet trực tiếp tại chi nhánh (`ACL-NAT-DIA`), và cấp 8 pool DHCP cục bộ giúp `BR3`/`BR4` bán hàng offline.

```ios
! Trích từ configs_v2/EDGE1.txt (Static NAT DMZ)
ip nat inside source static 10.10.15.10 45.120.88.10
ip nat inside source list ACL-NAT-HQ interface GigabitEthernet0/0 overload

! Trích từ configs_v2/BR3-R.txt (Local DIA + Local DHCP VOIP/POS)
ip access-list extended ACL-NAT-DIA
 deny gre any any
 deny ip 10.0.0.0 0.255.255.255 10.0.0.0 0.255.255.255
 deny ip 10.0.0.0 0.255.255.255 172.16.0.0 0.15.255.255
 deny ip 10.0.0.0 0.255.255.255 192.168.0.0 0.0.255.255
 deny ip 192.168.40.0 0.0.1.255 10.0.0.0 0.255.255.255
 permit ip 10.100.0.0 0.0.255.255 any
 permit ip 192.168.40.0 0.0.1.255 any
ip nat inside source list ACL-NAT-DIA interface GigabitEthernet0/0 overload
ip dhcp pool BR3_VOIP
 network 10.100.9.64 255.255.255.192
 default-router 10.100.9.65
 dns-server 10.10.20.10
 option 150 ip 10.10.20.10
```
- *Lệnh xác minh:* `show ip nat translations`, `show ip dhcp binding`.

### 4.2.6. Bảo mật L2/L3, QoS `PM-WAN-QOS` & Quản trị FCAPS (gồm Bản vá #1 & #4)
- **Mục đích (`R-SEC-01..04`, `R-PERF-02`, `R-MGMT-01..02`):** Bật **`ip dhcp snooping trust`** trên **`SRV-SW Fa0/1`** (Bản vá #1), thu hẹp **`ACL-QOS-POS-COLD`** còn đúng 6 dòng trên cả 9 Router `2911` (Bản vá #4), cùng `AAA TACACS+`, `SSHv2`, `NTP`, `Syslog`.

```ios
! Trích từ configs_v2/SRV-SW.txt (Bản vá #1)
ip dhcp snooping
ip dhcp snooping vlan 20
no ip dhcp snooping information option
interface FastEthernet0/1
 description HQ-SRV1-Central-DHCP-Trusted
 ip dhcp snooping trust

! Trích từ configs_v2/EDGE1.txt & BR1-R1.txt (Bản vá #4: ACL-QOS-POS-COLD 6 dòng chuẩn)
ip access-list extended ACL-QOS-POS-COLD
 permit ip any host 10.10.20.10
 permit ip any host 10.10.20.11
 permit ip any host 10.11.20.10
 permit ip host 10.10.20.10 any
 permit ip host 10.10.20.11 any
 permit ip host 10.11.20.10 any
class-map match-any CM-VOIP
 match ip dscp ef
 match protocol rtp
class-map match-any CM-POS-COLD
 match access-group name ACL-QOS-POS-COLD
policy-map PM-WAN-QOS
 class CM-VOIP
  priority percent 20
 class CM-POS-COLD
  bandwidth percent 35
 class class-default
  bandwidth percent 45
```
- *Lệnh xác minh:* `show ip dhcp snooping`, `show access-lists ACL-QOS-POS-COLD`, `show policy-map interface Gi0/0`.

---

## 4.3. Kịch bản Kiểm thử & Mô phỏng Kiểm chứng Hệ thống

### 4.3.1. Kịch bản Kiểm thử Control Plane & Security (`T1..T12`) trên Cisco Packet Tracer 9.0.0

> [!IMPORTANT]
> **Ghi nhận trung thực về trạng thái kiểm chứng hiện tại:** Toàn bộ cấu hình của 24 thiết bị, bảng nối 64 liên kết, `build_pharma_v2.js` và script vá nóng `patch_hotfix_v2.js` đã vượt qua kiểm định tĩnh toàn hệ thống (`validate_all_v2_fixed.py`: **`0 ERRORS`**, kiểm tra khớp 100% 24 `configs_v2/*.txt == CLI_BLOCKS == PT_cau_hinh_chi_tiet_v2.txt`, 57 thiết bị, 64 liên kết đã vá `BR4-OFF1 -> Fa0/11` & `BR4-AP-GUEST -> Fa0/15`, 168 IP duy nhất, 18 P2P `/30`, 14 đường hầm GRE/IPsec, 37 DHCP pools, 49 TACACS+ clients, cân bằng ngoặc/chuỗi ES5). Tuy nhiên, **nhóm chưa tiến hành bấm chạy thu ảnh chụp màn hình GUI trực tiếp từng bước trên Packet Tracer 9.0.0** — do đó Bảng 4.2 đặc tả đầy đủ thủ tục thao tác, lệnh kiểm tra và **kết quả kỳ vọng** bám sát [Huong_dan_kiem_thu_12_kich_ban_v2.md](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Package_1_Cisco_PacketTracer/Huong_dan_kiem_thu_12_kich_ban_v2.md), giữ nguyên cột đối chứng thực tế trên GUI để hoàn thiện khi chạy nghiệm thu trực quan.

**Bảng 4.2. Danh mục 12 Kịch bản Kiểm thử Toàn diện (`T1..T12`) và Chuỗi Truy vết ngược về `R-*`**

| Mã | Kịch bản kiểm thử | Thao tác giả lập & Lệnh kiểm tra trên PT 9.0.0 | Kết quả kỳ vọng (sau khi đã vá 5 điểm) | Kiểm toán tĩnh / Thực thi PT GUI | Mã `R-*` liên quan |
| :---: | :--- | :--- | :--- | :--- | :--- |
| **`T1`** | **Đứt WAN chính chi nhánh S (`BR3-R`)** | `BR3-R`: `int Gi0/0` $\rightarrow$ `shutdown` (nhấn `Alt+D` >9s); kiểm tra `show ip ospf neighbor`, `show ip route 0.0.0.0`; trên `BR3-OFF1`: `tracert 10.10.20.10`, `ping -n 4 8.8.8.8`. | `Tunnel1` biến mất; `0.0.0.0/0` chuyển sang `O*E2 via 172.16.2.9 (Tunnel2)`; `tracert` đi thẳng qua `EDGE2` (**không** vòng qua `DR-R`); `8.8.8.8` đi Central NAT qua `EDGE2`. | Đã vá & kiểm toán `0 ERRORS` / *(Chờ chạy PT GUI)* | `R-REAL-03`, `R-HA-01`, `R-HA-02`, `R-PERF-01` |
| **`T2`** | **Hỏng Hub 1 tại HQ (`EDGE1` sập)** | Power OFF `EDGE1` (`Alt+D`); kiểm tra `show ip route ospf` trên nhánh; `HQ-OFF-PC1`/`BR1-OFF1` `ping 10.10.20.10` & `8.8.8.8`; `INET-SRV` mở `http://45.120.88.10` & `shop.pharma.vn`. | Chi nhánh chuyển thẳng `Tunnel2 -> EDGE2`; `HQ-OFF-PC1` (có IP nhờ Patch 1) ra ngoài qua `EDGE2`; Web DMZ `45.120.88.10` vẫn sống qua `ISP-A -> ISP-B -> EDGE2`. | Đã vá & kiểm toán `0 ERRORS` / *(Chờ chạy PT GUI)* | `R-REAL-02`, `R-HA-02`, `R-SEC-02` |
| **`T3`** | **Hỏng Switch lõi HQ (`CORE1` sập)** | Power OFF `CORE1` (`Alt+D`); trên `CORE2`: `show standby brief`; trên `HQ-OFF-PC1` (`VLAN 40`) & `HQ-IOT-GW` (`VLAN 30`): `ping 10.10.20.10` & `8.8.8.8`. | `CORE2` chiếm quyền **`Active`** toàn bộ 8 nhóm HSRP; `ACC-SW1/2` & `SRV-SW` đẩy lưu lượng mượt qua uplink `Gi0/2` *(IPv6 tạm gián đoạn vì `v6gw` trỏ `CORE1 ::2`)*. | Đã vá & kiểm toán `0 ERRORS` / *(Chờ chạy PT GUI)* | `R-HA-03`, `R-HA-05`, `R-SCAL-03` |
| **`T4`** | **Đứt WAN Router Active `BR1-R1` (HSRP Track)** | `BR1-R1`: `int Gi0/0` $\rightarrow$ `shutdown`; kiểm tra `show standby brief` trên `BR1-R1/R2`; `BR1-POS1` `tracert 10.10.20.10`; `BR1-OFF1` `ping 8.8.8.8`. | Priority `BR1-R1` tụt `105 -> 95 (<100)`; `BR1-R2` chiếm `Active` cả 9 VLAN tức thì; `BR1-POS1` đi qua `BR1-R2 -> EDGE2`; `BR1-OFF1` đi DIA qua `BR1-R2`. | Đã vá & kiểm toán `0 ERRORS` / *(Chờ chạy PT GUI)* | `R-HA-01`, `R-HA-03` |
| **`T5`** | **Hỏng 1 Switch Access tại Flagship (`BR1-SW1`)** | **Power OFF `BR1-SW1`** (hoặc chỉ `shutdown Fa0/23` kiểm tra LACP; **tránh `shutdown Po1`** để không gây Split-Brain L2); kiểm tra `BR1-SW2` `show etherchannel summary`, `BR1-OFF1` `ping 10.10.20.10`. | Cụm thiết bị gắn `BR1-SW2` (`BR1-OFF1`, `BR1-AP-GUEST`) tiếp tục giao dịch bình thường qua `BR1-R2` mà không mất kết nối ERP. | Đã vá & kiểm toán `0 ERRORS` / *(Chờ chạy PT GUI)* | `R-HA-03`, `R-HA-05`, `R-SCAL-03` |
| **`T6`** | **Mất toàn bộ WAN chi nhánh S (`BR3` Offline)** | `BR3-R`: `int range Gi0/0 - 1` $\rightarrow$ `shutdown`; trên `BR3-POS1` & `BR3-OFF1`: `ipconfig /release`, `ipconfig /renew`, `ping 10.100.8.1`; `BR3-R`: `show ip dhcp binding`. | 8 pool Local DHCP trên `BR3-R` vẫn cấp IP bình thường (`10.100.8.11+` cho POS, `.9.11+` cho Office), duy trì thu ngân offline. | Đã vá & kiểm toán `0 ERRORS` / *(Chờ chạy PT GUI)* | `R-HA-04`, `R-REAL-04` |
| **`T7`** | **Thảm họa sập toàn bộ Site HQ (`DC Disaster`)** | Power OFF cả `EDGE1`, `EDGE2`, `CORE1`, `CORE2` (`Alt+D` x2); trên `BR1..4-POS1`: `ping 10.11.20.10`, mở `http://10.11.20.10`; trên `BR2-POS1`: `ipconfig /renew` rồi mở `http://dr-erp.pharma.vn` & `nslookup moh.gov.vn`. | Cả 4 nhánh chuyển sang `Tunnel3 -> DR-R` (`cost 200`) truy cập ERP Replica; `BR2-POS1` nhận dải backup `.40–.59` từ `DR-SRV` và phân giải đủ DNS nhờ Patch 5. | Đã vá & kiểm toán `0 ERRORS` / *(Chờ chạy PT GUI)* | `R-HA-02`, `R-HA-04`, `R-HA-05` |
| **`T8`** | **Kiểm chứng Tính Kế thừa (`RIPv2 <-> OSPF BR4`)** | Trên `CORE1` & `DR-R`: `show ip route 192.168.40.0`, `.41.0`, **`.49.0`**; trên `BR4-LEG-PC1` (`.40.50`) & `BR4-LEG-COLD1` (`.41.50`): `ping 10.10.20.10`, `10.11.20.10`, `8.8.8.8`, `nslookup erp.pharma.vn`. | HQ/DR học đủ `O E2 192.168.40.0/24`, `.41.0/24` (lọc `ACL 49`) và **`O IA 192.168.49.0/30`** (Patch 3); kho cũ thông suốt 2 chiều với HQ, DR và Internet. | Đã vá & kiểm toán `0 ERRORS` / *(Chờ chạy PT GUI)* | `R-INH-01`, `R-INH-02` |
| **`T9`** | **Không Blackhole & Không Spoke-Transit (`BR1`)** | `shutdown Gi0/0` trên cả `BR1-R1` và `BR1-R2` (`Alt+D`); trên `CORE1`, `EDGE1`, `EDGE2`: `show ip route 10.100.0.0`; `HQ-ADMIN-PC`: `tracert 10.100.0.10`. | Tuyến `10.100.0.0/22` biến mất sạch (`% Network not in table`), tuyến `BR2..4` giữ nguyên; `tracert` dừng tại `CORE1`, **không** bẻ vòng qua `BR3-R`. | Đã vá & kiểm toán `0 ERRORS` / *(Chờ chạy PT GUI)* | `R-SCAL-01`, `R-SCAL-02` |
| **`T10`** | **Bảo mật Phân vùng, Split-DNS & DMZ Public** | Kiểm tra `BR4-GUEST-TAB` (`10.100.13.139+`) & `BR4-OFF1` (`10.100.13.11+` nhờ Patch 2); Guest `ping 10.10.20.10` (FAIL) & `8.8.8.8` (OK); `INET-SRV` mở `http://45.120.88.10`; **`HQ-GUEST-TAB` mở `http://10.10.15.10`**; `HQ-OFF-PC1` `nslookup shop.pharma.vn`; `POS1`/`COLD1` `ping 8.8.8.8` (FAIL); `DMZ-WEB` `ping 10.10.20.10` (FAIL). | Guest/POS/COLD/DMZ bị cô lập hoàn toàn; Web DMZ public sống; Split-Horizon DNS trả `10.10.15.10` nội bộ vs `45.120.88.10` ngoài Internet; `BR4` đúng VLAN sau Patch 2. | Đã vá & kiểm toán `0 ERRORS` / *(Chờ chạy PT GUI)* | `R-REAL-01..04`, `R-SEC-01` |
| **`T11`** | **Dual-Stack IPv6 & `OSPFv3` tại Lõi HQ** | Trên `CORE1/2`: `show ipv6 ospf neighbor`, `show ipv6 route ospf`; trên `HQ-ADMIN-PC` (`2001:DB8:10:40::100`): `ping 2001:DB8:10:20::10` & `2001:DB8:10:255::12`. | Hàng xóm `OSPFv3` đạt `FULL` qua `Vlan99`; `HQ-ADMIN-PC` giao tiếp thành công `HQ-SRV1` & `CORE2` qua IPv6 song song với IPv4. | Đã vá & kiểm toán `0 ERRORS` / *(Chờ chạy PT GUI)* | `R-INH-02`, `R-INH-03` |
| **`T12`** | **Quản trị FCAPS, Bảo mật L2, VoIP `7960` & QoS** | Từ `HQ-ADMIN-PC` & `BR4-LEG-PC1`: `ssh -l netadmin 10.255.0.1` & `10.255.4.2` (`PharmaNet@2026`), thử `telnet` (FAIL), Guest thử SSH (FAIL), test local fallback (`admin`); kiểm tra `show clock`, Syslog trên `HQ-SRV2`, `show ip dhcp snooping binding` (`SRV-SW Fa0/1`), `HQ/BR1-PHONE1` (`VLAN 50 + TFTP 10.10.20.10`), và `show access-lists ACL-QOS-POS-COLD`. | SSHv2/TACACS+ thành công cả tới `BR4-LEG-R` (Patch 3) và 4 IP MGMT `BR1/2` (Patch 5); Telnet/SSH trái phép bị chặn; Snooping/DAI/Port-Sec hoạt động; IP Phone `7960` nhận VLAN 50 + Option 150; `ACL-QOS-POS-COLD` đúng 6 dòng (Patch 4). | Đã vá & kiểm toán `0 ERRORS` / *(Chờ chạy PT GUI)* | `R-SEC-03`, `R-SEC-04`, `R-MGMT-01`, `R-MGMT-02`, `R-PERF-01..02` |

---

### 4.3.2. Mô phỏng Định lượng Data Plane & Tối ưu Thuật toán với `ns-3` (*Digital Twin WAN*)

Để chứng minh định lượng cho các yêu cầu **`R-PERF-01`**, **`R-PERF-02`**, **`R-PERF-03`** và giải quyết câu hỏi thực chứng về hiệu năng hàng đợi, mất gói đường truyền mà Packet Tracer 9.0.0 không đo được, hệ thống triển khai mô hình **Digital Twin WAN thu gọn (10 vai trò / 11 nút)** trong thư mục [ns3_simulation](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Package_2_ns3_Simulation/ns3_simulation) gồm 3 kịch bản nối tiếp: *Baseline*, *Tối ưu 1 (AQM/QoS)* và *Tối ưu 2 (TCP WAN)*.

> [!NOTE]
> **Minh bạch về môi trường thực thi `ns-3`:** Trên máy Windows thực nghiệm đã cài sẵn `Python 3.13.14` (`matplotlib 3.10.8`, `numpy 2.4.1`) và trình biên dịch `C:\msys64\ucrt64\bin\g++.exe` (`GCC 15.2.0`), nhưng **chưa cài đặt WSL2 Linux và thư viện nhị phân `ns-3` cục bộ** (chi tiết xem [HUONG_DAN_MO_PHONG_NS3.md](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Package_2_ns3_Simulation/ns3_simulation/HUONG_DAN_MO_PHONG_NS3.md)). Vì vậy, dự án cung cấp **song song hai lớp tương đương**:
> 1. **Bộ mã nguồn C++17 chuẩn `ns-3.42+`** ([CMakeLists.txt](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Package_2_ns3_Simulation/ns3_simulation/CMakeLists.txt), [pharma_wan_baseline.cc](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Package_2_ns3_Simulation/ns3_simulation/pharma_wan_baseline.cc), [pharma_opt_scenario1_aqm_qos.cc](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Package_2_ns3_Simulation/ns3_simulation/pharma_opt_scenario1_aqm_qos.cc), [pharma_opt_scenario2_tcp_wan.cc](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Package_2_ns3_Simulation/ns3_simulation/pharma_opt_scenario2_tcp_wan.cc)) — tất cả đều đã vượt qua kiểm tra `g++ -std=c++17 -fsyntax-only` với **0 lỗi**, sẵn sàng biên dịch/chạy bằng `./ns3 run` trên Linux/WSL2.
> 2. **Bộ mô phỏng sự kiện rời rạc cấp gói tin bằng Python** (`run_baseline_verification.py`, `run_opt_scenario1_aqm_qos.py`, `run_opt_scenario2_tcp_wan.py`) — chạy trực tiếp trên Windows sinh ra toàn bộ 3 bảng CSV thực nghiệm và 3 biểu đồ PNG dưới đây.

#### A. Mô hình Baseline Digital Twin WAN: Tắc nghẽn Bufferbloat, Mất gói & Brownout (`baseline_metrics.csv`)

Mô hình Digital Twin trích xuất đường truyền cổ chai tiêu biểu từ chi nhánh tới HQ/DR: `BR-VoIP`, `BR-POS-COLD`, `BR-CAM-GUEST` $\rightarrow$ `BR-GW` $\rightarrow$ hai nhánh WAN (`ISP-A`: `20 Mbps, 12 ms, cost 10`; `ISP-B/4G`: `10 Mbps, 30 ms, cost 50/200`) $\rightarrow$ `EDGE1`, `EDGE2`, `DR-R` (cùng `DCI1: 20 Mbps, 15 ms` & `DCI2: 10 Mbps, 20 ms`) $\rightarrow$ `HQ-SRV1`, `DR-SRV`. Kết quả chạy thực nghiệm 143 dòng trong [baseline_metrics.csv](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Package_2_ns3_Simulation/ns3_simulation/results_python_reference/baseline_metrics.csv) bộc lộ rõ **3 điểm nghẽn Data Plane** của hệ thống chưa tối ưu:

**Bảng 4.3a. Tổng hợp kết quả thí nghiệm Baseline (`EXP A` Bufferbloat, `EXP B` Suy hao, `EXP C` Blackout vs Brownout)**

| Thí nghiệm | Điều kiện thử nghiệm | Chỉ số đo đạc thực nghiệm (`baseline_metrics.csv`) | Kết luận đối chiếu SLA |
| :--- | :--- | :--- | :--- |
| **`EXP A` Bufferbloat (`ISP-A 20M`, `400p`)** | `FifoQueueDisc`: tải `50%` $\rightarrow$ `100%` $\rightarrow$ `120%` $\rightarrow$ `140%` | `VoIP Delay Mean`: `17.30` $\rightarrow$ `149.88` $\rightarrow$ **`160.43`** $\rightarrow$ `153.36 ms`; `VoIP Delay p99`: `52.78` $\rightarrow$ `217.98` $\rightarrow$ **`220.97`** $\rightarrow$ **`224.38 ms`**; `Sojourn p99`: `40.80` $\rightarrow$ **`212.34 ms`**; `VoIP Jitter p95` chạm **`33.60 ms`** (`140%`); `POS Loss` **`1.26%`** (`120%`). | **FAIL ITU-T G.114** (`> 150 ms` delay, `> 30 ms` jitter). `PfifoFastQueueDisc` mặc định (không phân loại DSCP EF) cũng FAIL tương tự (`p99 = 220.86–224.38 ms`). |
| **`EXP B` Mất gói (`ISP-B 10M`, `RTT 63ms`)** | `RateErrorModel` (`0%..5%`) & `BurstErrorModel` (`Burst 2..6`) | Goodput TCP sụp từ **`9.714 Mbps`** (`0%`) xuống `6.824 Mbps` (`0.1%`), **`2.032 Mbps`** (`1%` — mất `79.1%`), `0.937 Mbps` (`3%`), chỉ còn **`0.508 Mbps`** (`5%`). Với `BurstErrorModel`: `3.860 Mbps` (`1%`), `1.730 Mbps` (`3%`), `0.847 Mbps` (`5%`). | Loss-based TCP sụt thông lượng nghiêm trọng trên đường dự phòng 4G/Broadband có nhiễu. |
| **`EXP C` `Blackout` vs `Brownout` (`t = 20s`)** | Trước lỗi (`t=0..19s`): VoIP `13.9 ms`, POS `1.50 Mbps`. Tiêm sự cố tại `t = 20s`. | - **Blackout (`ISP-A` đứt hẳn):** Mất trắng **`9 giây`** (`t=20..28s`, `100%` loss) chờ `OSPF dead-interval 9s`; từ `t=29s` chuyển sang `ISP-B`, phục hồi `33.3 ms`, POS `1.48 Mbps` (`t >= 30s`).<br>- **Brownout (`ISP-A` giữ UP, `Delay 250 ms`, `Loss 4%`):** Gói Hello vẫn thông nên OSPF **"mù" suốt `t=20..59s`**, VoIP vọt lên **`251.9 ms`** (`~4%` loss), POS Goodput sụp còn **`0.10 Mbps`**. | OSPF `3s/9s` hội tụ tốt khi đứt cáp cứng (`Blackout`) nhưng bất lực trước suy hao ngầm (`Brownout`). |

![Mô phỏng Baseline Digital Twin WAN: Bufferbloat, Suy hao TCP và Blackout vs Brownout](Package_2_ns3_Simulation/ns3_simulation/results_python_reference/fig1_baseline_congestion_loss_brownout.png)

*Hình 4.2. Kết quả mô phỏng Baseline Digital Twin WAN (`fig1_baseline_congestion_loss_brownout.png`): (trái) Bufferbloat khi bão hòa WAN, (giữa) Sụt giảm Goodput TCP dưới `RateErrorModel`/`BurstErrorModel`, (phải) Phản ứng OSPF trước Blackout vs Brownout.* ([Xem file gốc](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Package_2_ns3_Simulation/ns3_simulation/results_python_reference/fig1_baseline_congestion_loss_brownout.png))

#### B. Kịch bản Tối ưu 1: Quản lý Hàng đợi Chủ động (`FQ-CoDel` / `COBALT`) & Phân lớp QoS (`opt1_aqm_qos_comparison.csv`)

- **Hệ thống Cisco hiện tại dùng gì & 4 điểm yếu thực tế** (chi tiết tại [Thuyet_minh_Toi_uu_Kich_ban_1_AQM_QoS.md](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Package_2_ns3_Simulation/ns3_simulation/Thuyet_minh_Toi_uu_Kich_ban_1_AQM_QoS.md)): Cấu hình `PM-WAN-QOS` trên Router `2911` sử dụng **Strict Priority LLQ (`20%`)** cho `CM-VOIP` kết hợp **CBWFQ (`35%` `CM-POS-COLD` / `45%` `class-default`)** dùng cơ chế quản lý bộ đệm **Tail-Drop (FIFO)** hoặc **WRED** theo chiều dài hàng đợi gói/byte. Cơ chế này bộc lộ 4 hạn chế dưới tải thực: *(1)* Gắn trực tiếp lên cổng `Gi0/0` `1 Gbps` thiếu `shape average` xuống băng thông thực tế `20 Mbps` khiến hàng đợi bị đẩy xuống ONT/modem nhà mạng; *(2)* `Tail-Drop` gây Bufferbloat (`SojournTime p99 ~154–159 ms`) và đồng bộ hóa giảm cửa sổ TCP; *(3)* Trước Bản vá #4 (`10.100.0.0/16`), Camera/Guest cướp lớp `35%` làm mất gói POS tăng lên `2.403%`, còn sau khi vá ACL (`CiscoFixed`), luồng đồng bộ ERP cỡ lớn vẫn đi chung lớp `35%` với giao dịch thu ngân POS nhỏ gây nghẽn đầu hàng đợi nội lớp (*Head-of-Line Blocking*, `POS Sojourn p99 = 154.01 ms`); *(4)* WRED phụ thuộc vào tốc độ đường truyền cố định.
- **Thuật toán mới đề xuất (`Hierarchical Shaper 99% + Policed LLQ TBF 20% + FQ-CoDel RFC 8290 / COBALT`):** Tách tầng điều tiết tốc độ `Shaper 19.8 Mbps`, bảo vệ tuyệt đối `VoIP` bằng `TbfQueueDisc 20%`, và áp dụng **`FqCoDelQueueDisc` (`Target = 5 ms`, `Interval = 100 ms`)** cho `CM-POS-COLD` và `class-default`. Nhờ đo trực tiếp thời gian lưu trú $\tau_{sojourn} = t_{dequeue} - t_{enqueue}$ theo mili-giây kết hợp băm 5-tuple DRR và cơ chế ưu tiên luồng thưa (`new_flows` phục vụ trước `old_flows`), gói nhỏ POS và cảnh báo kho lạnh GSP vượt lên trước các luồng voi ERP/Camera/Guest.

**Bảng 4.3b. So sánh định lượng 6 cấu hình AQM/QoS tại tải bão hòa `120%` WAN (`20 Mbps`, `12 ms`, `opt1_aqm_qos_comparison.csv`)**

| Cấu hình Hàng đợi / QoS | VoIP Mean Delay (ms) | VoIP Jitter Mean / p95 (ms) | VoIP Loss (%) | Chuẩn ITU-T G.114 | POS/GSP E2E Mean / p99 (ms) | POS/GSP Sojourn p95 / p99 (ms) | POS Loss (%) | Band 2 Sojourn p99 (ms) | Tổng Goodput (Mbps) |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| **`DropTail` (`400p`, Không QoS)** | `165.26` | `1.52 / 5.49` | `0.667` | **FAIL** | `165.60 / 174.27` | `157.08 / 159.22` | `0.917` | `158.93` | `19.999` |
| **`CiscoBuggy` (Lỗi ACL `10.100/16`)** | `15.35` | `0.18 / 0.41` | `0.000` | PASS | `87.46 / 93.10` | `76.89 / 77.94` | **`2.403`** | `0.00` *(cướp lớp)* | `20.000` |
| **`CiscoFixed` (Sửa ACL + Shaper + Tail-Drop)** | `15.35` | `0.18 / 0.39` | `0.000` | PASS | `145.59 / 169.18` | `149.77 / 154.01` | `1.170` | `154.53` | `19.800` |
| **`PrioRed` (Shaper + LLQ + RED BDP)** | `15.35` | `0.18 / 0.39` | `0.000` | PASS | `32.94 / 51.12` | `30.27 / 35.97` | `0.455` | `31.95` | `19.801` |
| **`Cobalt` (Shaper + LLQ + COBALT)** | `15.34` | `0.19 / 0.44` | `0.000` | PASS | `18.66 / 31.94` | `12.70 / 16.76` | `1.363` | **`8.89`** | `18.487` |
| **`FqCoDel` (Đề xuất, `Target 5ms`)** | **`15.35`** | **`0.18 / 0.39`** | **`0.000`** | **PASS** | **`16.36 / 18.49`** | **`2.67 / 3.31`** | **`0.000`** | `18.50` | **`19.801`** |

- **Kết quả khảo sát tham số tối ưu trong `opt1_aqm_qos_comparison.csv`:**
  - *Độ nhạy `Target` (`2 ms, 5 ms, 10 ms`):* `FQ-CoDel` tại `Target = 5 ms` đạt điểm cân bằng tối ưu (`POS Sojourn p99 = 3.31 ms`, `Band 1 Sojourn p99 = 17.75 ms`, `Band 2 Sojourn p99 = 18.50 ms`, `0.000%` loss, `19.801 Mbps` Goodput), trong khi `2 ms` siết ERP xuống `14.72 ms` (`POS 4.02 ms`) và `10 ms` nới Band 1/2 lên `21.23–24.27 ms` mà không tăng thêm thông lượng. Với `COBALT`, `Target = 2 ms` hạ độ trễ xuống `~8.3 ms` nhưng BLUE đánh rớt hơi gắt làm hụt Goodput về `17.549 Mbps`.
  - *Ngưỡng VoIP Policer (`15%, 20%, 25%`):* Dưới cao điểm `38` cuộc gọi (`3.47 Mbps`), mức `15%` (`3.0 Mbps`) làm mất **`13.432%`** gói VoIP (**FAIL**), mức **`20%`** (`4.0 Mbps`) đạt **`0.000%`** loss và `15.35 ms` delay (**PASS**); khi thử bão EF `50` cuộc gọi (`4.56 Mbps`), mức **`20%`** chặn phần dư để bảo toàn trọn vẹn **`16.00 Mbps`** (`80%` WAN) cho POS/nghiệp vụ thay vì bị tụt xuống `15.24 Mbps` ở mức `25%`.

![So sánh Hiệu năng AQM và QoS: FQ-CoDel / COBALT vs Cisco PM-WAN-QOS](Package_2_ns3_Simulation/ns3_simulation/results_python_reference/fig2_opt1_aqm_qos_vs_cisco.png)

*Hình 4.3. So sánh hiệu năng 6 cơ chế QoS/AQM và khảo sát tham số `Target`, `VoIP Policer` (`fig2_opt1_aqm_qos_vs_cisco.png`).* ([Xem file gốc](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Package_2_ns3_Simulation/ns3_simulation/results_python_reference/fig2_opt1_aqm_qos_vs_cisco.png))

#### C. Kịch bản Tối ưu 2: Điều khiển Tắc nghẽn `TCP BBR` + `MSS 1360` + `FQ-CoDel` trên WAN Suy hao (`opt2_tcp_wan_comparison.csv`)

- **Hiện tại dùng gì & 3 nhược điểm thực tế** (chi tiết tại [Thuyet_minh_Toi_uu_Kich_ban_2_TCP_WAN.md](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Package_2_ns3_Simulation/ns3_simulation/Thuyet_minh_Toi_uu_Kich_ban_2_TCP_WAN.md)): Các máy chủ và máy trạm mặc định sử dụng **Loss-based TCP (`NewReno RFC 6582` / `CUBIC RFC 8312`)**, còn các Router Cisco chỉ cấu hình **MSS Clamping tĩnh** (`ip mtu 1400`, `ip tcp adjust-mss 1360`) mà không thể điều chỉnh cách máy chủ `HQ-SRV1`/`DR-SRV` phản ứng `cWnd` hay *pacing*. Khi đường truyền DCI hoặc `ISP-B`/4G dự phòng gặp nhiễu mất gói, Loss-based TCP bộc lộ 3 nhược điểm: *(1)* Đánh đồng mất gói ngẫu nhiên với tràn đệm, làm thông lượng sụp theo quy luật $1/\sqrt{p}$; *(2)* Chủ động bơm đầy hàng đợi trước khi phát hiện nghẽn gây tự trễ lên tới `244.84–258.28 ms` trên FIFO sâu; *(3)* Hồi phục chậm sau mất gói cụm và chịu khuếch đại suy hao $2\times$ nếu quên kẹp `MSS 1360`.
- **Giải pháp mới đề xuất (`TCP BBR` + `Packet Pacing` + Kẹp chuẩn `MSS 1360` + `FQ-CoDel`):** **TCP BBR** ước lượng trực tiếp băng thông cổ chai $\widehat{BtlBw}$ và độ trễ lan truyền tối thiểu $\widehat{RTprop}$ để phát gói đều đặn bằng *Packet Pacing* mà không cắt giảm tốc độ trước mất gói ngẫu nhiên. Kết hợp đồng thời `MSS 1360` (chống phân mảnh IPv4) và `FQ-CoDel` (bảo đảm công bằng liên giao thức khi chạy chung với `CUBIC`).

**Bảng 4.3c. Kết quả thực nghiệm `TCP BBR` vs `CUBIC` vs `NewReno`, `MSS 1360/1460` & Jain's Fairness (`opt2_tcp_wan_comparison.csv`)**

| Kịch bản thử nghiệm (`MTU 1400`) | Điều kiện / Tham số | `TCP NewReno` (Mbps / Sync `10MB`) | `TCP CUBIC` (Mbps / Sync `10MB`) | **`TCP BBR`** (Mbps / Sync `10MB`) | Mức cải thiện / Ghi chú định lượng |
| :--- | :--- | :---: | :---: | :---: | :--- |
| **`ISP-B / 4G` (`10M, 64ms`) — `RateErrorModel`** | `0.0%` loss (sạch) | `7.906` / `10.61 s` | `8.926` / `9.40 s` | **`9.380`** / **`8.94 s`** | `BBR` đạt `93.8%` băng thông link (`1.05x` CUBIC) |
| — | `1.0%` random loss | `2.152` / `38.99 s` | `2.182` / `38.44 s` | **`9.245`** / **`9.07 s`** | **Nhanh gấp `4.24x`** CUBIC (tiết kiệm `29.4 s`) |
| — | `3.0%` random loss | `1.135` / `73.94 s` | `1.125` / `74.56 s` | **`8.920`** / **`9.40 s`** | **Nhanh gấp `7.93x`** CUBIC (tiết kiệm `65.2 s`) |
| — | `5.0%` random loss | `0.811` / `103.42 s` | `0.786` / `106.78 s` | **`8.489`** / **`9.88 s`** | **Nhanh gấp `10.80x`** CUBIC (tiết kiệm `96.9 s`) |
| **`ISP-B / 4G` — `BurstErrorModel (2..6)`** | `1.0%` / `3.0%` burst | `4.573` / `2.371` | `4.927` / `2.425` | **`9.225`** / **`8.871`** | Nhanh gấp **`1.87x`** (`1%`) và **`3.66x`** (`3%`) CUBIC |
| **`DCI1` (`20M, 38ms`) — `RateErrorModel`** | `1.0%` / `3.0%` / `5.0%` | `3.750` / `1.783` / `1.263` | `3.761` / `1.721` / `1.174` | **`18.524`** / **`17.849`** / **`17.136`** | **Nhanh gấp `4.93x` (`1%`), `10.37x` (`3%`), `14.60x` (`5%`)** |
| **So sánh `MSS 1360` vs `1460` (`ISP-B`)** | `1.0%` / `3.0%` loss | — | `1360`: `2.075` / `1.170`<br>`1460`: `1.384` / `0.769` | `1360`: **`9.247`** / **`8.895`**<br>`1460`: `8.601` / `7.972` | Quên `adjust-mss 1360` làm `CUBIC` rớt thêm `-33.3%..-34.3%`; **`BBR+1360` nhanh gấp `11.57x` `CUBIC+1460`** tại `3%` |
| **Công bằng Liên giao thức (`1 BBR + 1/3 CUBIC`)** | `FifoQueueDisc_200p` vs `DropTail_60p` vs **`FqCoDel`** | — | — | `FIFO 200p`: `Jain = 0.5539 / 0.7689` (`Avg RTT 244.8 / 258.3 ms`) | **`FqCoDel`: `Jain = 0.9947` (`1+1`) & `0.9985` (`1+3`)**, `Avg RTT` giảm `71.3%` xuống **`74.06–80.56 ms`** |

![So sánh TCP BBR vs CUBIC vs NewReno, MSS 1360 và Jain Fairness Index](Package_2_ns3_Simulation/ns3_simulation/results_python_reference/fig3_opt2_bbr_vs_cubic_newreno.png)

*Hình 4.4. So sánh hiệu năng `TCP BBR` vs `CUBIC` vs `NewReno` qua `RateErrorModel`/`BurstErrorModel`, tác động của `MSS 1360` và chỉ số công bằng `Jain` trên `FIFO` vs `FQ-CoDel` (`fig3_opt2_bbr_vs_cubic_newreno.png`).* ([Xem file gốc](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Package_2_ns3_Simulation/ns3_simulation/results_python_reference/fig3_opt2_bbr_vs_cubic_newreno.png))

#### D. Định hướng Tối ưu 3 (Cầu nối lên SD-WAN chống *Brownout*)
Như thí nghiệm `EXP C` ở Bảng 4.3a đã chứng minh, OSPF thuần (`hello 3s / dead 9s`) hoàn toàn bất lực trước suy hao ngầm *Brownout* (`t = 20..59s`). Khung giải pháp nâng cấp tiếp theo được đề xuất trong [HUONG_DAN_MO_PHONG_NS3.md](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Package_2_ns3_Simulation/ns3_simulation/HUONG_DAN_MO_PHONG_NS3.md) là triển khai bộ chọn đường thích nghi theo SLA (**SLA-Aware Path Selection** — tiền thân SD-WAN) dùng bộ lọc trượt **EWMA** kết hợp **ngưỡng trễ kép Hysteresis** ($\theta_{high} / \theta_{low}$) và **Hold-down Timer** $T_{hold}$ nhằm chuyển lưu lượng sang `ISP-B` chỉ trong $< 2$–$3\text{ giây}$ khi `ISP-A` bị *Brownout* mà không gây dao động lật tuyến (*Route Flapping*).

> **Truy vết yêu cầu:** Toàn bộ thí nghiệm `ns-3` Digital Twin WAN chứng minh định lượng cho **`R-PERF-01`**, **`R-PERF-02`**, và **`R-PERF-03`**, đồng thời cung cấp lộ trình nâng cấp lên SD-WAN.

---

## 4.4. Quy trình Vận hành & Quản trị Mạng (`FCAPS`) và SOP Mở rộng Chi nhánh

### 4.4.1. Tổ chức quản trị mạng theo mô hình 5 trụ cột FCAPS

1. **Fault Management (Quản lý Lỗi):** Toàn bộ **21/22 thiết bị doanh nghiệp** (trừ `2950-24`) đẩy nhật ký sự kiện thời gian thực (`logging 10.10.20.11`) về máy chủ Syslog trên `HQ-SRV2` (có dự phòng trên `DR-SRV`) và đồng bộ giờ chuẩn **`NTPv4`** để truy vết chính xác mili-giây khi đứt đường hầm VPN, đảo quyền HSRP hay vi phạm `Port-Security`.
2. **Configuration Management (Quản lý Cấu hình):** Toàn bộ 24 tệp cấu hình nguồn được quản lý phiên bản tập trung trong thư mục `configs_v2\`, đối chiếu chặt với bảng quy hoạch Excel và kịch bản dựng `build_pharma_v2.js`. Định kỳ hàng tuần và trước mọi thay đổi lớn, NOC thực hiện sao lưu `running-config` về máy chủ lưu trữ TFTP/SCP kèm quy trình rollback về bản ổn định gần nhất.
3. **Accounting & Security Management (Tài khoản & Kiểm toán):** Xác thực quản trị viên tập trung qua **AAA TACACS+ (`HQ-SRV2`, `Tacacs@2026`)** với đầy đủ danh sách 49 client entries phủ hết Loopback, Tunnel và VLAN 99 MGMT (đã cập nhật Bản vá #5), giữ tài khoản fallback `admin` cục bộ khi mất kết nối WAN. Thực hiện xoay khóa Pre-Shared Key IPsec (`Pharma@2026`), khóa TACACS+ và rà soát log tuân thủ GSP/PCI-DSS định kỳ hàng quý.
4. **Performance Management (Giám sát Hiệu năng):** Thu thập thông số băng thông giao diện, mức sử dụng CPU/RAM và bộ đếm rớt gói hàng đợi QoS `PM-WAN-QOS` thông qua **SNMP** (`PharmaRO`/`PharmaRW`), kèm lộ trình triển khai hệ thống giám sát đồ họa tập trung (**Zabbix / LibreNMS**) qua chuẩn bảo mật **SNMPv3 `authPriv` (`RFC 3414`)**.
5. **SOP Mở rộng Chi nhánh mới (`BR5..BR64` trong $< 1\text{ giờ}$):**

```mermaid
flowchart LR
    S1["Buoc 1: Cap IP Excel\nNhap chi so n = 5..64\nSheet Chi nhanh-LAN & WAN\nSinh 9 VLAN + Tunnel IP"] --> S2["Buoc 2: Chon Template\nChon mau configs_v2 theo hang\nL Flagship / M Chuan / S Nho"]
    S2 --> S3["Buoc 3: Cap nhat 3 Hub\nThem Tunnel 100+n/200+n/300+n\nThem area 10+n range /22\ntren EDGE1, EDGE2, DR-R"]
    S3 --> S4["Buoc 4: Cap nhat Servers\nThem DHCP Pool HQ-SRV1 & DR-SRV\nneu la hang L/M\nThem TACACS+ Client tren HQ-SRV2"]
    S4 --> S5["Buoc 5: Nghiem thu & Ban giao\nChay checklist T1, T4, T9, T10, T12\nLuu running-config vao Git/TFTP"]
```

*Hình 4.5. Quy trình chuẩn 5 bước (SOP) triển khai nhân bản chi nhánh mới `BR5..BR64`.*

**Bảng 4.4. Lịch trình bảo trì, sao lưu và kiểm toán định kỳ hệ thống mạng**

| Chu kỳ | Hạng mục công việc | Đối tượng thực hiện | Công cụ / Lệnh chính | Tiêu chuẩn tuân thủ |
| :---: | :--- | :--- | :--- | :--- |
| **Hàng ngày (Tự động)** | Kiểm tra trạng thái đường hầm IPsec, OSPF neighbor, Syslog cảnh báo kho lạnh `VLAN 31` | `HQ-SRV2`, `EDGE1/2`, `DR-R`, `BR1..4` | Dashboard SNMP/Syslog; `show ip ospf neighbor`, `show crypto isakmp sa` | **TT 36/2018/TT-BYT (GSP)**, `R-MGMT-02` |
| **Hàng tuần** | Sao lưu cấu hình `running-config` & đối chiếu thay đổi | Toàn bộ 22 thiết bị DN + 4 Server | TFTP/SCP backup; `write memory`; kiểm tra `NTP` offset | `R-MGMT-02`, `R-MGMT-03` |
| **Hàng tháng** | Kiểm tra chuyển mạch dự phòng luân phiên (HSRP, Dual-Hub, Backup DHCP `DR-SRV`) | `CORE1/2`, `EDGE1/2`, `DR-R`, `BR1/2` | Checklist kiểm thử rút gọn `T1`, `T3`, `T4`, `T7` | `R-HA-02..05` |
| **Hàng quý** | Rà soát ACL (`DMZ`, `POS`, `COLD`, `GUEST`), bảng `DHCP Snooping/DAI`, xoay mật khẩu & kiểm toán truy cập | NOC & An ninh thông tin | Audit `ACL-MGMT-VTY`, log AAA TACACS+, xoay key `Tacacs@` & IKE PSK | **PCI-DSS v4.0**, **TT 02/2018/TT-BYT** |

> **Truy vết yêu cầu:** Mô hình quản trị FCAPS, lịch trình bảo trì kiểm toán và SOP 5 bước mở rộng chi nhánh mới đáp ứng trực tiếp các mã yêu cầu **`R-MGMT-01`**, **`R-MGMT-02`**, **`R-MGMT-03`**, **`R-SCAL-01`**, và **`R-SCAL-02`**.

---

# KẾT LUẬN, HƯỚNG PHÁT TRIỂN, TÀI LIỆU THAM KHẢO VÀ PHỤ LỤC

---

## 1. Tổng kết Kết quả Đạt được & Đối chiếu 25 Mã Yêu cầu (`R-*`)

Áp dụng nhất quán **Phương pháp luận Thiết kế Mạng theo hướng Top-Down** (*Cài đặt và Quản trị mạng* — TS. Bùi Trọng Tùng, SoICT, HUST), đồ án đã hoàn thiện từ khâu khảo sát nghiệp vụ ngành dược phẩm, mô hình hóa yêu cầu định lượng (Chương 1), thiết kế kiến trúc logic đa vùng – đa lớp (Chương 2), lựa chọn thiết bị thương mại ánh xạ Packet Tracer 9.0.0 và dự toán TCO (Chương 3), đến triển khai bộ cấu hình chuẩn hóa 57 thiết bị / 64 liên kết cùng kiểm chứng mô phỏng lai Packet Tracer 9.0.0 + `ns-3` Digital Twin WAN (Chương 4).

Bảng 5.1 đối chiếu khép kín toàn bộ **25 mã yêu cầu (`R-REAL-01..04`, `R-HA-01..05`, `R-SCAL-01..03`, `R-INH-01..03`, `R-PERF-01..03`, `R-SEC-01..04`, `R-MGMT-01..03`)** qua toàn bộ vòng đời thiết kế:

**Bảng 5.1. Ma trận tổng kết truy vết 25 mã yêu cầu xuyên suốt Chương 1–4**

| Mã Yêu cầu | Nhóm tiêu chí | Cơ chế Hiện thực hóa (Chương 2 & 3) | Phương thức Kiểm chứng (Chương 4) | Trạng thái Hiện tại |
| :--- | :--- | :--- | :--- | :--- |
| **`R-REAL-01`** | Thực tế | Tách `ISP-A (AS 100)` / `ISP-B (AS 200)` chạy eBGP `192.0.2.0/30`; HQ/DR dùng Public PI `45.120.88.0/28` | `T10` (`show ip bgp`, không rò rỉ `10/8`) | Đạt kiểm toán tĩnh; sẵn sàng test PT GUI |
| **`R-REAL-02`** | Thực tế | `VLAN 15 DMZ` (`10.10.15.10`) + Static NAT `45.120.88.10` + **Split-Horizon DNS** (`HQ-SRV1`/`DR-SRV` vs `INET-SRV`) | `T2`, `T10` (`nslookup`, mở `shop.pharma.vn`) | Đạt kiểm toán tĩnh (đã đồng bộ DNS `DR-SRV` ở Patch 5) |
| **`R-REAL-03`** | Thực tế | Local DIA PAT (`ACL-NAT-DIA`) giảm $78\%\text{–}82\%$ tải VPN về HQ; fallback Central NAT `EDGE2` | `T1`, `T10` (`ping 8.8.8.8`, `show ip nat`) | Đạt kiểm toán tĩnh |
| **`R-REAL-04`** | Thực tế | 9 VLAN chi nhánh chuẩn GPP/GSP/PCI-DSS; HQ tách 3 Switch Access (`ACC-SW1/2`, `SRV-SW`) | `T10`, `T12` (kiểm tra port/VLAN sau Patch 2) | Đạt kiểm toán tĩnh (đã vá `BR4-OFF1` & `BR4-AP-GUEST`) |
| **`R-HA-01`** | Chịu lỗi | Dual-ISP underlay độc lập tại toàn bộ 6 sites + tuyến host `/32` khóa endpoint từng Tunnel | `T1`, `T2`, `T4` | Đạt kiểm toán tĩnh |
| **`R-HA-02`** | Chịu lỗi | Dual-Hub HQ (`EDGE1 cost 10 -> EDGE2 cost 50`) + Hub 3 (`DR-R cost 200`) + Dual-DCI (`Tunnel10/20`), OSPF `3s/9s` | `T1`, `T2`, `T7` + `EXP C` (`ns-3` Blackout ~9s) | Đạt kiểm toán tĩnh + `ns-3` định lượng |
| **`R-HA-03`** | Chịu lỗi | `CORE1/2` `LACP Po1` + HSRP `115/100` track 2 uplink + đồng bộ STP Root; `BR1` vòng chữ U (`105/100` + `LACP Po1`) | `T3`, `T4`, `T5` (tắt nguồn `BR1-SW1` / `shut Fa0/23`) | Đạt kiểm toán tĩnh |
| **`R-HA-04`** | Chịu lỗi | **Split-Scope Dual DHCP** có Guard Band (`HQ-SRV1` + `DR-SRV`) cho `BR1/2`; 8 pool Local DHCP trên `BR3-R`/`BR4-GW` | `T6`, `T7` (cấp IP sau Patch 1 `SRV-SW Fa0/1`) | Đạt kiểm toán tĩnh (đã vá `SRV-SW Fa0/1` trust) |
| **`R-HA-05`** | Chịu lỗi | Tổ hợp dự phòng 5 lớp + Dual PSU + `DR-SRV` đạt $A_{\text{BR1}} = 99{,}9974\%$, $A_{\text{HQ/BR2}} = 99{,}9574\%$, $A_{\text{BR3}} = 99{,}9075\%$ | Toán học Bảng 1.3 + `T1..T7` | Đạt định lượng & kiểm toán tĩnh |
| **`R-SCAL-01`** | Mở rộng | Công thức Supernet `10.100.(4×(n-1)).0/22` ($n=1..64$) chia VLSM 9 VLAN | Quy hoạch Bảng 2.2 + `T9` | Đạt toán học & cấu hình |
| **`R-SCAL-02`** | Mở rộng | Tách `OSPF Area 10+n` (`Area 11..14`) + `area range /22` chuẩn xác trên cả 3 Hub | `T9` (`BR1` cô lập rút sạch `/22`) | Đạt kiểm toán tĩnh |
| **`R-SCAL-03`** | Mở rộng | HQ Modular (`CORE1/2` dư cổng); 3 hạng chi nhánh chuẩn `L/M/S` tiết kiệm $56{,}4\%$ CAPEX (`BR2..4`) | Thiết kế Bảng 3.2, 3.4a + `T3`, `T5` | Đạt thiết kế & dự toán |
| **`R-INH-01`** | Kế thừa | Tích hợp `BR4` cũ (`1941`, `2950-24 PVST`, `RIPv2`, `192.168.40.0/23`) qua `VLAN 49` (**0 VNĐ** mua mới, tiết kiệm `48 triệu`) | `T8` (bao gồm Patch 3 `192.168.49.0/30` Area 14) | Đạt kiểm toán tĩnh & dự toán |
| **`R-INH-02`** | Kế thừa | 100% chuẩn mở `802.1Q`, `802.1AX LACP`, `802.1w Rapid-PVST+`, `OSPFv2/v3`, `eBGP`, `GRE/IPsec` | Kiểm tra CLI Mục 4.2 + `T8`, `T11` | Đạt $100\%$ |
| **`R-INH-03`** | Kế thừa | **Dual-Stack IPv6 (`2001:DB8:10::/48`)** + `OSPFv3 Area 0` trên `CORE1/2`, `HQ-SRV1`, `HQ-ADMIN-PC` | `T11` (`show ipv6 ospf`, `ping` IPv6) | Đạt kiểm toán tĩnh |
| **`R-PERF-01`** | Hiệu năng | Collapsed Core 2 lớp, Local DIA, `PM-WAN-QOS`, đề xuất `FQ-CoDel` giữ VoIP **`15.35 ms`**, jitter **`0.18 ms`**, loss **`0%`** | `T1`, `T2`, `T10` + **`ns-3` Mục 4.3.2** | **Đạt định lượng qua `ns-3`** |
| **`R-PERF-02`** | Hiệu năng | `PM-WAN-QOS` (`LLQ 20%` + `CBWFQ 35%` + `45%`) sau Patch 4; `FQ-CoDel` giảm `POS Sojourn p99` **`97.9%`** (xuống `3.31 ms`) | Mục 4.2 + `T12` + **`ns-3` Kịch bản 1** | **Đạt kiểm toán tĩnh & `ns-3`** |
| **`R-PERF-03`** | Hiệu năng | `ip mtu 1400` + `ip tcp adjust-mss 1360` trên 14 Tunnel; kết hợp `TCP BBR` nhanh gấp **`11.57x`** `CUBIC+1460` tại `3%` loss | `T1`, `T2`, `T7` + **`ns-3` Kịch bản 2** | **Đạt kiểm toán tĩnh & `ns-3`** |
| **`R-SEC-01`** | Bảo mật | 4 ACL cô lập vùng (`DMZ`, `GUEST`, `POS`, `COLD`) kèm mở HSRP `224.0.0.2:1985` | `T10` | Đạt kiểm toán tĩnh |
| **`R-SEC-02`** | Bảo mật | Mã hóa **GRE over IPsec** (`AES-256`, `SHA`, `DH Group 5`) trên 100% đường hầm DCI & chi nhánh | `T1`, `T2`, `T7` (`show crypto ipsec sa`) | Đạt kiểm toán tĩnh |
| **`R-SEC-03`** | Bảo mật | `DHCP Snooping` (`no option 82`, **trust `SRV-SW Fa0/1`**), `DAI`, `Port-Security max 2 restrict`, `BPDU Guard` | `T12` | Đạt kiểm toán tĩnh (đã vá Patch 1) |
| **`R-SEC-04`** | Bảo mật | Tắt Telnet, bật `SSHv2` RSA 1024 + `ACL-MGMT-VTY` trên toàn bộ 22 thiết bị doanh nghiệp | `T12` | Đạt kiểm toán tĩnh |
| **`R-MGMT-01`** | Quản trị | `AAA TACACS+` trên `HQ-SRV2` (49 client entries gồm MGMT `BR1/2` sau Patch 5) + `local` fallback | `T12` (bao gồm SSH tới `BR4-LEG-R`) | Đạt kiểm toán tĩnh (đã vá Patch 3 & 5) |
| **`R-MGMT-02`** | Quản trị | `NTPv4` + `Syslog` về `10.10.20.11` (21/22 thiết bị), `SNMP` toàn hệ thống | `T12` | Đạt kiểm toán tĩnh |
| **`R-MGMT-03`** | Quản trị | Excel công thức tự động `Chi nhánh-LAN` & `WAN`, template `configs_v2` và SOP 5 bước nhân bản `< 1h` | Mục 4.4 | Hoàn thiện đầy đủ |

---

## 2. Đánh giá Trung thực Hạn chế Khách quan & Cơ sở Thực tế

Để bảo đảm tính trung thực khoa học của một báo cáo kỹ thuật HUST, nhóm thiết kế xác nhận rõ **ranh giới tham khảo thực tế** và **4 hạn chế khách quan** cần lưu ý:

1. **Về nguồn gốc tham khảo thực tế:** Như đã minh bạch tại Mở đầu và Chương 1, **trên thực tế không có doanh nghiệp hay chuỗi nhà thuốc nào công bố công khai topology mạng nội bộ, bảng IP hay cấu hình thiết bị mạng/tường lửa ra public** vì lý do an ninh mạng, bí mật hạ tầng và tuân thủ PCI-DSS / bảo mật dữ liệu y tế. Kiến trúc của đồ án được tổng hợp khoa học từ **4 nguồn chính thống công khai**: (1) thực tiễn nghiệp vụ công khai của các chuỗi lớn (FPT Long Châu, Pharmacity, CVS Health), (2) bộ thiết kế chuẩn hãng **Cisco Validated Designs (CVD)**, (3) hành lang pháp lý **Thông tư 36/2018/TT-BYT (GSP)**, **Thông tư 02/2018/TT-BYT (GPP)**, **WHO TRS 961**, **PCI-DSS v4.0**, **NIST SP 800-41r1 / 800-82r3**, và (4) các chuẩn giao thức mở **IETF RFC / IEEE** cùng phương pháp luận **Top-Down** (*TS. Bùi Trọng Tùng, SoICT, HUST*).
2. **Trạng thái kiểm chứng Packet Tracer 9.0.0:** Toàn bộ cấu hình CLI, topology 57 thiết bị / 64 liên kết và 5 bản vá kỹ thuật đã được kiểm toán tĩnh hoàn chỉnh (`validate_all_v2_fixed.py`: **0 ERRORS**) và cung cấp kèm script vá nóng `patch_hotfix_v2.js`, nhưng **nhóm chưa tiến hành thao tác trực tiếp trên GUI Packet Tracer 9.0.0 để thu bộ ảnh chụp màn hình từng Test Case `T1..T12`**.
3. **Môi trường thực thi mô phỏng Data Plane (`ns-3`):** Do máy thực nghiệm Windows chưa cài đặt WSL2 Linux và thư viện nhị phân `ns-3`, bộ mã nguồn C++17 chuẩn `ns-3.42+` đã được kiểm tra chặt chẽ cú pháp qua `g++ -std=c++17 -fsyntax-only` (`0` lỗi) để sẵn sàng chạy `./ns3 run` trên Linux/WSL2, còn các số liệu CSV và 3 biểu đồ PNG được sinh từ bộ mô phỏng sự kiện rời rạc cấp gói tin bằng Python cài đặt tương đương từng thuật toán. Hệ thống cũng chưa đo kiểm trên router vật lý thực tế dưới tải mã hóa IPsec AES-256 phần cứng.
4. **Giới hạn chức năng trên thiết bị giả lập:** Switch `3650` trong PT 9.0.0 không hỗ trợ Stateful Firewall/ZBFW (vùng DMZ đang dùng Stateless Extended ACL `src eq 80/443 -> dst gt 1023`), chưa triển khai xác thực đầu cuối `IEEE 802.1X / NAC`, đang dùng `SNMPv2` thay vì `SNMPv3 authPriv`, và IPv6 Dual-Stack mới triển khai ở trục lõi HQ (với `v6gw` tĩnh trỏ `CORE1`).

---

## 3. Hướng Phát triển Thực tế

Từ nền tảng kiến trúc `v2` và các kết quả thực nghiệm từ `ns-3`, hệ thống được đề xuất **5 lộ trình nâng cấp khi đưa ra môi trường vận hành sản xuất (Production)**:

1. **Nâng cấp vùng DMZ & POS lên Stateful NGFW (`NIST SP 800-41 Rev. 1`):** Đặt cặp tường lửa thế hệ mới (NGFW) chạy HA Active/Standby thay thế Stateless ACL trên `CORE1/2` cho `VLAN 15 (DMZ)` và `VLAN 10 (POS)`, bổ sung IPS/IDS kiểm tra sâu gói tin HTTP/HTTPS đặt thuốc.
2. **Chuyển tiếp từ OSPF tĩnh sang SD-WAN kết hợp `FQ-CoDel` & `TCP BBR`:** Áp dụng bộ chọn đường thích nghi theo SLA (**SLA-Aware Path Selection** dùng bộ lọc **EWMA + Hysteresis + Hold-down Timer**) để tự động né *Brownout* đường truyền dưới $2$–$3\text{ s}$; triển khai **`Hierarchical Shaper + FQ-CoDel (Target 5 ms)`** trên router biên/SD-WAN và bật **`TCP BBR` + `fq` pacing** trên máy chủ `HQ-SRV1`/`DR-SRV` để tối ưu đồng bộ DCI và failover 4G.
3. **Triển khai Kiểm soát Truy cập Mạng (`IEEE 802.1X / Cisco ISE NAC`):** Xác thực danh tính thiết bị trước khi cấp quyền vào `VLAN 10 (POS)`, `VLAN 31 (COLD)`, `VLAN 40 (OFFICE)`, ngăn chặn hoàn toàn rủi ro giả mạo địa chỉ MAC đối với `Port-Security` thuần L2.
4. **Nâng cấp Giám sát Bảo mật lên `SNMPv3 authPriv` & SIEM:** Chuyển toàn bộ chuỗi cộng đồng `PharmaRO/RW` sang **SNMPv3 (`RFC 3414`)** có xác thực SHA-2 và mã hóa AES, tích hợp với hệ thống giám sát tập trung (Zabbix/LibreNMS) và lưu trữ Syslog dài hạn phục vụ thanh tra GSP/PCI-DSS.
5. **Mở rộng IPv6 Dual-Stack toàn diện & Chuẩn hóa Thay thế Cụm Kế thừa `BR4`:** Mở rộng `OSPFv3` + `HSRPv6` từ lõi HQ ra toàn bộ 64 chi nhánh, đồng thời lập kế hoạch vòng đời thay thế dần cặp thiết bị cũ `Cisco 1941` + `2950-24` tại `BR4` sang chuẩn Catalyst `9200L/C1111` khi hết khấu hao phần cứng.

---

## 4. Tài liệu Tham khảo

*(Toàn bộ danh mục dưới đây sử dụng đúng các nguồn và URL đã được xác minh chính thức trong hồ sơ dự án.)*

### 4.1. Phương pháp luận Học thuật & Thực tiễn Nghiệp vụ Chuỗi Nhà thuốc Công khai
1. **TS. Bùi Trọng Tùng** (SoICT, Đại học Bách khoa Hà Nội) — *Giáo trình & Bài giảng "Cài đặt và Quản trị mạng" (Phương pháp luận Thiết kế mạng Top-Down, Chương 2 "Thiết kế mạng LAN")*.
2. **Thực tiễn vận hành công khai của các chuỗi bán lẻ dược phẩm** (*FPT Long Châu*, *Pharmacity*, *CVS Health*) về phân tầng quy mô cửa hàng, bán hàng ERP/POS liên thông thời gian thực, giám sát kho lạnh GSP $+2^\circ\text{C}$–$+8^\circ\text{C}$ và tích hợp hạ tầng sau M&A *(lưu ý: không sử dụng topology hay cấu hình nội bộ không công khai của bất kỳ doanh nghiệp nào)*.

### 4.2. Kiến trúc Doanh nghiệp & Tài liệu Kỹ thuật Cisco (Cisco Validated Designs)
3. **Cisco Systems** — *Enterprise Campus 3.0 Architecture: Overview and Framework*: https://www.cisco.com/c/en/us/td/docs/solutions/Enterprise/Campus/campover.html
4. **Cisco Systems** — *Cisco Enterprise Campus Infrastructure Design Guide*: https://www.cisco.com/c/dam/global/shared/assets/pdf/cisco_enterprise_campus_infrastructure_design_guide.pdf
5. **Cisco Validated Design** — *Campus LAN and Wireless LAN Solution Design Guide*: https://www.cisco.com/c/en/us/td/docs/solutions/CVD/Campus/cisco-campus-lan-wlan-design-guide.html
6. **Cisco Design Zone** — *Cisco SAFE Secure Campus & Secure Edge Architecture Guides*: https://www.cisco.com/go/safe | https://www.cisco.com/c/en/us/solutions/collateral/enterprise/design-zone-security/safe-secure-campus-architecture-guide.html | https://www.cisco.com/c/en/us/solutions/collateral/enterprise/design-zone-security/safe-secure-edge-architecture-guide.html | https://www.cisco.com/c/en/us/solutions/design-zone/networking-solutions/security.html
7. **Cisco Validated Design** — *Cisco Unified Branch Design Guide* (*Small & Large Branch Deployment Guides*): https://www.cisco.com/c/en/us/td/docs/solutions/CVD/Campus/cisco_unified_branch_design_guide.html | https://www.cisco.com/c/en/us/td/docs/solutions/CVD/Campus/cisco-unified-branch-small-branch-deployment-guide.html | https://www.cisco.com/c/en/us/td/docs/solutions/CVD/Campus/cisco-unified-branch-large-branch-deployment-guide.html
8. **Cisco Systems** — *Business Ready Branch Solutions for Enterprise and Small Office: Reference Design Guide*: https://www.cisco.com/c/en/us/td/docs/solutions/Enterprise/Branch/BRBranch/BRBranch.html
9. **Cisco Validated Design** — *Cisco VPN WAN Technology Design Guide*: https://www.cisco.com/c/dam/en/us/td/docs/solutions/CVD/Aug2014/CVD-VPNWANDesignGuide-AUG14.pdf
10. **Cisco Validated Design** — *Cisco Catalyst SD-WAN Design Guide & Security Policy Design Guide*: https://www.cisco.com/c/en/us/td/docs/solutions/CVD/SDWAN/cisco-sdwan-design-guide.html | https://www.cisco.com/c/en/us/td/docs/solutions/CVD/SDWAN/cisco-sdwan-security-policy-design-guide.html
11. **Cisco Validated Solution Profiles** — *Validated Profile: Retail (Non-Fabric and SD-WAN) Vertical* & *Cisco PCI Solution for Retail Design Guide*: https://www.cisco.com/c/en/us/td/docs/cloud-systems-management/network-automation-and-management/catalyst-center/cisco-validated-solution-profiles/validated-profile-retail-non-fabric-sd-wan.html | https://www.cisco.com/c/en/us/td/docs/solutions/Verticals/PCI_Retail_DG/PCI_Retail_Design_Guide/ch3_PCI.html
12. **Cisco Technical References (OSPF, BGP, GRE/IPsec, HSRP, STP, EtherChannel, DHCP/DNS & Hardware):**
    - *OSPF Design Guide (Doc ID: 7039)*: https://www.cisco.com/c/en/us/support/docs/ip/open-shortest-path-first-ospf/7039-1.html
    - *OSPF Route Summarization* & *Configuring OSPF*: https://www.cisco.com/c/en/us/td/docs/switches/lan/catalyst9400/software/release/17-6/configuration_guide/rtg/b_176_rtg_cfg_catalyst_9400_book/m_ospf-route-summarization.html | https://www.cisco.com/c/en/us/td/docs/switches/lan/catalyst9400/software/release/17-6/configuration_guide/rtg/b_176_rtg_cfg_catalyst_9400_book/config-ospf.html
    - *Configure Routing Protocol Redistribution* & *Protocol-Independent Configuration Guide*: https://www.cisco.com/c/en/us/support/docs/ip/enhanced-interior-gateway-routing-protocol-eigrp/8606-redist-00.html | https://www.cisco.com/c/en/us/td/docs/ios-xml/ios/iprt_pi/configuration/guide/iri-pi-xe-3se-3560cg-guide.html
    - *BGP Load Sharing in Multihomed Environments*: https://www.cisco.com/c/en/us/support/docs/ip/border-gateway-protocol-bgp/13762-40-03.html
    - *GRE over IPsec*: https://www.cisco.com/c/en/us/td/docs/ios-xml/ios/interface/configuration/xe-17/ir-xe-17-book/ir-gre-ipsec.html | https://www.cisco.com/c/en/us/support/docs/security/ipsec-vpn/200470-Configuration-Examples-for-GRE-over-IPse.html
    - *HSRP Features & Configuring HSRP*: https://www.cisco.com/c/en/us/support/docs/ip/hot-standby-router-protocol-hsrp/10583-62-00.html | https://www.cisco.com/c/en/us/td/docs/switches/lan/catalyst9300/software/release/17_9/configuration_guide/ip_addr/b_179_ip_addr_9300_cg/configuring_hsrp.html
    - *Understand Rapid Spanning Tree (802.1w)*, *Catalyst 2950 STP* & *EtherChannel (802.3ad)*: https://www.cisco.com/c/en/us/support/docs/lan-switching/spanning-tree-protocol/24062-146.html | http://www.cisco.com/en/US/docs/switches/lan/catalyst2950/software/release/12.1_9_ea1/configuration/guide/swstp.html | https://www.cisco.com/c/en/us/td/docs/switches/lan/catalyst9200/software/release/16-9/configuration_guide/lyr2/b_169_lyr2_9200_cg/b_169_lyr2_9200_cg_chapter_011.html
    - *DHCP Configuration Guide*, *DHCP Relay Agent*, *DHCP High Availability* & *DNS Configuration Guide*: https://www.cisco.com/c/en/us/td/docs/ios-xml/ios/ipaddr_dhcp/configuration/15-s/dhcp-15-s-book.html | https://www.cisco.com/c/en/us/td/docs/ios-xml/ios/ipaddr_dhcp/configuration/15-s/dhcp-15-s-book/dhcp-relay-agent.html | https://www.cisco.com/c/en/us/td/docs/routers/sdwan/configuration/security/ios-xe-17/security-book-cfg/dhcp-server-high-availability.html | https://www.cisco.com/c/en/us/td/docs/ios-xml/ios/ipaddr_dns/configuration/xe-3s/dns-xe-3s-book/dns-cfg-dns.html
    - *Cisco 2900 Series ISR*, *Catalyst 2960 Series* & *Catalyst 9300 Guides*: https://www.cisco.com/c/en/us/products/routers/2900-series-integrated-services-routers-isr/index.html | https://www.cisco.com/c/en/us/products/switches/catalyst-2960-series-switches/index.html | https://www.cisco.com/c/en/us/support/switches/catalyst-9300-series-switches/products-installation-and-configuration-guides-list.html

### 4.3. Văn bản Pháp lý Ngành Dược & Tiêu chuẩn Bảo mật Quốc tế
13. **Bộ Y tế Việt Nam — Thông tư số 36/2018/TT-BYT** (*Thực hành tốt bảo quản thuốc, nguyên liệu làm thuốc — GSP*): https://vbpl.vn/TW/Pages/vbpq-toanvan.aspx?ItemID=135494 | https://thuvienphapluat.vn/van-ban/Doanh-nghiep/Thong-tu-36-2018-TT-BYT-Thuc-hanh-tot-bao-quan-thuoc-nguyen-lieu-lam-thuoc-398370.aspx
14. **Bộ Y tế Việt Nam — Thông tư số 02/2018/TT-BYT** (*Thực hành tốt cơ sở bán lẻ thuốc — GPP*): https://vbpl.vn/TW/Pages/vbpq-toanvan.aspx?ItemID=129485
15. **Tổ chức Y tế Thế giới (WHO)** — *Technical Report Series No. 961 (2011), Annex 9 (TTSPPs)*: https://www.who.int/publications/m/item/Annex-9-trsno-961
16. **PCI Security Standards Council** — *PCI-DSS v4.0 (Document Library)*: https://www.pcisecuritystandards.org/document_library/
17. **NIST SP 800-41 Rev. 1** (*Guidelines on Firewalls and Firewall Policy*): https://csrc.nist.gov/publications/detail/sp/800-41/rev-1/final
18. **NIST SP 800-82 Rev. 3** (*Guide to Operational Technology (OT) Security*): https://csrc.nist.gov/pubs/sp/800/82/r3/final | https://doi.org/10.6028/NIST.SP.800-82r3

### 4.4. Chuẩn Kỹ thuật Quốc tế (IETF RFC & IEEE)
19. **Định tuyến & VPN:** `RFC 4271` (BGP-4: https://datatracker.ietf.org/doc/html/rfc4271 | https://www.rfc-editor.org/info/rfc4271), `RFC 2328` (OSPFv2: https://datatracker.ietf.org/doc/html/rfc2328), `RFC 5340` (OSPFv3 IPv6: https://datatracker.ietf.org/doc/html/rfc5340), `RFC 2453` (RIPv2: https://www.rfc-editor.org/info/rfc2453), `RFC 2784` (GRE: https://datatracker.ietf.org/doc/html/rfc2784), `RFC 4301` (IPsec: https://datatracker.ietf.org/doc/html/rfc4301), `RFC 2281` (HSRP: https://datatracker.ietf.org/doc/html/rfc2281 | https://www.rfc-editor.org/rfc/rfc2281).
20. **Dịch vụ Mạng, QoS & Quản trị:** `RFC 2131` (DHCP: https://www.rfc-editor.org/info/rfc2131), `RFC 1542` (DHCP Relay: https://www.rfc-editor.org/info/rfc1542), `RFC 6950` (DNS Architectural Considerations: https://www.rfc-editor.org/info/rfc6950), `RFC 4594` (DiffServ QoS: https://datatracker.ietf.org/doc/html/rfc4594 | https://www.rfc-editor.org/rfc/rfc4594.txt), `RFC 8907` (TACACS+: https://www.rfc-editor.org/info/rfc8907 | https://datatracker.ietf.org/doc/rfc8907/), `RFC 5905` (NTPv4: https://www.rfc-editor.org/info/rfc5905), `RFC 5424` (Syslog: https://www.rfc-editor.org/info/rfc5424), `RFC 4251` (SSH: https://datatracker.ietf.org/doc/html/rfc4251), `RFC 3414` (SNMPv3 USM: https://datatracker.ietf.org/doc/html/rfc3414).
21. **Chuẩn Chuyển mạch IEEE:** `IEEE 802.1AX-2020` (Link Aggregation / LACP: https://standards.ieee.org/standard/802_1AX-2020.html | https://1.ieee802.org/bridging/link-aggregation/), `IEEE 802.1w` / `IEEE 802.1D-2004` (RSTP: https://standards.ieee.org/ieee/802.1w/2869/ | https://standards.ieee.org/standard/802_1D-2004.html).

### 4.5. Tài liệu Nền tảng Mô phỏng `ns-3` Chính thức (`nsnam.org`)
22. **Tài liệu Tổng quan & Phát hành `ns-3`:** https://www.nsnam.org/ | https://www.nsnam.org/releases/ | https://www.nsnam.org/docs/release/ | https://www.nsnam.org/docs/installation/html/ | https://www.nsnam.org/documentation/ | https://www.nsnam.org/doxygen/
23. **Thư viện Mô hình `ns-3` (`TrafficControl`, `QueueDisc`, `TCP`, `ErrorModel`, `FlowMonitor`, `Routing`):**
    - https://www.nsnam.org/docs/models/html/
    - https://www.nsnam.org/docs/models/html/point-to-point.html
    - https://www.nsnam.org/docs/models/html/traffic-control.html
    - https://www.nsnam.org/docs/models/html/queue-discs.html
    - https://www.nsnam.org/docs/models/html/prio.html
    - https://www.nsnam.org/docs/models/html/fq-codel.html
    - https://www.nsnam.org/docs/models/html/cobalt.html
    - https://www.nsnam.org/docs/models/html/red.html
    - https://www.nsnam.org/docs/models/html/codel.html
    - https://www.nsnam.org/docs/models/html/pfifo-fast.html
    - https://www.nsnam.org/docs/models/html/tbf.html
    - https://www.nsnam.org/docs/models/html/tcp.html
    - https://www.nsnam.org/docs/models/html/error-model.html
    - https://www.nsnam.org/docs/models/html/flow-monitor.html
    - https://www.nsnam.org/docs/models/html/routing-overview.html

---

## 5. Phụ lục Dự án (Tài liệu & Mã nguồn Đi kèm)

- **Phụ lục A — Bảng Quy hoạch IP, VLAN, Tunnel và Đấu nối 64 Liên kết:** [PT_ke_hoach_IP_va_thiet_bi_v2.xlsx](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Package_1_Cisco_PacketTracer/PT_ke_hoach_IP_va_thiet_bi_v2.xlsx) (7 sheets có công thức tự động).
- **Phụ lục B — Bộ Cấu hình CLI Đầy đủ (24 Thiết bị + 5 Server) & Script Packet Tracer 9.0.0:** [PT_cau_hinh_chi_tiet_v2.txt](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Package_1_Cisco_PacketTracer/PT_cau_hinh_chi_tiet_v2.txt), thư mục [configs_v2](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Package_1_Cisco_PacketTracer/configs_v2), [build_pharma_v2.js](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Package_1_Cisco_PacketTracer/build_pharma_v2.js), [patch_hotfix_v2.js](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Package_1_Cisco_PacketTracer/patch_hotfix_v2.js), và mô hình [Pharma_Enterprise_Network_v2.pkt](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Package_1_Cisco_PacketTracer/Pharma_Enterprise_Network_v2.pkt).
- **Phụ lục C — Hướng dẫn Vá nóng & Thực thi 12 Kịch bản Kiểm thử (`T1..T12`):** [Huong_dan_kiem_thu_12_kich_ban_v2.md](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Package_1_Cisco_PacketTracer/Huong_dan_kiem_thu_12_kich_ban_v2.md).
- **Phụ lục D — Bộ Mô phỏng Data Plane & Tối ưu Thuật toán `ns-3` (`C++17` + `Python` + CSV/PNG):** Thư mục [ns3_simulation](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Package_2_ns3_Simulation/ns3_simulation), gồm [HUONG_DAN_MO_PHONG_NS3.md](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Package_2_ns3_Simulation/ns3_simulation/HUONG_DAN_MO_PHONG_NS3.md), [Thuyet_minh_Toi_uu_Kich_ban_1_AQM_QoS.md](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Package_2_ns3_Simulation/ns3_simulation/Thuyet_minh_Toi_uu_Kich_ban_1_AQM_QoS.md), [Thuyet_minh_Toi_uu_Kich_ban_2_TCP_WAN.md](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Package_2_ns3_Simulation/ns3_simulation/Thuyet_minh_Toi_uu_Kich_ban_2_TCP_WAN.md), 3 file dữ liệu `.csv` và 3 biểu đồ `.png` trong [results](file:///c:/Users/Admin/Documents/T%C3%A0i%20li%E1%BB%87u%20c%E1%BB%A7a%20TAnh/2026.1/TK_CD_QTM/Project/Package_2_ns3_Simulation/ns3_simulation/results_python_reference).
