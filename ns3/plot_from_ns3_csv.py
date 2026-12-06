#!/usr/bin/env python3
"""
plot_from_ns3_csv.py
Ve 3 bieu do bao cao PNG (300 DPI) truc tiep tu cac file CSV do ma nguon C++ ns-3 sinh ra
(pharma_wan_baseline.cc, pharma_opt_scenario1_aqm_qos.cc, pharma_opt_scenario2_tcp_wan.cc),
dong thoi tuong thich nguoc voi cac file CSV tham chieu tu script Python DES.

Cach dung:
    python3 plot_from_ns3_csv.py --csv-dir ./results --out-dir ./results
"""

from __future__ import annotations

import argparse
import csv
import re
from pathlib import Path
from typing import Dict, List, Optional, Tuple

import matplotlib

matplotlib.use("Agg")
import matplotlib.gridspec as gridspec
import matplotlib.pyplot as plt
import numpy as np


# ---------------------------------------------------------------------------
# Helpers doc CSV an toan & chuan hoa schema C++ ns-3 / Python DES
# ---------------------------------------------------------------------------

def _resolve_csv(csv_dir: Path, candidates: List[str]) -> Optional[Path]:
    for name in candidates:
        p = csv_dir / name
        if p.is_file():
            return p
    return None


def _read_csv_rows(path: Path) -> List[Dict[str, str]]:
    with path.open("r", encoding="utf-8", newline="") as fh:
        return list(csv.DictReader(fh))


def _fval(row: Dict[str, str], *keys: str, default: float = 0.0) -> float:
    for k in keys:
        if k in row and row[k] not in ("", None, "N/A", "nan"):
            try:
                return float(row[k])
            except ValueError:
                pass
    return default


def _ival(row: Dict[str, str], *keys: str, default: int = 0) -> int:
    return int(round(_fval(row, *keys, default=float(default))))


def _sval(row: Dict[str, str], *keys: str, default: str = "") -> str:
    for k in keys:
        if k in row and row[k] is not None:
            return str(row[k]).strip()
    return default


# ---------------------------------------------------------------------------
# Fig 1: Baseline Digital Twin WAN (Bufferbloat, Loss Models, Blackout/Brownout)
# ---------------------------------------------------------------------------

