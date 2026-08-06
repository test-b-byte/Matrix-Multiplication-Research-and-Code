"""
plot_imp2_512.py

Graphs benchmark_results_Imp_2_512.csv (standard vs. Strassen, cutoff=512,
mixed sizes 2-1000), showing EVERY individual trial as its own line/marker,
rather than averaging trials together.

Y-axis is shown in plain decimal seconds rather than scientific notation.
"""

import pandas as pd
import matplotlib.pyplot as plt
import matplotlib.ticker as ticker

# ---- Load data (no averaging - keep every row) ----
df = pd.read_csv("benchmark_results_Imp_2_512.csv")

fig, ax = plt.subplots(figsize=(8, 5), dpi=150)

# One line per (algorithm, trial) combination
styles = {
    ("standard", 1): dict(color="#1f77b4", linestyle="-",  marker="o", label="Standard, trial 1"),
    ("standard", 2): dict(color="#1f77b4", linestyle="--", marker="s", label="Standard, trial 2"),
    ("strassen", 1): dict(color="#d62728", linestyle="-",  marker="o", label="Strassen, trial 1"),
    ("strassen", 2): dict(color="#d62728", linestyle="--", marker="s", label="Strassen, trial 2"),
}

for (algo, trial), style in styles.items():
    subset = df[(df.algorithm == algo) & (df.trial == trial)].sort_values("size")
    ax.plot(subset["size"], subset["time_sec"], **style)

ax.set_xlabel("Matrix size (n)")
ax.set_ylabel("Time (seconds)")
ax.set_yscale("log")
ax.set_title("Standard vs. Strassen Multiplication Time, Per Trial (Imp_2_512, cutoff=512)")
ax.legend()
ax.grid(True, alpha=0.3)

# ---- Plain decimal formatting on the log-scaled y-axis ----
def plain_seconds(y, pos):
    if y >= 1:
        return f"{y:g}"
    else:
        return f"{y:.6f}".rstrip("0").rstrip(".")

ax.yaxis.set_major_formatter(ticker.FuncFormatter(plain_seconds))

fig.tight_layout()
fig.savefig("imp2_512_plot.png")
print("Saved imp2_512_plot.png")