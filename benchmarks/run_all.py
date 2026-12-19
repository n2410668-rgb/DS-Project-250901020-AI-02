"""
run_all.py
Runs the benchmark for every data structure and every size N, and collects the results
in benchmarks/results/results.csv.

Usage (from the project folder):
    python benchmarks/run_all.py            full run: N = 10k, 25k, 50k, 100k, 160925
    python benchmarks/run_all.py quick      short test: N = 2000, 5000 (about a minute)

Before the first run, build the benchmark program:
    Linux/Mac : g++ -O2 -std=c++17 -I src benchmarks/bench.cpp -o bench
    Windows   : g++ -O2 -std=c++17 -I src benchmarks/bench.cpp -o bench -lpsapi
and create the dataset:
    python data_scripts/generate_milk_data.py
"""
import os
import subprocess
import sys
import time

DATASET = "data/milk_data.csv"
OUTPUT = "benchmarks/results/results.csv"
STRUCTURES = [(1, "Sorted Array"), (2, "Linked List"), (3, "BST")]

HEADER = ("structure,n,repeat,build_ms,lookup_ms,history_ms,report_ms,mixed_ms,delete_ms,"
          "build_comparisons,lookup_comparisons,history_comparisons,report_comparisons,"
          "mixed_comparisons,struct_mb,peak_ram_mb")


def main():
    quick = len(sys.argv) > 1 and sys.argv[1] == "quick"
    sizes = [2000, 5000] if quick else [10000, 25000, 50000, 100000, 160925]

    exe = "bench.exe" if os.name == "nt" else "./bench"
    if not os.path.exists(exe):
        print("The benchmark program '%s' was not found. Build it first (see the top of this file)." % exe)
        return
    if not os.path.exists(DATASET):
        print("The dataset '%s' was not found. Run data_scripts/generate_milk_data.py first." % DATASET)
        return
    os.makedirs("benchmarks/results", exist_ok=True)

    rows = []
    start_all = time.time()
    for n in sizes:
        # The linked list needs minutes for the largest sizes, so those sizes run only once.
        repeats = 1 if quick or n > 50000 else 3
        for number, name in STRUCTURES:
            for repeat in range(1, repeats + 1):
                begin = time.time()
                print("%-13s N=%-7d run %d/%d ... " % (name, n, repeat, repeats), end="", flush=True)
                result = subprocess.run([exe, DATASET, str(number), str(n), str(repeat)],
                                        capture_output=True, text=True)
                line = result.stdout.strip()
                if result.returncode != 0 or not line:
                    print("FAILED")
                    print(result.stdout + result.stderr)
                    continue
                rows.append(line)
                print("done in %.1f s" % (time.time() - begin))

    with open(OUTPUT, "w") as f:
        f.write(HEADER + "\n")
        for line in rows:
            f.write(line + "\n")

    print("\nFinished in %.1f minutes. Results saved to %s" % ((time.time() - start_all) / 60, OUTPUT))
    print("Next step:  python benchmarks/plot.py")


main()