def plot_fig1_baseline(csv_path: Path, out_png: Path) -> None:
    rows = _read_csv_rows(csv_path)
    plt.rcParams.update({
        "font.family": "DejaVu Sans",
        "font.size": 9.5,
        "axes.titlesize": 11,
        "axes.titleweight": "bold",
        "axes.labelsize": 9.8,
        "legend.fontsize": 8.2,
    })

    fig = plt.figure(figsize=(14.8, 10.0), dpi=300)
    fig.patch.set_facecolor("white")
    gs = gridspec.GridSpec(2, 2, height_ratios=[1.0, 1.05], hspace=0.35, wspace=0.24)

    # --- Panel (a): EXP_A_BUFFERBLOAT ---
    ax1 = fig.add_subplot(gs[0, 0])
    exp_a = [r for r in rows if _sval(r, "experiment") == "EXP_A_BUFFERBLOAT"]
    fifo_rows = sorted(
        [r for r in exp_a if _sval(r, "queue_disc") == "fifo"],
        key=lambda r: _fval(r, "load_pct"),
    )
    pfifo_rows = sorted(
        [r for r in exp_a if _sval(r, "queue_disc") == "pfifo_fast"],
        key=lambda r: _fval(r, "load_pct"),
    )

    if fifo_rows:
        loads = [_ival(r, "load_pct") for r in fifo_rows]
        ax1.plot(loads, [_fval(r, "voip_delay_p99_ms") for r in fifo_rows], "o-", color="#C0392B", lw=2.2, label="FIFO DropTail: VoIP Delay p99")
        ax1.plot(loads, [_fval(r, "voip_delay_mean_ms") for r in fifo_rows], "s--", color="#E67E22", lw=1.8, label="FIFO DropTail: VoIP Delay Mean")
        ax1.plot(loads, [_fval(r, "sojourn_p99_ms") for r in fifo_rows], "^:", color="#8E44AD", lw=1.9, label="FIFO Queue SojournTime p99")
        if pfifo_rows:
            ax1.plot(
                [_ival(r, "load_pct") for r in pfifo_rows],
                [_fval(r, "voip_delay_p99_ms") for r in pfifo_rows],
                "d-.",
                color="#2980B9",
                lw=1.8,
                label="PfifoFast (No DSCP Map): VoIP p99",
            )
        ax1.axhline(150.0, color="#1E8449", ls="--", lw=1.6, label="ITU-T G.114 Limit (150 ms)")
        max_y = max(
            260.0,
            max(_fval(r, "voip_delay_p99_ms") for r in fifo_rows) * 1.18,
            max(_fval(r, "sojourn_p99_ms") for r in fifo_rows) * 1.18,
        )
        ax1.axhspan(150.0, max_y, color="#FADBD8", alpha=0.35)
        ax1.set_xticks(loads)
        ax1.set_ylim(0, max_y)

        sat = next((r for r in fifo_rows if _ival(r, "load_pct") == 120), fifo_rows[-1])
        jit_val = _fval(sat, "voip_jitter_p95_ms", "voip_jitter_mean_ms")
        jit_lbl = "Jitter p95" if "voip_jitter_p95_ms" in sat else "Jitter mean"
        ax1.annotate(
            f"{_ival(sat, 'load_pct')}% Saturation:\n"
            f"VoIP p99 = {_fval(sat, 'voip_delay_p99_ms'):.1f} ms\n"
            f"{jit_lbl} = {jit_val:.1f} ms | POS loss = {_fval(sat, 'pos_loss_pct'):.2f}%",
            xy=(_ival(sat, "load_pct"), _fval(sat, "voip_delay_p99_ms")),
            xytext=(min(loads) + 25, max_y * 0.14),
            fontsize=8.0,
            bbox=dict(boxstyle="round,pad=0.32", fc="white", ec="#C0392B", lw=1.1),
            arrowprops=dict(arrowstyle="->", color="#C0392B", lw=1.3),
        )

    ax1.set_title("(a) Queue Bufferbloat on ISP-A (20 Mbps WAN)")
    ax1.set_xlabel("Offered WAN Load (% of 20 Mbps)")
    ax1.set_ylabel("One-Way Delay / Sojourn Time (ms)")
    ax1.grid(True, linestyle=":", alpha=0.6)
    ax1.legend(loc="upper left", frameon=True, framealpha=0.94, fontsize=8.0)

    # --- Panel (b): EXP_B_ERROR_MODEL ---
    ax2 = fig.add_subplot(gs[0, 1])
    exp_b = [r for r in rows if _sval(r, "experiment") == "EXP_B_ERROR_MODEL"]
    rate_rows = sorted([r for r in exp_b if _sval(r, "error_model") == "rate"], key=lambda r: _fval(r, "loss_rate_cfg"))
    burst_rows = sorted([r for r in exp_b if _sval(r, "error_model") == "burst"], key=lambda r: _fval(r, "loss_rate_cfg"))

    if rate_rows:
        ax2.plot(
            [_fval(r, "loss_rate_cfg") * 100.0 for r in rate_rows],
            [_fval(r, "pos_goodput_mbps") for r in rate_rows],
            "o-", color="#1F618D", lw=2.2, label="RateErrorModel (Random Loss)",
        )
    if burst_rows:
        ax2.plot(
            [_fval(r, "loss_rate_cfg") * 100.0 for r in burst_rows],
            [_fval(r, "pos_goodput_mbps") for r in burst_rows],
            "s--", color="#D35400", lw=2.2, label="BurstErrorModel (BurstSize 2..6 pkts)",
        )
    ax2.axhline(9.71, color="#7F8C8D", ls=":", lw=1.4, label="Max TCP Goodput Ceiling (ISP-B 10M)")
    r_1pct = next((r for r in rate_rows if abs(_fval(r, "loss_rate_cfg") - 0.01) < 1e-4), None)
    b_1pct = next((r for r in burst_rows if abs(_fval(r, "loss_rate_cfg") - 0.01) < 1e-4), None)
    if r_1pct:
        b_txt = f"\nBurst={_fval(b_1pct, 'pos_goodput_mbps'):.2f} Mbps" if b_1pct else ""
        ax2.annotate(
            f"1% Loss:\nRandom={_fval(r_1pct, 'pos_goodput_mbps'):.2f} Mbps{b_txt}",
            xy=(1.0, _fval(r_1pct, "pos_goodput_mbps")),
            xytext=(1.75, 5.2),
            fontsize=8.3,
            bbox=dict(boxstyle="round,pad=0.3", fc="white", ec="#1F618D", lw=1),
            arrowprops=dict(arrowstyle="->", color="#1F618D", lw=1.2),
        )
    ax2.set_title("(b) TCP CUBIC Collapse on ISP-B / 4G Backup (10 Mbps)")
    ax2.set_xlabel("Configured Packet Loss Rate (%)")
    ax2.set_ylabel("Effective ERP/POS Goodput (Mbps)")
    ax2.set_xlim(-0.15, 5.25)
    ax2.set_ylim(0, 10.6)
    ax2.grid(True, linestyle=":", alpha=0.6)
    ax2.legend(loc="upper right", frameon=True, framealpha=0.92)

    # --- Panel (c): EXP_C_ROUTING_TIMELINE ---
    ax3 = fig.add_subplot(gs[1, :])
    exp_c = [r for r in rows if _sval(r, "experiment") == "EXP_C_ROUTING_TIMELINE"]
    bo_rows = sorted([r for r in exp_c if _sval(r, "scenario") == "blackout"], key=lambda r: _fval(r, "time_sec"))
    br_rows = sorted([r for r in exp_c if _sval(r, "scenario") == "brownout"], key=lambda r: _fval(r, "time_sec"))

    if br_rows:
        t_br = [_fval(r, "time_sec") for r in br_rows]
        d_br = [_fval(r, "voip_delay_mean_ms") for r in br_rows]
        ax3.plot(
            t_br, d_br, "o-", markersize=3.5, color="#C0392B", lw=2.3,
            label="Brownout at t=20s (ISP-A UP, Delay=250ms, Loss=4% -> OSPF Blind)",
        )
        br_post = [r for r in br_rows if _fval(r, "time_sec") >= 21]
        if br_post:
            br_d = float(np.mean([_fval(r, "voip_delay_mean_ms") for r in br_post]))
            br_p = float(np.mean([_fval(r, "pos_goodput_mbps") for r in br_post]))
            ax3.annotate(
                f"OSPF Blind Spot (t=20..60s):\nVoIP Delay ~{br_d:.1f} ms | POS={br_p:.2f} Mbps",
                xy=(42, br_d), xytext=(36, max(165.0, br_d * 0.7)),
                fontsize=8.5,
                bbox=dict(boxstyle="round,pad=0.35", fc="#FDEDEC", ec="#C0392B", lw=1),
                arrowprops=dict(arrowstyle="->", color="#C0392B", lw=1.2),
            )
    if bo_rows:
        t_bo = [_fval(r, "time_sec") for r in bo_rows]
        d_bo = [
            np.nan if _sval(r, "active_path") == "DOWN_OSPF_WAIT" else _fval(r, "voip_delay_mean_ms")
            for r in bo_rows
        ]
        ax3.plot(
            t_bo, d_bo, "s-", markersize=3.5, color="#2471A3", lw=2.2,
            label="Blackout at t=20s (ISP-A DOWN -> 9s Outage -> ISP-B at t=29s)",
        )
        bo_post = [r for r in bo_rows if _fval(r, "time_sec") >= 30]
        if bo_post:
            bo_d = float(np.mean([_fval(r, "voip_delay_mean_ms") for r in bo_post]))
            bo_p = float(np.mean([_fval(r, "pos_goodput_mbps") for r in bo_post]))
            ax3.annotate(
                f"After OSPF Failover (ISP-B, t>=30s):\nDelay ~{bo_d:.1f} ms | POS={bo_p:.2f} Mbps",
                xy=(38, bo_d), xytext=(35, max(55.0, bo_d + 28.0)),
                fontsize=8.5,
                bbox=dict(boxstyle="round,pad=0.35", fc="#EBF5FB", ec="#2471A3", lw=1),
                arrowprops=dict(arrowstyle="->", color="#2471A3", lw=1.2),
            )

    ax3.axvspan(20, 29, color="#F5B7B1", alpha=0.45, hatch="//", label="OSPF dead-interval=9s Total Outage Window")
    ax3.axhline(150.0, color="#1E8449", ls="--", lw=1.6, label="ITU-T G.114 Limit (150 ms)")
    ax3.axvline(20.0, color="#34495E", ls="-.", lw=1.3)
    ax3.set_title("(c) Fault Timeline at t=20s: Hard Blackout (9s OSPF Dead) vs Silent Brownout (OSPF Blind)")
    ax3.set_xlabel("Simulation Time (s)")
    ax3.set_ylabel("VoIP / SLA One-Way Delay (ms)")
    ax3.set_xlim(0, 59)
    ax3.set_ylim(0, 310)
    ax3.grid(True, linestyle=":", alpha=0.6)
    ax3.legend(loc="upper left", ncol=2, frameon=True, framealpha=0.92, fontsize=8.1)

    fig.suptitle(
        f"Digital Twin WAN Baseline Results (Source: {csv_path.name})",
        fontsize=13,
        fontweight="bold",
        y=0.975,
    )
    fig.savefig(out_png, dpi=300, bbox_inches="tight")
    plt.close(fig)


