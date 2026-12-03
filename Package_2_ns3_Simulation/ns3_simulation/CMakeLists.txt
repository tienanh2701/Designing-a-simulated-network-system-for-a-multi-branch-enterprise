# ==============================================================================
# CMakeLists.txt — ns-3.38 / ns-3.42+ Digital Twin WAN Simulation Suite
# Du an: Thiet ke Mang Doanh nghiep Chuoi Nha thuoc & Duoc pham (v2)
#
# QUAN TRONG — TRANH LOI "multiple definition of 'main'":
#   KHONG copy nguyen thu muc `ns3_simulation/` vao `<ns-3-dir>/scratch/ns3_simulation/`
#   vi `scratch/CMakeLists.txt` mac dinh cua ns-3 se gom tat ca file `.cc` trong cung
#   thu muc con thanh 1 file thuc thi duy nhat va gay trung ham `main()`.
#
# Cach dung KHUYEN NGHI (tu dong hoac thu cong):
#   Cach 1 (Tu dong 1 lenh - Khuyen nghi):
#     bash run_all_ns3.sh /duong/dan/toi/ns-3.42
#
#   Cach 2 (Copy le tung file .cc truc tiep vao <ns-3-dir>/scratch/):
#     rm -rf <ns-3-dir>/scratch/ns3_simulation
#     cp pharma_wan_baseline.cc pharma_opt_scenario1_aqm_qos.cc pharma_opt_scenario2_tcp_wan.cc <ns-3-dir>/scratch/
#     cd <ns-3-dir>
#     ./ns3 configure --build-profile=optimized
#     ./ns3 build pharma_wan_baseline pharma_opt_scenario1_aqm_qos pharma_opt_scenario2_tcp_wan
#     ./ns3 run "pharma_wan_baseline --mode=all --outDir=$PWD/results"
#     ./ns3 run "pharma_opt_scenario1_aqm_qos --scheme=All --outDir=$PWD/results"
#     ./ns3 run "pharma_opt_scenario2_tcp_wan --mode=all --outDir=$PWD/results"
#
# (File CMakeLists.txt nay chi dung khi bien dich dang contrib/standalone ngoai scratch.)
# ==============================================================================

set(PHARMA_NS3_LIBS
    ${libcore}
    ${libnetwork}
    ${libinternet}
    ${libpoint-to-point}
    ${libapplications}
    ${libtraffic-control}
    ${libflow-monitor}
    ${libinternet-apps}
)

if(COMMAND build_exec)
  build_exec(
    EXECNAME pharma_wan_baseline
    SOURCE_FILES pharma_wan_baseline.cc
    LIBRARIES_TO_LINK ${PHARMA_NS3_LIBS}
    EXECUTABLE_DIRECTORY_PATH ${CMAKE_OUTPUT_DIRECTORY}/scratch
  )

  build_exec(
    EXECNAME pharma_opt_scenario1_aqm_qos
    SOURCE_FILES pharma_opt_scenario1_aqm_qos.cc
    LIBRARIES_TO_LINK ${PHARMA_NS3_LIBS}
    EXECUTABLE_DIRECTORY_PATH ${CMAKE_OUTPUT_DIRECTORY}/scratch
  )

  build_exec(
    EXECNAME pharma_opt_scenario2_tcp_wan
    SOURCE_FILES pharma_opt_scenario2_tcp_wan.cc
    LIBRARIES_TO_LINK ${PHARMA_NS3_LIBS}
    EXECUTABLE_DIRECTORY_PATH ${CMAKE_OUTPUT_DIRECTORY}/scratch
  )
else()
  cmake_minimum_required(VERSION 3.16)
  project(pharma_ns3_digital_twin LANGUAGES CXX)
  set(CMAKE_CXX_STANDARD 17)
  set(CMAKE_CXX_STANDARD_REQUIRED ON)

  find_package(ns3 CONFIG REQUIRED)

  foreach(target_name IN ITEMS
      pharma_wan_baseline
      pharma_opt_scenario1_aqm_qos
      pharma_opt_scenario2_tcp_wan)
    add_executable(${target_name} ${target_name}.cc)
    target_link_libraries(${target_name} PRIVATE ${PHARMA_NS3_LIBS})
  endforeach()
endif()
