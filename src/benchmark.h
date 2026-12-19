/**
 * @file benchmark.h
 * @brief Runs the same workload on any data structure and measures time and memory.
 *
 * Workload for one data structure and one size N (the records are taken from a shuffled
 * pool, so every structure receives exactly the same records in the same order):
 *   1. build    : insert N records
 *   2. lookup   : 10,000 searches for existing records
 *   3. history  : 1,000 range queries (30 days of one animal)
 *   4. report   : 20 farm reports (30 days; one range query per animal each)
 *   5. mixed    : 10,000 random operations (50% lookup, 20% history, 15% delete, 15% insert)
 *   6. delete   : delete 5,000 records
 *
 * Times are measured with clock(). Key comparisons are counted by the structures
 * themselves and do not depend on the speed of the computer. Peak RAM is the growth of the
 * highest memory use of the program while the structure was built and used.
 */
#pragma once
#include <iostream>
#include <fstream>
#include <ctime>
#include "record.h"
#include "record_store.h"
#include "sorted_array.h"
#include "linked_list.h"
#include "bst.h"
#include "memory_utils.h"
using namespace std;

const int BENCH_ANIMALS = 150;          // animal ids of the generated dataset

// ---------------------------------------------------------------------------
// Small helpers shared with the menu program
// ---------------------------------------------------------------------------

// Milliseconds passed since 'start'.
double msSince(clock_t start) {
    return (double)(clock() - start) * 1000.0 / CLOCKS_PER_SEC;
}

// Random number from 0 to n-1. rand() alone can be too small on Windows (max 32767),
// so two calls are combined.
int randomBelow(int n) {
    long long big = (long long)rand() * 32768 + rand();
    return (int)(big % n);
}

// Mixes the array into random order (Fisher-Yates). The seed is fixed, so the same
// order is produced on every run.
void shuffleRecords(Record* a, int n) {
    srand(42);
    for (int i = n - 1; i > 0; i--) {
        int j = randomBelow(i + 1);
        Record temp = a[i];
        a[i] = a[j];
        a[j] = temp;
    }
}

// Creates an empty data structure: 1 = Sorted Array, 2 = Linked List, 3 = BST.
RecordStore* createStructure(int choice) {
    if (choice == 1) return new SortedArray();
    if (choice == 2) return new LinkedList();
    if (choice == 3) return new BST();
    return NULL;
}

const char* structureName(int choice) {
    if (choice == 1) return "Sorted Array";
    if (choice == 2) return "Linked List";
    return "BST";
}

// ---------------------------------------------------------------------------
// Benchmark
// ---------------------------------------------------------------------------

struct BenchResult {
    int structure;                  // 1, 2 or 3
    int n;                          // number of records used

    double buildMs, lookupMs, historyMs, reportMs, mixedMs, deleteMs;
    long long buildCmp, lookupCmp, historyCmp, reportCmp, mixedCmp;   // key comparisons

    double structMB;                // memory held by the structure after the build
    double peakRamMB;               // growth of the peak memory use of the program
};

// 30 days of one animal ending on the day of a random record of the pool.
void historyQuery(RecordStore* store, Record* pool, int n) {
    Record r = pool[randomBelow(n)];
    double total;
    store->rangeQuery(makeKey(r.animal_id, r.day_idx - 29), makeKey(r.animal_id, r.day_idx), total);
}

/**
 * Runs the whole workload on a new data structure.
 * pool = shuffled records, n = how many of them to use.
 */