# ---------------------------------------------------------------------------
# Fig 2: Optimization Scenario 1 (AQM & QoS: FQ-CoDel / COBALT vs Cisco)
# ---------------------------------------------------------------------------

def plot_fig2_opt1_aqm(csv_path: Path, out_png: Path) -> None:
    rows = _read_csv_rows(csv_path)
    plt.rcParams.update({
        "font.family": "DejaVu Sans",
        "font.size": 9.3,
        "axes.titlesize": 10.5,
        "axes.titleweight": "bold",
        "axes.grid": True,
        "grid.alpha": 0.28,
        "grid.linestyle": "--",
    })

    schemes_order = ["DropTail", "CiscoBuggy", "CiscoFixed", "PrioRed", "Cobalt", "FqCoDel"]
    short_names = ["DropTail\n(FIFO)", "Cisco\n(Lỗi ACL)", "Cisco\n(Sửa ACL)", "Prio +\nRED", "Đề xuất\nCOBALT", "Đề xuất\nFQ-CoDel"]
    scheme_colors = {
        "DropTail": "#7f8c8d",
        "CiscoBuggy": "#e74c3c",
        "CiscoFixed": "#e67e22",
        "PrioRed": "#8e44ad",
        "Cobalt": "#1f77b4",
        "FqCoDel": "#16a085",
    }

    fig, axes = plt.subplots(2, 2, figsize=(15.0, 10.4), dpi=300)
    fig.patch.set_facecolor("white")
    fig.suptitle(
        f"Kịch bản Tối ưu 1: QoS Phân cấp & AQM vs Cisco PM-WAN-QOS (Source: {csv_path.name})",
        fontsize=12.4, fontweight="bold", y=0.98,
    )

    rows_120 = {
        _sval(r, "scheme"): r
        for r in rows
        if _sval(r, "experiment") == "load_sweep" and _ival(r, "load_pct") == 120
    }
    present = [s for s in schemes_order if s in rows_120]
    x = np.arange(len(present))

    # --- Panel (a): POS/GSP E2E Delay Mean / p95 / p99 & Packet Loss at 120% ---
    ax = axes[0, 0]
    if present:
        w = 0.26
        m_vals = [_fval(rows_120[s], "pos_delay_mean_ms") for s in present]
        p95_vals = [_fval(rows_120[s], "pos_delay_p95_ms") for s in present]
        p99_vals = [_fval(rows_120[s], "pos_delay_p99_ms") for s in present]
        loss_vals = [_fval(rows_120[s], "pos_loss_pct") for s in present]

        ax.bar(x - w, m_vals, width=w, color="#3498db", label="POS/GSP Delay Mean (ms)")
        ax.bar(x, p95_vals, width=w, color="#2980b9", label="POS/GSP Delay p95 (ms)")
        b99 = ax.bar(x + w, p99_vals, width=w, color="#16a085", label="POS/GSP Delay p99 (ms)")
        for idx_bar, bar in enumerate(b99):
            top_h = max(m_vals[idx_bar], p95_vals[idx_bar], p99_vals[idx_bar])
            ax.text(
                x[idx_bar], top_h + 3.0,
                f"{p99_vals[idx_bar]:.1f}ms\n({loss_vals[idx_bar]:.2f}% loss)",
                ha="center", va="bottom", fontsize=6.9,
                color="#c0392b" if loss_vals[idx_bar] >= 0.9 else "#145a32",
                fontweight="bold",
            )
        ax.axhline(150.0, color="#c0392b", ls=":", lw=1.6, label="Ngưỡng ITU-T G.114 (150 ms)")
        ax.set_xticks(x)
        ax.set_xticklabels([short_names[schemes_order.index(s)] for s in present], fontsize=8.3)
        ax.set_ylim(0, max(185.0, max(p99_vals) * 1.25))
    ax.set_title("(a) Độ trễ E2E POS/GSP (Mean/p95/p99) & Mất gói (Tải WAN 120%)")
    ax.set_ylabel("Độ trễ đầu-cuối (ms)")
    ax.legend(loc="upper right", fontsize=7.6, framealpha=0.93)

    # --- Panel (b): SojournTime p95 & p99 (Band 1 / POS vs Band 2) ---
    ax = axes[0, 1]
    if present:
        w = 0.26
        b1_p95 = [_fval(rows_120[s], "pos_sojourn_p95_ms", "band1_sojourn_p95_ms") for s in present]
        b1_p99 = [_fval(rows_120[s], "pos_sojourn_p99_ms", "band1_sojourn_p99_ms") for s in present]
        b2_p99 = [_fval(rows_120[s], "band2_sojourn_p99_ms") for s in present]
        lbl_b1 = "POS/GSP" if "pos_sojourn_p99_ms" in rows_120[present[0]] else "Band 1 (POS/ERP)"
        bars1 = ax.bar(x - w, b1_p95, width=w, color="#2980b9", label=f"{lbl_b1} Sojourn p95")
        bars2 = ax.bar(x, b1_p99, width=w, color="#16a085", label=f"{lbl_b1} Sojourn p99")
        bars3 = ax.bar(x + w, b2_p99, width=w, color="#e67e22", alpha=0.88, label="Band 2 (Cam/Guest) Sojourn p99")
        for bset in (bars1, bars2, bars3):
            for bar in bset:
                h = bar.get_height()
                ax.text(bar.get_x() + bar.get_width() / 2.0, h + 2.2, f"{h:.1f}", ha="center", va="bottom", fontsize=6.7, rotation=90)
        ax.set_xticks(x)
        ax.set_xticklabels([short_names[schemes_order.index(s)] for s in present], fontsize=8.3)
        ax.set_ylim(0, max(50.0, max(b1_p99 + b2_p99) * 1.25))
    ax.set_title("(b) Thời gian Lưu trú Hàng đợi SojournTime p95 / p99 (Tải 120%)")
    ax.set_ylabel("Queue Sojourn Time (ms)")
    ax.legend(loc="upper right", fontsize=7.6, framealpha=0.92)

    # --- Panel (c): VoIP Delay & Jitter vs WAN Load ---
    ax = axes[1, 0]
    ax_jit = ax.twinx()
    loads_seen = sorted({_ival(r, "load_pct") for r in rows if _sval(r, "experiment") == "load_sweep"})
    for sc in ("DropTail", "CiscoBuggy", "CiscoFixed", "Cobalt", "FqCoDel"):
        sub = sorted(
            [r for r in rows if _sval(r, "experiment") == "load_sweep" and _sval(r, "scheme") == sc],
            key=lambda r: _ival(r, "load_pct"),
        )
        if not sub:
            continue
        xs = [_ival(r, "load_pct") for r in sub]
        ys = [_fval(r, "voip_delay_mean_ms") for r in sub]
        marker = "o" if sc in ("FqCoDel", "Cobalt") else ("s" if sc == "DropTail" else "^")
        ax.plot(xs, ys, marker=marker, lw=2.1, label=f"{sc} Delay", color=scheme_colors[sc])

    ax.axhline(150.0, color="#c0392b", ls="--", lw=1.6, label="Giới hạn Delay G.114 (150 ms)")
    for sc, ls_j, col_j, mk_j in [("DropTail", ":", "#555555", "x"), ("FqCoDel", ":", "#0e6251", "d")]:
        sub = sorted(
            [r for r in rows if _sval(r, "experiment") == "load_sweep" and _sval(r, "scheme") == sc],
            key=lambda r: _ival(r, "load_pct"),
        )
        if sub:
            ax_jit.plot(
                [_ival(r, "load_pct") for r in sub],
                [_fval(r, "voip_jitter_p95_ms", "voip_jitter_ms") for r in sub],
                linestyle=ls_j, marker=mk_j, color=col_j, lw=1.7,
                label=f"{sc} Jitter (ms)",
            )
    ax_jit.axhline(30.0, color="#8e44ad", ls="-.", lw=1.2, alpha=0.75, label="Ngưỡng Jitter G.114 (30 ms)")
    ax_jit.set_ylabel("VoIP Jitter (ms)", color="#444444")
    ax_jit.set_ylim(0, 38)
    ax.set_title("(c) Độ trễ & Jitter VoIP theo Mức tải WAN vs ITU-T G.114")
    ax.set_xlabel("Mức tải cung cấp (% của WAN 20 Mbps)")
    ax.set_ylabel("Độ trễ VoIP trung bình (ms)")
    if loads_seen:
        ax.set_xticks(loads_seen)
    ax.set_ylim(0, 220)
    l1, lb1 = ax.get_legend_handles_labels()
    l2, lb2 = ax_jit.get_legend_handles_labels()
    ax.legend(l1 + l2, lb1 + lb2, loc="center left", bbox_to_anchor=(0.01, 0.46), fontsize=6.9, ncol=2, framealpha=0.94)

    # --- Panel (d): Target Sweep & VoIP Policer Rate Sweep ---
    ax = axes[1, 1]
    ax_tp = ax.twinx()
    t_vals = sorted({_ival(r, "target_ms") for r in rows if _sval(r, "experiment") == "target_sweep"})
    fq_t = {_ival(r, "target_ms"): r for r in rows if _sval(r, "experiment") == "target_sweep" and _sval(r, "scheme") == "FqCoDel"}
    cb_t = {_ival(r, "target_ms"): r for r in rows if _sval(r, "experiment") == "target_sweep" and _sval(r, "scheme") == "Cobalt"}
    if t_vals and fq_t:
        ax.plot(t_vals, [_fval(fq_t[t], "band1_sojourn_p99_ms") for t in t_vals if t in fq_t], marker="o", lw=2.3, color="#16a085", label="FQ-CoDel: Band 1 Sojourn p99 (ms)")
        ax_tp.plot(t_vals, [_fval(fq_t[t], "total_goodput_mbps") for t in t_vals if t in fq_t], marker="^", ls="--", lw=1.8, color="#d35400", label="FQ-CoDel: Tổng Goodput (Mbps)")
    if t_vals and cb_t:
        ax.plot(t_vals, [_fval(cb_t[t], "band1_sojourn_p99_ms") for t in t_vals if t in cb_t], marker="s", lw=2.3, color="#1f77b4", label="COBALT: Band 1 Sojourn p99 (ms)")
        ax_tp.plot(t_vals, [_fval(cb_t[t], "total_goodput_mbps") for t in t_vals if t in cb_t], marker="v", ls="--", lw=1.8, color="#8e44ad", label="COBALT: Tổng Goodput (Mbps)")

    vr_rows = {_ival(r, "voip_pct"): r for r in rows if _sval(r, "experiment") == "voip_rate_sweep"}
    if vr_rows:
        lines_note = ["Khảo sát VoIP Policer (38 cuộc):"]
        for vp in sorted(vr_rows):
            r_v = vr_rows[vp]
            lines_note.append(f"• {vp}% ({0.2*vp:.1f}M): Loss={_fval(r_v, 'voip_loss_pct'):.2f}% ({_sval(r_v, 'voip_g114_pass')})")
        ax.text(
            0.025, 0.965, "\n".join(lines_note), transform=ax.transAxes, va="top", ha="left", fontsize=7.4,
            bbox=dict(boxstyle="round,pad=0.35", facecolor="#f8f9f9", edgecolor="#7f8c8d", alpha=0.96),
        )
    ax.set_title("(d) Khảo sát Tham số Target (2–10 ms) & VoIP Policer (15–25%)")
    ax.set_xlabel("Ngưỡng AQM Target (ms)")
    ax.set_ylabel("Band 1 SojournTime p99 (ms)")
    if t_vals:
        ax.set_xticks(t_vals)
    ax.set_ylim(0, 35.0)
    ax_tp.set_ylabel("Tổng Goodput WAN (Mbps)")
    ax_tp.set_ylim(12.0, 23.0)
    l1, lb1 = ax.get_legend_handles_labels()
    l2, lb2 = ax_tp.get_legend_handles_labels()
    ax.legend(l1 + l2, lb1 + lb2, loc="lower right", fontsize=7.0, framealpha=0.94)

    plt.tight_layout(rect=[0, 0.01, 1, 0.94])
    fig.savefig(out_png, dpi=300)
    plt.close(fig)


