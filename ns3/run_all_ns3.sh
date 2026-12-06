#!/usr/bin/env bash
# ==============================================================================
# run_all_ns3.sh — Script 1 chạm Build & Chạy toàn bộ 3 kịch bản ns-3 trên Ubuntu
# Dự án: Thiết kế Mạng Chuỗi Nhà thuốc v2 (Digital Twin WAN)
#
# Cách dùng:
#   bash run_all_ns3.sh                      # Tự tìm thư mục ns-3
#   bash run_all_ns3.sh ~/ns-allinone-3.42/ns-3.42
# ==============================================================================

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
OUT_DIR="${SCRIPT_DIR}/results"
mkdir -p "$OUT_DIR"

LOG_FILE="${OUT_DIR}/run_ns3_full.log"
: > "$LOG_FILE"

log() {
    echo "$*" | tee -a "$LOG_FILE"
}

# 1. Xác định thư mục gốc ns-3
NS3_DIR="${1:-${NS3_DIR:-}}"
if [[ -z "$NS3_DIR" ]]; then
    for cand in         "$HOME"/ns-allinone-*/ns-3*         "$HOME"/ns-3*         /opt/ns-allinone-*/ns-3*         /opt/ns-3*         /usr/local/ns-3*; do
        if [[ -d "$cand" && ( -x "$cand/ns3" || -x "$cand/waf" ) ]]; then
            NS3_DIR="$cand"
            break
        fi
    done
fi

if [[ -z "$NS3_DIR" || ! -d "$NS3_DIR" ]]; then
    log "[LOI] Khong tim thay thu muc ns-3!"
    log "Hay truyen duong dan truc tiep, vi du:"
    log "  bash run_all_ns3.sh ~/ns-allinone-3.42/ns-3.42"
    exit 1
fi

NS3_DIR="$(cd "$NS3_DIR" && pwd)"
log "======================================================================"
log "[ns-3] Thu muc ns-3   : $NS3_DIR"
log "[ns-3] Thu muc ket qua: $OUT_DIR"
log "======================================================================"

# 2. Dọn thư mục lỗi cũ scratch/ns3_simulation (tránh multiple definition of main)
if [[ -d "${NS3_DIR}/scratch/ns3_simulation" ]]; then
    log "[CLEAN] Xoa thu muc gay xung dot: ${NS3_DIR}/scratch/ns3_simulation"
    rm -rf "${NS3_DIR}/scratch/ns3_simulation"
fi

# 3. Copy 3 file C++ độc lập trực tiếp vào <ns-3>/scratch/
TARGETS=(
    "pharma_wan_baseline"
    "pharma_opt_scenario1_aqm_qos"
    "pharma_opt_scenario2_tcp_wan"
)

for t in "${TARGETS[@]}"; do
    src="${SCRIPT_DIR}/${t}.cc"
    if [[ ! -f "$src" ]]; then
        log "[LOI] Thieu file nguon: $src"
        exit 1
    fi
    cp -f "$src" "${NS3_DIR}/scratch/${t}.cc"
    log "[COPY] ${t}.cc -> ${NS3_DIR}/scratch/${t}.cc"
done

cd "$NS3_DIR"

# 4. Cấu hình & Build theo CMake (./ns3) hoặc Waf (./waf)
run_target() {
    local name="$1"
    local args="$2"
    log ""
    log "----------------------------------------------------------------------"
    log "[RUN] ${name} ${args}"
    log "----------------------------------------------------------------------"
    if [[ "$BUILD_TOOL" == "ns3" ]]; then
        ./ns3 run "${name} ${args}" 2>&1 | tee -a "$LOG_FILE"
    else
        ./waf --run "${name} ${args}" 2>&1 | tee -a "$LOG_FILE"
    fi
}

if [[ -x "./ns3" ]]; then
    BUILD_TOOL="ns3"
    log "[BUILD] Phat hien ns-3 CMake (./ns3). Dang configure (optimized)..."
    ./ns3 configure --build-profile=optimized 2>&1 | tee -a "$LOG_FILE"
    log "[BUILD] Dang bien dich 3 chuong trinh C++..."
    ./ns3 build pharma_wan_baseline pharma_opt_scenario1_aqm_qos pharma_opt_scenario2_tcp_wan 2>&1 | tee -a "$LOG_FILE"
elif [[ -x "./waf" ]]; then
    BUILD_TOOL="waf"
    log "[BUILD] Phat hien ns-3 Waf (./waf). Dang configure (-d optimized)..."
    ./waf configure -d optimized 2>&1 | tee -a "$LOG_FILE"
    log "[BUILD] Dang bien dich..."
    ./waf build 2>&1 | tee -a "$LOG_FILE"
else
    log "[LOI] Khong tim thay ./ns3 hoac ./waf trong $NS3_DIR"
    exit 1
fi

# 5. Chạy đủ 3 kịch bản C++ (Baseline + Opt1 AQM/QoS + Opt2 TCP/BBR + TimeSeries)
run_target "pharma_wan_baseline" "--mode=all --outDir='${OUT_DIR}'"
run_target "pharma_opt_scenario1_aqm_qos" "--scheme=All --outDir='${OUT_DIR}'"
run_target "pharma_opt_scenario2_tcp_wan" "--mode=all --outDir='${OUT_DIR}'"

# Nếu chưa có timeseries riêng (dự phòng), chạy thêm timeseries trên ISP-B
if [[ ! -f "${OUT_DIR}/ns3_timeseries_Bbr_ISP-B.csv" ]]; then
    run_target "pharma_opt_scenario2_tcp_wan" "--mode=timeseries --linkProfile=ISP-B --outDir='${OUT_DIR}'"
fi

# 6. Vẽ 3 biểu đồ PNG chuẩn báo cáo (300 DPI)
log ""
log "[PLOT] Kiem tra Python va ve 3 bieu do PNG..."
if python3 -c "import matplotlib, numpy" >/dev/null 2>&1; then
    python3 "${SCRIPT_DIR}/plot_from_ns3_csv.py" --csv-dir "${OUT_DIR}" --out-dir "${OUT_DIR}" 2>&1 | tee -a "$LOG_FILE"
else
    log "[CANH BAO] Thieu thu vien python3 matplotlib/numpy."
    log "Hay chay: pip3 install matplotlib numpy (hoac sudo apt install python3-matplotlib python3-numpy)"
    log "Sau do chay: python3 "${SCRIPT_DIR}/plot_from_ns3_csv.py" --csv-dir "${OUT_DIR}" --out-dir "${OUT_DIR}""
fi

log ""
log "======================================================================"
log "[HOAN TAT] Danh sach file ket qua trong ${OUT_DIR}:"
ls -lh "${OUT_DIR}" | tee -a "$LOG_FILE"
log "======================================================================"
