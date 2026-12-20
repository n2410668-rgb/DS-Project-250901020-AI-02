"""
plot.py
Reads benchmarks/results/results.csv, averages the repeated runs, prints a summary with the
fastest and slowest structure for every operation, and draws the plots.

Usage (from the project folder):
    pip install matplotlib        (only once)
    python benchmarks/plot.py

Output (in benchmarks/results/):
    summary.csv           average of every measurement
    time_plots.png        time of every operation against N
    comparison_plots.png  key comparisons of every operation against N
    memory_plot.png       memory against N

Note: the timer of the C++ program (clock()) has a resolution of about 1 ms on Windows, so times
near or below 1 ms are approximate. The key comparisons do not have this problem.
"""
import csv
import sys

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

INPUT = "benchmarks/results/results.csv"
FOLDER = "benchmarks/results/"
STRUCTURES = ["Sorted Array", "Linked List", "BST"]
COLORS = {"Sorted Array": "tab:blue", "Linked List": "tab:red", "BST": "tab:green"}
TIMER_FLOOR = 0.5       # times below the timer resolution are drawn at this height

OPERATIONS = [
    ("build_ms", "Build (insert N records)"),
    ("lookup_ms", "10,000 lookups"),
    ("history_ms", "1,000 animal histories"),
    ("report_ms", "20 farm reports"),
    ("mixed_ms", "10,000 mixed operations"),
    ("delete_ms", "5,000 deletes"),
]

COMPARISONS = [
    ("build_comparisons", "Build (insert N records)"),
    ("lookup_comparisons", "10,000 lookups"),
    ("history_comparisons", "1,000 animal histories"),
    ("report_comparisons", "20 farm reports"),
    ("mixed_comparisons", "10,000 mixed operations"),
]


def read_results():
    """Returns {(structure, n): {column: average value}}."""
    groups = {}
    with open(INPUT) as f:
        for row in csv.DictReader(f):
            key = (row["structure"], int(row["n"]))
            groups.setdefault(key, []).append(row)
    averages = {}
    for key, rows in groups.items():
        averages[key] = {}
        for column in rows[0]:
            if column in ("structure", "n", "repeat"):
                continue
            averages[key][column] = sum(float(r[column]) for r in rows) / len(rows)
    return averages


def main():
    try:
        data = read_results()
    except FileNotFoundError:
        print("Cannot find %s. Run benchmarks/run_all.py first." % INPUT)
        sys.exit(1)

    sizes = sorted(set(n for (_, n) in data))

    # summary.csv
    columns = [c for c in next(iter(data.values()))]
    with open(FOLDER + "summary.csv", "w", newline="") as f:
        writer = csv.writer(f)
        writer.writerow(["structure", "n"] + columns)
        for (name, n) in sorted(data, key=lambda k: (k[1], STRUCTURES.index(k[0]))):
            writer.writerow([name, n] + ["%.3f" % data[(name, n)][c] for c in columns])

    # Table in the terminal: fastest and slowest structure for every operation at the largest N
    big = sizes[-1]
    print("\nResults for N = %d (average time in ms)" % big)
    print("%-26s %14s %14s %14s   %s" % ("Operation", *STRUCTURES, "best / worst"))
    for column, title in OPERATIONS:
        values = {s: data[(s, big)][column] for s in STRUCTURES if (s, big) in data}
        best = min(values, key=values.get)
        worst = max(values, key=values.get)
        print("%-26s %14.2f %14.2f %14.2f   %s / %s" %
              (title, *[values.get(s, float("nan")) for s in STRUCTURES], best, worst))
    print("\n%-26s %14s %14s %14s" % ("Memory (MB)", *STRUCTURES))
    for column, title in (("struct_mb", "Structure memory"), ("peak_ram_mb", "Peak RAM growth")):
        print("%-26s %14.2f %14.2f %14.2f" %
              (title, *[data[(s, big)][column] if (s, big) in data else float("nan") for s in STRUCTURES]))

    # time_plots.png: 6 plots, logarithmic time axis because the structures differ a lot
    figure, axes = plt.subplots(2, 3, figsize=(15, 8))
    for axis, (column, title) in zip(axes.flat, OPERATIONS):
        for s in STRUCTURES:
            xs = [n for n in sizes if (s, n) in data]
            ys = [max(data[(s, n)][column], TIMER_FLOOR) for n in xs]
            axis.plot(xs, ys, marker="o", label=s, color=COLORS[s])
        axis.set_title(title)
        axis.set_xlabel("N (records)")
        axis.set_ylabel("time (ms, log scale)")
        axis.set_yscale("log")
        axis.grid(True, alpha=0.3)
    axes[0][0].legend()
    figure.suptitle("Time of every operation against the number of records")
    figure.text(0.5, 0.005, "Timer resolution is about 1 ms: values near or below 1 ms are approximate.",
                ha="center", fontsize=8)
    figure.tight_layout(rect=(0, 0.02, 1, 1))
    figure.savefig(FOLDER + "time_plots.png", dpi=150)

    # comparison_plots.png: key comparisons (independent of the speed of the computer)
    figure, axes = plt.subplots(2, 3, figsize=(15, 8))
    for axis, (column, title) in zip(axes.flat, COMPARISONS):
        for s in STRUCTURES:
            xs = [n for n in sizes if (s, n) in data]
            ys = [max(data[(s, n)][column], 1) for n in xs]
            axis.plot(xs, ys, marker="o", label=s, color=COLORS[s])
        axis.set_title(title)
        axis.set_xlabel("N (records)")
        axis.set_ylabel("key comparisons (log scale)")
        axis.set_yscale("log")
        axis.grid(True, alpha=0.3)
    axes[0][0].legend()
    axes[1][2].axis("off")
    figure.suptitle("Key comparisons of every operation against the number of records")
    figure.tight_layout()
    figure.savefig(FOLDER + "comparison_plots.png", dpi=150)

    # memory_plot.png
    figure, axes = plt.subplots(1, 2, figsize=(11, 4))
    for axis, (column, title) in zip(axes, (("struct_mb", "Memory held by the structure"),
                                            ("peak_ram_mb", "Peak RAM growth of the program"))):
        for s in STRUCTURES:
            xs = [n for n in sizes if (s, n) in data]
            ys = [data[(s, n)][column] for n in xs]
            axis.plot(xs, ys, marker="o", label=s, color=COLORS[s])
        axis.set_title(title)
        axis.set_xlabel("N (records)")
        axis.set_ylabel("MB")
        axis.grid(True, alpha=0.3)
    axes[0].legend()
    figure.tight_layout()
    figure.savefig(FOLDER + "memory_plot.png", dpi=150)

    print("\nSaved: summary.csv, time_plots.png, comparison_plots.png and memory_plot.png in benchmarks/results/")


main()