# ---------------------------------------------------------------------------
# Fig 3: Optimization Scenario 2 (TCP BBR vs CUBIC/NewReno, MSS 1360, Jain)
# ---------------------------------------------------------------------------

def _load_timeseries_dir(csv_dir: Path) -> Dict[str, List[Tuple[float, float, float]]]:
    traces: Dict[str, List[Tuple[float, float, float]]] = {}
    mapping = {
        "TcpBbr": ["ns3_timeseries_Bbr_ISP-B.csv", "ns3_timeseries_TcpBbr_ISP-B.csv"],
        "TcpCubic": ["ns3_timeseries_Cubic_ISP-B.csv", "ns3_timeseries_TcpCubic_ISP-B.csv"],
        "TcpNewReno": ["ns3_timeseries_NewReno_ISP-B.csv", "ns3_timeseries_TcpNewReno_ISP-B.csv"],
    }
    for algo, fnames in mapping.items():
        fpath = _resolve_csv(csv_dir, fnames)
        if not fpath:
            continue
        pts: List[Tuple[float, float, float]] = []
        for r in _read_csv_rows(fpath):
            pts.append((_fval(r, "Time_s"), _fval(r, "Cwnd_Bytes") / 1024.0, _fval(r, "Rtt_ms")))
        if pts:
            traces[algo] = pts
    return traces


