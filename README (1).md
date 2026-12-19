# Dairy Herd Milk Yield Management System

Comparison of three data structures, all implemented from scratch in C++, on a
synthetic dairy-herd dataset of 160,925 daily milk-yield records
(150 animals x 3 years).

| # | Data structure | Strength | Weakness |
|---|----------------|----------|----------|
| 1 | Sorted Array (binary search) | Fast lookup and range queries, compact | O(n) insert and delete (element shifting) |
| 2 | Hash Table (separate chaining, auto-resize) | O(1) average lookup and insert | No key order: range queries scan everything |
| 3 | Binary Search Tree (unbalanced) | Ordered, good on random input | Degenerates to a linked list on sorted input |

## Problem

A dairy farm records the milk yield of every animal every day. The system must support:
insert a daily record, look up (animal, day), animal history over a day range, farm-wide
report over a day range, delete a record, and rank the top-K producers.

Search key: `animal_id * 10000 + day_idx` (one 64-bit integer, identical for all structures).

Dataset columns: `animal_id, day_idx, morning_L, evening_L, fat_pct, snf_pct, breed, lactation_no`
(`day_idx` = days since 2023-01-01; `breed` 0 = Holstein, 1 = Sahiwal, 2 = Cholistani, 3 = Nili-Ravi).

## Project layout

    src/            record.h, csv_loader.h, record_store.h (interface),
                    sorted_array.h, hash_table.h, bst.h, main.cpp (CLI)
    tests/          unit tests
    data_scripts/   dataset generator (Python)
    benchmarks/     benchmark harness and results (Version 2)
    report/         technical report

## Build and run

    python data_scripts/generate_milk_data.py        # creates data/milk_data.csv
    g++ -O2 -std=c++17 src/main.cpp -o milk
    ./milk data/milk_data.csv                        # Windows: .\milk.exe data/milk_data.csv

    g++ -O2 -std=c++17 tests/test_all_structures.cpp -I src -o test_all && ./test_all

## Status

- [x] Version 1: three data structures, unit tests, interactive CLI
- [ ] Version 2: benchmark harness, timing and memory CSV, plots
- [ ] Version 3: analysis, optimisations, final report