BenchResult runBenchmark(int structureChoice, Record* pool, int n) {
    BenchResult res;
    res.structure = structureChoice;
    res.n = n;

    double ramBefore = currentMemoryMB();
    RecordStore* store = createStructure(structureChoice);
    srand(99);                                  // same random operations on every run
    Record out;
    double total;
    clock_t t0;

    // 1. Build
    t0 = clock();
    for (int i = 0; i < n; i++) {
        store->insert(pool[i]);
    }
    res.buildMs = msSince(t0);
    res.buildCmp = store->comparisons;
    res.structMB = store->memoryMB();

    // 2. Lookups
    store->comparisons = 0;
    t0 = clock();
    for (int i = 0; i < 10000; i++) {
        store->find(keyOf(pool[randomBelow(n)]), out);
    }
    res.lookupMs = msSince(t0);
    res.lookupCmp = store->comparisons;

    // 3. Animal histories
    store->comparisons = 0;
    t0 = clock();
    for (int i = 0; i < 1000; i++) {
        historyQuery(store, pool, n);
    }
    res.historyMs = msSince(t0);
    res.historyCmp = store->comparisons;

    // 4. Farm reports: for every animal one range query of 30 days
    store->comparisons = 0;
    t0 = clock();
    for (int rep = 0; rep < 20; rep++) {
        int from = randomBelow(1000);
        for (int a = 1; a <= BENCH_ANIMALS; a++) {
            store->rangeQuery(makeKey(a, from), makeKey(a, from + 29), total);
        }
    }
    res.reportMs = msSince(t0);
    res.reportCmp = store->comparisons;

    // 5. Mixed workload: 10,000 operations. Deleted records are put back later.
    int* deleted = new int[10000];
    int deletedCount = 0;
    store->comparisons = 0;
    t0 = clock();
    for (int op = 0; op < 10000; op++) {
        int r = randomBelow(100);
        if (r < 50) {                                   // 50%: lookup
            store->find(keyOf(pool[randomBelow(n)]), out);
        } else if (r < 70) {                            // 20%: history
            historyQuery(store, pool, n);
        } else if (r < 85) {                            // 15%: delete a record
            int idx = randomBelow(n);
            if (store->remove(keyOf(pool[idx]))) {
                deleted[deletedCount] = idx;
                deletedCount++;
            }
        } else if (deletedCount > 0) {                  // 15%: insert a deleted record again
            deletedCount--;
            store->insert(pool[deleted[deletedCount]]);
        } else {
            store->find(keyOf(pool[randomBelow(n)]), out);
        }
    }
    res.mixedMs = msSince(t0);
    res.mixedCmp = store->comparisons;
    delete[] deleted;

    // 6. Delete 5,000 records
    int deleteCount = 5000;
    if (deleteCount > n) {
        deleteCount = n;
    }
    t0 = clock();
    for (int i = 0; i < deleteCount; i++) {
        store->remove(keyOf(pool[i]));
    }
    res.deleteMs = msSince(t0);

    res.peakRamMB = peakMemoryMB() - ramBefore;
    if (res.peakRamMB < 0) {
        res.peakRamMB = 0;
    }
    delete store;
    return res;
}

// ---------------------------------------------------------------------------
// CSV output
// ---------------------------------------------------------------------------

const char* csvHeader() {
    return "structure,n,repeat,build_ms,lookup_ms,history_ms,report_ms,mixed_ms,delete_ms,"
           "build_comparisons,lookup_comparisons,history_comparisons,report_comparisons,"
           "mixed_comparisons,struct_mb,peak_ram_mb";
}

// Writes one result as one CSV line.
void writeCsvRow(ostream& out, BenchResult& r, int repeat) {
    out << structureName(r.structure) << "," << r.n << "," << repeat << ","
        << r.buildMs << "," << r.lookupMs << "," << r.historyMs << ","
        << r.reportMs << "," << r.mixedMs << "," << r.deleteMs << ","
        << r.buildCmp << "," << r.lookupCmp << "," << r.historyCmp << ","
        << r.reportCmp << "," << r.mixedCmp << ","
        << r.structMB << "," << r.peakRamMB << "\n";
}

// Adds one result to a CSV file (the header line is written if the file is new or empty).
bool appendCsvRow(const char* path, BenchResult& r, int repeat) {
    bool needHeader = true;
    ifstream check(path);
    char c;
    if (check >> c) {
        needHeader = false;
    }
    check.close();

    ofstream file(path, ios::app);
    if (!file) {
        return false;
    }
    if (needHeader) {
        file << csvHeader() << "\n";
    }
    writeCsvRow(file, r, repeat);
    file.close();
    return true;
}
