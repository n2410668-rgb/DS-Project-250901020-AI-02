# Dairy Herd Milk Yield Management System

Comparison of three data structures, all implemented from scratch in C++, on a
synthetic dairy-herd dataset of 160,925 daily milk-yield records
(150 animals x 3 years).

| # | Data structure | Strength | Weakness |
|---|----------------|----------|----------|
| 1 | Sorted Array (binary search) | Fast lookup and range queries, compact | O(n) insert and delete (element shifting) |
| 2 | Sorted singly linked list (with tail pointer) | Simple; O(1) append when keys arrive in order | O(n) search, insert and range query (no index) |
| 3 | Binary Search Tree (unbalanced) | Ordered, good on random input | Degenerates to a linked list on sorted input |

## Problem

A dairy farm records the milk yield of every animal every day. The system must support:
insert a daily record, look up (animal, day), animal history over a day range, farm-wide
report over a day range, delete a record, and rank the top-K producers.

Search key: `animal_id * 10000 + day_idx` (one 64-bit integer, identical for all structures).

Dataset columns: `animal_id, day_idx, morning_L, evening_L, fat_pct, snf_pct, breed, lactation_no`
(`day_idx` = days since 2023-01-01; `breed` 0 = Holstein, 1 = Sahiwal, 2 = Cholistani, 3 = Nili-Ravi).

## Using the program

Dates are typed as DD, MM and YYYY (for example 26 01 2023). The dataset covers
01-01-2023 to 30-12-2025 and animal ids 1 to 150; records or queries outside this period
or id range are rejected with an error message. Menu option 4 shows the allowed values.
Typical session: 1 (load) -> 2 (select structure) -> 3 (build) -> 6 to 10 (operations).

## Benchmark (Version 2)

The same workload is run on every structure for N = 10k, 25k, 50k, 100k and 160,925 records:
build, 10,000 lookups, 1,000 animal histories, 20 farm reports, 10,000 mixed operations
(50% lookup, 20% history, 15% delete, 15% insert) and 5,000 deletes. Time (ms), key
comparisons, structure memory and peak RAM (MB) are saved to CSV and plotted.

    python data_scripts/generate_milk_data.py
    g++ -O2 -std=c++17 -I src benchmarks/bench.cpp -o bench -lpsapi     # Windows
    g++ -O2 -std=c++17 -I src benchmarks/bench.cpp -o bench             # Linux / Mac
    python benchmarks/run_all.py quick      # short test
    python benchmarks/run_all.py            # full run (several minutes)
    pip install matplotlib
    python benchmarks/plot.py               # summary table and plots

Results are written to `benchmarks/results/` (`results.csv`, `summary.csv`,
`time_plots.png`, `memory_plot.png`). Menu option 14 runs the same workload for the selected
structure and appends the result to `benchmarks/results/cli_results.csv`.

## Project layout

    src/            record.h, csv_loader.h, date_utils.h, record_store.h (interface),
                    sorted_array.h, linked_list.h, bst.h, memory_utils.h, benchmark.h,
                    ui_helpers.h, main.cpp (menu)
    tests/          unit tests
    data_scripts/   dataset generator (Python)
    benchmarks/     bench.cpp, run_all.py, plot.py, results/
    report/         technical report

## Build and run

    python data_scripts/generate_milk_data.py        # creates data/milk_data.csv
    g++ -O2 -std=c++17 src/main.cpp -o milk
    ./milk data/milk_data.csv                        # Windows: .\milk.exe data/milk_data.csv

    g++ -O2 -std=c++17 tests/test_all_structures.cpp -I src -o test_all && ./test_all

## Status

- [x] Version 1: three data structures, unit tests, interactive CLI
- [x] Version 2: benchmark harness, timing and memory CSV, plots
- [ ] Version 3: analysis, optimisations, final report
