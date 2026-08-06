"""
plot_benchmark.py

A single, reusable plotting program for any benchmark_results_*.csv file
produced by this project (columns: size, algorithm, trial, time_sec,
memory_bytes).

Design goals (per feedback on earlier graphs):
  - A single scale (linear OR log) cannot honestly show BOTH the overall
    multi-order-of-magnitude growth trend AND make a 4x-6x difference look
    like the large, real gap that it is. Log scale visually compresses big
    ratios into two lines that look like they're "hugging" each other;
    pure linear scale crushes all the small-n data into an invisible flat
    line near zero. So this script produces TWO panels instead of one:
      Top panel:    raw time, log-scale y-axis - shows the overall trend
                     and crossover point across the full size range.
      Bottom panel: speedup ratio (standard_time / strassen_time), LINEAR
                     scale - this is the panel that actually answers "how
                     much faster is Strassen right now", with no log
                     compression hiding the true magnitude.
  - Memory stays on a separate right-hand axis on the top panel only.
  - Every individual trial is plotted (not averaged away) in the top panel;
    the ratio panel uses the per-trial average (a ratio-of-individual-trials
    line would be noisy without adding real information).
  - Cutoff / recursion-base info is shown as an asterisked note in the
    title, driven by a simple parameter - no need for a new script per file.

Usage:
    python3 plot_benchmark.py <csv_filename> <note> <output_png_name>

Example:
    python3 plot_benchmark.py benchmark_results_Imp_4_perfectpowers.csv \\
        "cutoff = 32, perfect powers of 2" imp4_plot.png
"""

import sys
import numpy as np
import pandas as pd
import matplotlib.pyplot as plt
import matplotlib.ticker as ticker