def plot_fig3_opt2_tcp(csv_path: Path, out_png: Path, csv_dir: Path) -> None:
    rows = _read_csv_rows(csv_path)
    plt.rcParams.update({
        "font.family": "DejaVu Sans",
        "font.size": 9.3,
        "axes.titlesize": 10.8,
        "axes.titleweight": "bold",
        "axes.labelsize": 9.4,
        "legend.fontsize": 7.8,
    })

    colors = {"TcpBbr": "#0b7285", "TcpCubic": "#d9480f", "TcpNewReno": "#5c7cfa"}
    labels = {
        "TcpBbr": "TCP BBR (Pacing + MSS 1360)",
        "TcpCubic": "TCP CUBIC (RFC 8312, MSS 1360)",
        "TcpNewReno": "TCP NewReno (RFC 6582, MSS 1360)",
    }
    markers = {"TcpBbr": "o", "TcpCubic": "s", "TcpNewReno": "^"}

    sweep_cache: Dict[Tuple[str, str, float], Dict[str, str]] = {}
    burst_cache: Dict[Tuple[str, float], Dict[str, str]] = {}
    mss1460_cache: Dict[Tuple[str, float], Dict[str, str]] = {}
    fairness_1c: List[Dict[str, str]] = []

    for r in rows:
        exp = _sval(r, "Experiment")
        prof = _sval(r, "Link_Profile")
        algo = _sval(r, "TCP_Algo")
        loss = round(_fval(r, "Loss_Rate_Pct"), 2)
        if exp == "LossSweep":
            sweep_cache[(prof, algo, loss)] = r
        elif exp == "BurstLoss":
            burst_cache[(algo, loss)] = r
        elif exp == "MssComparison" and _ival(r, "MSS_Bytes") == 1460:
            mss1460_cache[(algo, loss)] = r
        elif exp == "Fairness" and ("1CUBIC" in _sval(r, "Scenario_Label") or "BBR+1CUBIC" in algo):
            fairness_1c.append(r)

    fig, axes = plt.subplots(2, 2, figsize=(15.4, 10.4), dpi=300)
    fig.patch.set_facecolor("white")

    # --- Panel (a): Goodput vs Loss Rate on ISP-B (10 Mbps) ---
    ax1 = axes[0, 0]
    isp_losses = sorted({k[2] for k in sweep_cache if k[0] == "ISP-B_10M_64ms"})
    for algo in ["TcpBbr", "TcpCubic", "TcpNewReno"]:
        pts = [(l, _fval(sweep_cache[("ISP-B_10M_64ms", algo, l)], "Goodput_Mbps")) for l in isp_losses if ("ISP-B_10M_64ms", algo, l) in sweep_cache]
        if pts:
            ax1.plot([p[0] for p in pts], [p[1] for p in pts], color=colors[algo], marker=markers[algo], lw=2.3, ms=6.2, label=labels[algo])

    cub_frag_pts = [(l, _fval(mss1460_cache[("TcpCubic", l)], "Goodput_Mbps")) for l in [0.0, 1.0, 3.0] if ("TcpCubic", l) in mss1460_cache]
    if cub_frag_pts:
        ax1.plot([p[0] for p in cub_frag_pts], [p[1] for p in cub_frag_pts], color="#a61e4d", ls="--", marker="x", lw=1.8, ms=7, label="TCP CUBIC (MSS 1460 -> IP Frag)")

    for algo in ["TcpBbr", "TcpCubic"]:
        bpts = [(l, _fval(burst_cache[(algo, l)], "Goodput_Mbps")) for l in [1.0, 3.0] if (algo, l) in burst_cache]
        if bpts:
            ax1.scatter([p[0] for p in bpts], [p[1] for p in bpts], color=colors[algo], edgecolor="black", s=80, zorder=5, marker="D", label=f"{algo.replace('Tcp', '')} + BurstErrorModel")

    if ("ISP-B_10M_64ms", "TcpBbr", 1.0) in sweep_cache and ("ISP-B_10M_64ms", "TcpCubic", 1.0) in sweep_cache:
        b1 = _fval(sweep_cache[("ISP-B_10M_64ms", "TcpBbr", 1.0)], "Goodput_Mbps")
        c1 = _fval(sweep_cache[("ISP-B_10M_64ms", "TcpCubic", 1.0)], "Goodput_Mbps")
        ax1.annotate(
            f"Loss 1%: BBR {b1:.2f} Mbps\n({b1/max(0.01, c1):.1f}x CUBIC {c1:.2f} Mbps)",
            xy=(1.0, b1), xytext=(1.7, max(4.2, b1 - 1.6)),
            arrowprops=dict(arrowstyle="->", color="#0b7285", lw=1.2),
            fontsize=8.1, bbox=dict(boxstyle="round,pad=0.3", fc="#e3fafc", ec="#0b7285", alpha=0.95),
        )
    ax1.axhline(10.0, color="gray", ls=":", lw=1.1, label="Link Capacity (10 Mbps)")
    ax1.set_title("(a) Goodput vs. Loss Rate on ISP-B / 4G (10 Mbps, MTU 1400)")
    ax1.set_xlabel("Packet Loss Rate (%)")
    ax1.set_ylabel("Goodput (Mbps)")
    ax1.set_xlim(-0.2, 5.2)
    ax1.set_ylim(0, 10.9)
    ax1.grid(True, ls="--", alpha=0.4)
    ax1.legend(loc="center right", bbox_to_anchor=(0.99, 0.36), framealpha=0.94, fontsize=7.2)

    # --- Panel (b): Time-Series (if available) OR DCI1 Loss-Sweep Curve ---
    ax2 = axes[0, 1]
    ts_traces = _load_timeseries_dir(csv_dir)
    if len(ts_traces) >= 2:
        ax2_rtt = ax2.twinx()
        for algo in ["TcpBbr", "TcpCubic", "TcpNewReno"]:
            if algo in ts_traces:
                ax2.plot([p[0] for p in ts_traces[algo]], [p[1] for p in ts_traces[algo]], color=colors[algo], lw=1.7, label=f"cWnd: {algo.replace('Tcp', '')}")
        if "TcpCubic" in ts_traces:
            ax2_rtt.plot([p[0] for p in ts_traces["TcpCubic"]], [p[2] for p in ts_traces["TcpCubic"]], color="#f08c00", ls=":", lw=1.4, label="RTT: CUBIC (ms)")
        if "TcpBbr" in ts_traces:
            ax2_rtt.plot([p[0] for p in ts_traces["TcpBbr"]], [p[2] for p in ts_traces["TcpBbr"]], color="#087f5b", ls="--", lw=1.4, label="RTT: BBR (ms)")
        ax2.set_title("(b) Time-Series cWnd (KB) & RTT từ trace ns-3 (--mode=timeseries)")
        ax2.set_xlabel("Simulation Time (s)")
        ax2.set_ylabel("Congestion Window cWnd (KB)")
        ax2_rtt.set_ylabel("Measured RTT (ms)")
        l1, lb1 = ax2.get_legend_handles_labels()
        l2, lb2 = ax2_rtt.get_legend_handles_labels()
        ax2.legend(l1 + l2, lb1 + lb2, loc="upper right", framealpha=0.92, fontsize=7.4)
    else:
        dci_losses = sorted({k[2] for k in sweep_cache if k[0] == "DCI1_20M_38ms"})
        for algo in ["TcpBbr", "TcpCubic", "TcpNewReno"]:
            pts = [(l, _fval(sweep_cache[("DCI1_20M_38ms", algo, l)], "Goodput_Mbps")) for l in dci_losses if ("DCI1_20M_38ms", algo, l) in sweep_cache]
            if pts:
                ax2.plot([p[0] for p in pts], [p[1] for p in pts], color=colors[algo], marker=markers[algo], lw=2.3, ms=6.2, label=labels[algo])
        ax2.axhline(20.0, color="gray", ls=":", lw=1.1, label="DCI1 Capacity (20 Mbps)")
        ax2.set_title("(b) Goodput vs. Loss Rate trên DCI1 Tunnel10 (20 Mbps, RTT 38 ms)")
        ax2.set_xlabel("Packet Loss Rate (%)")
        ax2.set_ylabel("Goodput (Mbps)")
        ax2.set_xlim(-0.2, 5.2)
        ax2.set_ylim(0, 21.5)
        ax2.legend(loc="center right", framealpha=0.94, fontsize=7.6)
    ax2.grid(True, ls="--", alpha=0.4)

    # --- Panel (c): 10 MB ERP Replica Sync Time ---
    ax3 = axes[1, 0]
    scenarios_c = [
        ("DCI1 20M\n0% Loss", "DCI1_20M_38ms", 0.0),
        ("DCI1 20M\n1% Loss", "DCI1_20M_38ms", 1.0),
        ("DCI1 20M\n3% Loss", "DCI1_20M_38ms", 3.0),
        ("ISP-B 10M\n1% Loss", "ISP-B_10M_64ms", 1.0),
        ("ISP-B 10M\n3% Loss", "ISP-B_10M_64ms", 3.0),
    ]
    scenarios_c = [s for s in scenarios_c if (s[1], "TcpBbr", s[2]) in sweep_cache]
    if scenarios_c:
        x_idx = np.arange(len(scenarios_c))
        width = 0.25
        max_bar = 10.0
        for idx_a, algo in enumerate(["TcpNewReno", "TcpCubic", "TcpBbr"]):
            vals = [_fval(sweep_cache[(prof, algo, l)], "Sync_Time_10MB_s") for (_, prof, l) in scenarios_c]
            max_bar = max(max_bar, max(vals))
            bars = ax3.bar(x_idx + (idx_a - 1) * width, vals, width=width, color=colors[algo], edgecolor="white", label=algo.replace("Tcp", ""))
            for b in bars:
                h = b.get_height()
                ax3.text(b.get_x() + b.get_width() / 2.0, h + max_bar * 0.015, f"{h:.1f}s", ha="center", va="bottom", fontsize=7.2, fontweight="bold" if algo == "TcpBbr" else "normal")
        ax3.set_xticks(x_idx)
        ax3.set_xticklabels([s[0] for s in scenarios_c], fontsize=8.4)
        ax3.set_ylim(0, max_bar * 1.18)
    ax3.set_title("(c) 10 MB ERP Replica Sync Time: DCI1 (20 Mbps) vs ISP-B (10 Mbps)")
    ax3.set_ylabel("Transfer Time (s, thấp hơn là tốt hơn)")
    ax3.grid(True, axis="y", ls="--", alpha=0.4)
    ax3.legend(loc="upper left", framealpha=0.92)

    # --- Panel (d): Inter-Protocol Fairness (1 BBR + 1 CUBIC) ---
    ax4 = axes[1, 1]
    ax4_r = ax4.twinx()

    def _qrank(r: Dict[str, str]) -> int:
        q = _sval(r, "Queue_Disc")
        if "DropTail" in q:
            return 0
        if "Fifo" in q:
            return 1
        return 2

    f_sorted = sorted(fairness_1c, key=_qrank)
    if f_sorted:
        bbr_s: List[float] = []
        cub_s: List[float] = []
        jains: List[float] = []
        rtts: List[float] = []
        q_lbls: List[str] = []
        for r in f_sorted:
            notes = _sval(r, "Notes")
            m = re.search(r"BBR=([\d.]+).*?CUBIC_each=([\d.]+)", notes)
            bbr_v = float(m.group(1)) if m else _fval(r, "Goodput_Mbps") * 0.5
            cub_v = float(m.group(2)) if m else _fval(r, "Goodput_Mbps") * 0.5
            bbr_s.append(bbr_v)
            cub_s.append(cub_v)
            jains.append(_fval(r, "Jain_Fairness_Index"))
            rtts.append(_fval(r, "Avg_RTT_ms"))
            q = _sval(r, "Queue_Disc")
            q_lbls.append("DropTail\n(60 pkts)" if "DropTail" in q else ("FIFO Buffer\n(200 pkts)" if "Fifo" in q else "FQ-CoDel\n(Target 5 ms)"))

        xf = np.arange(len(f_sorted))
        wf = 0.34
        ax4.bar(xf - wf / 2, bbr_s, width=wf, color="#0b7285", label="TCP BBR Share (Mbps)")
        ax4.bar(xf + wf / 2, cub_s, width=wf, color="#d9480f", label="TCP CUBIC Share (Mbps)")
        ax4_r.plot(xf, jains, color="#2b8a3e", marker="D", ms=7.2, lw=2.2, label="Jain's Fairness Index")
        ax4_r.set_ylim(0.40, 1.18)
        ax4_r.axhline(0.99, color="#2b8a3e", ls=":", lw=1.0, alpha=0.7)

        for i in range(len(f_sorted)):
            ax4.text(xf[i] - wf / 2, bbr_s[i] + 0.18, f"{bbr_s[i]:.2f}", ha="center", fontsize=7.9, color="#0b7285", fontweight="bold")
            ax4.text(xf[i] + wf / 2, cub_s[i] + 0.18, f"{cub_s[i]:.2f}", ha="center", fontsize=7.9, color="#d9480f", fontweight="bold")
            ax4_r.annotate(
                f"Jain={jains[i]:.3f}\nRTT={rtts[i]:.0f} ms",
                xy=(xf[i], jains[i]), xytext=(xf[i], max(0.55, min(0.86, jains[i] - 0.14))),
                arrowprops=dict(arrowstyle="->", color="#2b8a3e" if jains[i] > 0.95 else "#e67700", lw=1.0),
                ha="center", fontsize=7.8, fontweight="bold",
                bbox=dict(boxstyle="round,pad=0.25", fc="#ebfbee" if jains[i] > 0.98 else "#fff9db", ec="#2b8a3e" if jains[i] > 0.98 else "#f08c00"),
            )
        ax4.set_xticks(xf)
        ax4.set_xticklabels(q_lbls, fontsize=8.6)
        ax4.set_ylim(0, max(6.5, max(bbr_s + cub_s) * 1.32))

    ax4.set_title("(d) Coexistence Fairness (1 BBR + 1 CUBIC) & Latency: DropTail/FIFO vs FQ-CoDel")
    ax4.set_ylabel("Flow Goodput (Mbps)")
    ax4_r.set_ylabel("Jain's Fairness Index (0.0 – 1.0)", color="#2b8a3e")
    ax4.grid(True, axis="y", ls="--", alpha=0.4)
    l4a, lb4a = ax4.get_legend_handles_labels()
    l4b, lb4b = ax4_r.get_legend_handles_labels()
    ax4.legend(l4a + l4b, lb4a + lb4b, loc="upper center", ncol=3, framealpha=0.94, fontsize=7.1)

    fig.suptitle(
        f"Scenario 2 Optimization: TCP BBR + Pacing + MSS 1360 + FQ-CoDel vs Loss-Based TCP (Source: {csv_path.name})",
        fontweight="bold", y=0.985,
    )
    plt.tight_layout(rect=[0, 0, 1, 0.96])
    fig.savefig(out_png, dpi=300)
    plt.close(fig)


