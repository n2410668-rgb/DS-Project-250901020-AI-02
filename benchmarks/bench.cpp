/**
 * @file bench.cpp
 * @brief Runs the benchmark of ONE data structure for ONE size N and prints one CSV line.
 *
 * Usage: bench <csv-file> <structure 1-3> <N> <repeat>
 *   structure: 1 = Sorted Array, 2 = Linked List, 3 = BST
 *
 * run_all.py starts this program once for every combination of structure, N and repeat.
 * A new program run per combination gives clean memory numbers, because the memory of
 * an earlier run cannot be reused by the next one.
 *
 * Build (from the project folder):
 *   Linux/Mac : g++ -O2 -std=c++17 -I src benchmarks/bench.cpp -o bench
 *   Windows   : g++ -O2 -std=c++17 -I src benchmarks/bench.cpp -o bench -lpsapi
 */
#include <iostream>
#include <cstdlib>
#include "csv_loader.h"
#include "benchmark.h"
using namespace std;

int main(int argc, char** argv) {
    if (argc < 5) {
        cout << "Usage: bench <csv-file> <structure 1-3> <N> <repeat>\n";
        return 1;
    }
    const char* path = argv[1];
    int structure = atoi(argv[2]);
    int n = atoi(argv[3]);
    int repeat = atoi(argv[4]);

    if (structure < 1 || structure > 3 || n < 1) {
        cout << "Invalid structure or N.\n";
        return 1;
    }

    int count;
    Record* pool = loadCSV(path, count, 0);
    if (pool == NULL) {
        return 1;
    }
    shuffleRecords(pool, count);                // random sample: N records from all animals and days
    if (n > count) {
        n = count;
    }

    BenchResult res = runBenchmark(structure, pool, n);
    writeCsvRow(cout, res, repeat);

    delete[] pool;
    return 0;
}