def plot_benchmark(csv_path, note, output_path):
    df = pd.read_csv(csv_path)

    fig, (ax_time, ax_ratio) = plt.subplots(
        2, 1, figsize=(9, 8.5), dpi=150,
        gridspec_kw={"height_ratios": [2, 1]}
    )
    ax_mem = ax_time.twinx()

    # ============== TOP PANEL: raw time (log) + memory (log, right axis) ==============
    time_styles = {
        ("standard", 1): dict(color="#1f77b4", linestyle="-",  marker="o", label="Standard time, trial 1"),
        ("standard", 2): dict(color="#1f77b4", linestyle="--", marker="s", label="Standard time, trial 2"),
        ("strassen", 1): dict(color="#d62728", linestyle="-",  marker="o", label="Strassen time, trial 1"),
        ("strassen", 2): dict(color="#d62728", linestyle="--", marker="s", label="Strassen time, trial 2"),
    }
    for (algo, trial), style in time_styles.items():
        subset = df[(df.algorithm == algo) & (df.trial == trial)].sort_values("size")
        if len(subset):
            ax_time.plot(subset["size"], subset["time_sec"], **style, linewidth=1.8, markersize=5)

    has_memory = "memory_bytes" in df.columns
    if has_memory:
        mem_styles = {
            ("standard", 1): dict(color="#1f77b4", linestyle=":", marker="^", label="Standard memory, trial 1"),
            ("standard", 2): dict(color="#1f77b4", linestyle=":", marker="v", label="Standard memory, trial 2"),
            ("strassen", 1): dict(color="#d62728", linestyle=":", marker="^", label="Strassen memory, trial 1"),
            ("strassen", 2): dict(color="#d62728", linestyle=":", marker="v", label="Strassen memory, trial 2"),
        }
        for (algo, trial), style in mem_styles.items():
            subset = df[(df.algorithm == algo) & (df.trial == trial)].sort_values("size")
            if len(subset):
                ax_mem.plot(subset["size"], subset["memory_bytes"], **style, alpha=0.5, linewidth=1.1)
        ax_mem.set_ylabel("Peak memory (bytes)")
        ax_mem.set_yscale("log")

    ax_time.set_ylabel("Time (seconds)")
    ax_time.set_xscale("log", base=2)
    ax_time.set_yscale("log")
    ax_time.grid(True, alpha=0.3)
    ax_time.set_title(f"Standard vs. Strassen: Overall Trend (top) and Speedup Ratio (bottom)\n*{note}")

    def plain_number(y, pos):
        return f"{y:g}"

    # ---- Custom y-ticks: sparse below 0.05s (just anchor points, since the
    # shape matters more than precise small values there), denser above 0.05s
    # (where the interesting crossover/gap actually lives) ----
    y_min, y_max = ax_time.get_ylim()
    low_exp_start = int(np.floor(np.log10(max(y_min, 1e-8))))
    high_exp_end = int(np.ceil(np.log10(y_max)))

    custom_ticks = []
    for exp in range(low_exp_start, high_exp_end + 1):
        base = 10.0 ** exp
        if base < 0.05:
            custom_ticks.append(base)          # sparse: just the power of 10 itself
        else:
            custom_ticks.extend([base, base * 3])  # denser: base and 3x base
    custom_ticks = sorted(set(t for t in custom_ticks if y_min * 0.5 <= t <= y_max * 1.5))

    ax_time.set_yticks(custom_ticks)
    ax_time.yaxis.set_major_formatter(ticker.FuncFormatter(plain_number))
    ax_time.yaxis.set_minor_locator(ticker.NullLocator())

    # Force EVERY size actually tested to show as its own labeled x-tick
    # (matplotlib's default log-scale ticks otherwise skip every other power of 2)
    all_sizes = sorted(df["size"].unique())
    ax_time.set_xticks(all_sizes)
    ax_time.set_xticklabels([str(s) for s in all_sizes], rotation=45, fontsize=8)
    ax_time.xaxis.set_minor_locator(ticker.NullLocator())

    lines_time, labels_time = ax_time.get_legend_handles_labels()
    lines_mem, labels_mem = ax_mem.get_legend_handles_labels() if has_memory else ([], [])
    ax_time.legend(lines_time + lines_mem, labels_time + labels_mem,
                   fontsize=7, ncol=2, loc="upper left")

    # ============== BOTTOM PANEL: speedup ratio, LINEAR scale ==============
    avg = df.groupby(["size", "algorithm"], as_index=False)["time_sec"].mean()
    pivot = avg.pivot(index="size", columns="algorithm", values="time_sec").sort_index()

    if "standard" in pivot.columns and "strassen" in pivot.columns:
        # Only compute a ratio where both times are real (nonzero) measurements
        valid = (pivot["standard"] > 0) & (pivot["strassen"] > 0)
        ratio = pivot["standard"][valid] / pivot["strassen"][valid]

        ax_ratio.plot(ratio.index, ratio.values, "o-", color="#2ca02c", linewidth=2.2, markersize=6)
        ax_ratio.axhline(1.0, color="gray", linestyle="--", linewidth=1, label="Equal speed (1.0x)")

        for x, y in zip(ratio.index, ratio.values):
            ax_ratio.annotate(f"{y:.1f}x", (x, y), textcoords="offset points",
                               xytext=(0, 8), fontsize=8, ha="center")

    ax_ratio.set_xlabel("Matrix size (n)")
    ax_ratio.set_ylabel("Standard time / Strassen time\n(higher = Strassen more favorable)")
    ax_ratio.set_xscale("log", base=2)
    ax_ratio.set_xticks(all_sizes)
    ax_ratio.set_xticklabels([str(s) for s in all_sizes], rotation=45, fontsize=8)
    ax_ratio.xaxis.set_minor_locator(ticker.NullLocator())
    ax_ratio.grid(True, alpha=0.3)
    ax_ratio.legend(fontsize=8, loc="upper left")

    fig.tight_layout()
    fig.savefig(output_path)
    print(f"Saved {output_path}")


if __name__ == "__main__":
    if len(sys.argv) != 4:
        print("Usage: python3 plot_benchmark.py <csv_filename> <note> <output_png_name>")
        sys.exit(1)
    plot_benchmark(sys.argv[1], sys.argv[2], sys.argv[3])
