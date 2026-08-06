"""
plot_imp3_3000.py
 
Graphs benchmark_results_Imp_3_3000.csv (standard vs. Strassen, cutoff=512,
sizes 500-3000), showing:
  - Time per trial (solid/dashed lines, left y-axis, plain decimal seconds)
  - Memory usage per trial (dotted lines, right y-axis, bytes)
 
This is the dataset where padding distance distorts the comparison:
1500 & 2000 both pad to 2048; 2500 & 3000 both pad to 4096.
"""
 
import pandas as pd
import matplotlib.pyplot as plt
import matplotlib.ticker as ticker
 
df = pd.read_csv("benchmark_results_Imp_3_3000.csv")
 
fig, ax_time = plt.subplots(figsize=(9, 5.5), dpi=150)
ax_mem = ax_time.twinx()  # secondary y-axis, shares the same x-axis
 
# ---- Time lines (left axis) ----
time_styles = {
    ("standard", 1): dict(color="#1f77b4", linestyle="-",  marker="o", label="Standard time, trial 1"),
    ("standard", 2): dict(color="#1f77b4", linestyle="--", marker="s", label="Standard time, trial 2"),
    ("strassen", 1): dict(color="#d62728", linestyle="-",  marker="o", label="Strassen time, trial 1"),
    ("strassen", 2): dict(color="#d62728", linestyle="--", marker="s", label="Strassen time, trial 2"),
}
for (algo, trial), style in time_styles.items():
    subset = df[(df.algorithm == algo) & (df.trial == trial)].sort_values("size")
    ax_time.plot(subset["size"], subset["time_sec"], **style, linewidth=1.8)
 
# ---- Memory lines (right axis) ----
mem_styles = {
    ("standard", 1): dict(color="#1f77b4", linestyle=":", marker="^", label="Standard memory, trial 1"),
    ("standard", 2): dict(color="#1f77b4", linestyle=":", marker="v", label="Standard memory, trial 2"),
    ("strassen", 1): dict(color="#d62728", linestyle=":", marker="^", label="Strassen memory, trial 1"),
    ("strassen", 2): dict(color="#d62728", linestyle=":", marker="v", label="Strassen memory, trial 2"),
}
for (algo, trial), style in mem_styles.items():
    subset = df[(df.algorithm == algo) & (df.trial == trial)].sort_values("size")
    ax_mem.plot(subset["size"], subset["memory_bytes"], **style, alpha=0.6, linewidth=1.2)
 
# ---- Axis labels/formatting ----
ax_time.set_xlabel("Matrix size (n)")
ax_time.set_ylabel("Time (seconds)")
ax_time.set_yscale("log")
ax_time.grid(True, alpha=0.3)
 
ax_mem.set_ylabel("Peak memory (bytes)")
ax_mem.set_yscale("log")
 
def plain_seconds(y, pos):
    if y >= 1:
        return f"{y:g}"
    return f"{y:.6f}".rstrip("0").rstrip(".")
 
ax_time.yaxis.set_major_formatter(ticker.FuncFormatter(plain_seconds))
 
# ---- Combined legend (both axes' lines together) ----
lines_time, labels_time = ax_time.get_legend_handles_labels()
lines_mem, labels_mem = ax_mem.get_legend_handles_labels()
ax_time.legend(lines_time + lines_mem, labels_time + labels_mem,
               fontsize=8, loc="upper left", ncol=2)
 
plt.title("Time and Memory Usage, Per Trial (Imp_3_3000, cutoff=512)")
fig.tight_layout()
fig.savefig("imp3_3000_plot.png")
print("Saved imp3_3000_plot.png")