def main() -> None:
    parser = argparse.ArgumentParser(description="Ve 3 bieu do PNG tu file CSV ket qua ns-3")
    parser.add_argument("--csv-dir", "--input-dir", dest="csv_dir", default="results", help="Thu muc chua cac file CSV ket qua ns-3")
    parser.add_argument("--out-dir", default=None, help="Thu muc xuat PNG (mac dinh trung --csv-dir)")
    args = parser.parse_args()

    csv_dir = Path(args.csv_dir)
    out_dir = Path(args.out_dir) if args.out_dir else csv_dir
    out_dir.mkdir(parents=True, exist_ok=True)

    p1 = _resolve_csv(csv_dir, ["ns3_baseline_metrics.csv", "baseline_metrics.csv"])
    if p1:
        out1 = out_dir / "fig1_baseline_congestion_loss_brownout.png"
        plot_fig1_baseline(p1, out1)
        print(f"[OK] Saved {out1} (from {p1.name})")
    else:
        print(f"[SKIP] Baseline CSV not found in {csv_dir}")

    p2 = _resolve_csv(csv_dir, ["opt1_aqm_qos_comparison.csv"])
    if p2:
        out2 = out_dir / "fig2_opt1_aqm_qos_vs_cisco.png"
        plot_fig2_opt1_aqm(p2, out2)
        print(f"[OK] Saved {out2} (from {p2.name})")
    else:
        print(f"[SKIP] Scenario 1 CSV not found in {csv_dir}")

    p3 = _resolve_csv(csv_dir, ["ns3_opt2_tcp_wan_comparison.csv", "opt2_tcp_wan_comparison.csv"])
    if p3:
        out3 = out_dir / "fig3_opt2_bbr_vs_cubic_newreno.png"
        plot_fig3_opt2_tcp(p3, out3, csv_dir)
        print(f"[OK] Saved {out3} (from {p3.name})")
    else:
        print(f"[SKIP] Scenario 2 CSV not found in {csv_dir}")


if __name__ == "__main__":
    main()
