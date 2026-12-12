"""Compare the timing metrics of the policies found in a terminal log.

Usage: python tools/compare.py logs/all.txt

A run is reported when the POLICY button ends it, so press the button after
the last policy too.
"""
import re
import sys
from pathlib import Path

import matplotlib.pyplot as plt

METRICS = ["Waiting", "Turnaround", "Response"]

path = sys.argv[1]
with open(path, encoding="utf-8", errors="ignore") as f:
    text = f.read()

results = {}
name = None
for header, report in re.findall(r"#([A-Z][^;\r\n]*);|@([0-9,]+);", text):
    if header:
        name = header.split(" Q:")[0].strip()
    elif name:
        values = [int(v) for v in report.split(",")]
        if len(values) == 9:
            results[name] = values  # a later run replaces an earlier one

if not results:
    sys.exit(f"No timing reports found in {path}")

names = list(results)
fig, axes = plt.subplots(1, 3, figsize=(15, 4.5))

for m, (ax, metric) in enumerate(zip(axes, METRICS)):
    for task in range(3):
        x = [i + (task - 1) * 0.27 for i in range(len(names))]
        bars = ax.bar(x, [results[n][task * 3 + m] for n in names], 0.27,
                      label=f"Task {task + 1}")
        ax.bar_label(bars, fontsize=7)
    ax.set_title(f"Average {metric.lower()} time")
    ax.set_xticks(range(len(names)), names, rotation=30, ha="right")
    ax.set_ylabel("Ticks (10 ms)")

axes[0].legend()
plt.tight_layout()

out_dir = Path(__file__).resolve().parent.parent / "docs" / "comparison"
out_dir.mkdir(parents=True, exist_ok=True)
out_file = out_dir / (Path(path).stem + ".png")
plt.savefig(out_file, dpi=150)

for n, v in results.items():
    means = [sum(v[m::3]) / 3 for m in range(3)]
    print(f"{n:16}" + "  ".join(f"{k}={x:.1f}" for k, x in zip(METRICS, means)))
print(f"Saved {out_file}")