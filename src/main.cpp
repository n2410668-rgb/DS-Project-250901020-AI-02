/**
 * @file main.cpp
 * @brief Driver for the Sorted Array stage of the project.
 *
 * Execution flow:
 *   1. Load the dataset from CSV.
 *   2. Build a SortedArray from (a) already-sorted input and (b) shuffled input,
 *      reporting time, comparisons and element moves for each.
 *   3. Run a sample find, range query and remove.
 *
 * runTest() and showQueries() accept a RecordStore&, so they work unchanged with the
 * Hash Table and BST once those are implemented.
 *
 * Usage: milk [path-to-csv]      (default: data/milk_data.csv)
 */
#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <chrono>
#include "csv_loader.h"
#include "sorted_array.h"
using namespace std;

/// Milliseconds elapsed since @p start.
double msSince(chrono::steady_clock::time_point start) {
    auto now = chrono::steady_clock::now();
    return chrono::duration<double, milli>(now - start).count();
}

/// Inserts all records into @p store and reports elapsed time and operation counts.
void runTest(RecordStore& store, vector<Record>& records, const char* title) {
    auto start = chrono::steady_clock::now();

    for (int i = 0; i < (int)records.size(); i++) {
        store.insert(records[i]);
    }

    cout << "[" << title << "]  structure: " << store.name() << "\n";
    cout << "    records     = " << records.size() << "\n";
    cout << "    time        = " << msSince(start) << " ms\n";
    cout << "    comparisons = " << store.comparisons << "\n";
    cout << "    " << store.extraInfo() << "\n\n";
}

/// Demonstrates find, rangeQuery and remove on any data structure.
void showQueries(RecordStore& store) {
    // Point lookup: animal 7, day 25 (key 70025).
    Record r;
    store.comparisons = 0;
    if (store.find(makeKey(7, 25), r)) {
        cout << "Find animal 7, day 25 -> " << r.total()
             << " L  (comparisons: " << store.comparisons << ")\n";
    } else {
        cout << "Find animal 7, day 25 -> not found (no record for that day)\n";
    }

    // Range query: 30-day history of animal 7. About 2% of days have no record.
    double total;
    int found = store.rangeQuery(makeKey(7, 71), makeKey(7, 100), total);
    cout << "History animal 7, days 71..100 -> " << found
         << " records, total " << total << " L\n";

    // Deletion.
    bool removed = store.remove(makeKey(7, 25));
    cout << "Remove animal 7, day 25 -> " << (removed ? "done" : "not found")
         << ", size now " << store.size() << "\n";
    cout << "Memory used: " << store.memoryMB() << " MB\n\n";
}

int main(int argc, char** argv) {

    // 1. Load the dataset.
    string path = "data/milk_data.csv";
    if (argc > 1) {
        path = argv[1];
    }

    vector<Record> data;
    if (loadCSV(path, data) == false) {
        return 1;
    }
    cout << "Loaded " << data.size() << " records from CSV\n\n";

    // 2a. Input already in key order: every insert appends, so no shifting occurs.
    SortedArray arrayA;
    runTest(arrayA, data, "Test A: input already sorted");

    // 2b. Shuffled input (first 50,000 records, fixed seed): inserts land at random
    //     positions, so the tail must be shifted each time. This is the worst case.
    int n = 50000;
    if ((int)data.size() < n) {
        n = (int)data.size();
    }
    vector<Record> shuffled(data.begin(), data.begin() + n);
    mt19937 rng(42);
    shuffle(shuffled.begin(), shuffled.end(), rng);

    SortedArray arrayB;
    runTest(arrayB, shuffled, "Test B: input in random order");

    // 3. Sample queries.
    showQueries(arrayA);
    return 0;
}
