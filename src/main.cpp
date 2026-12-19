/**
 * @file main.cpp
 * @brief Menu-driven program (Version 1).
 *
 * The program keeps one pointer to a RecordStore. Selecting a data structure only changes
 * which object that pointer points to; all menu options work through the RecordStore
 * functions, so they behave the same way for Sorted Array, Linked List and BST.
 *
 * Input reading and printing are in ui_helpers.h, date conversion in date_utils.h.
 * The menu is shown once at the start (and again with option 13); every result is printed
 * directly above the next question, so it is always the last thing on the screen.
 *
 * Usage: milk [path-to-csv]        (default: data/milk_data.csv)
 */
#include <iostream>
#include <ctime>                // clock() for timing
#include "csv_loader.h"
#include "ui_helpers.h"
#include "benchmark.h"          // the three data structures, timing, shuffle and the benchmark
using namespace std;

const int BST_SORTED_LIMIT = 5000;      // a BST built from sorted data becomes very deep
const int LIST_RANDOM_LIMIT = 20000;    // a linked list built from random data is very slow

// ---------------------------------------------------------------------------
// Helper functions (timing, shuffle and createStructure are in benchmark.h)
// ---------------------------------------------------------------------------

// True if a structure is selected and holds records; otherwise prints what to do.
bool storeReady(RecordStore* store) {
    if (store == NULL) {
        cout << "ERROR: select a data structure first (option 2).\n";
        return false;
    }
    if (store->size() == 0) {
        cout << "ERROR: the structure is empty. Build it from the dataset first (option 3).\n";
        return false;
    }
    return true;
}

// Reads a "from" and a "to" date; false (after an ERROR message) if one is wrong.
bool readDateRange(int& from, int& to) {
    if (!readDate("From date", from)) return false;
    if (!readDate("To date", to)) return false;
    if (from > to) {
        cout << "ERROR: the 'from' date must not be after the 'to' date.\n";
        return false;
    }
    return true;
}

// ---------------------------------------------------------------------------
// Operations
// ---------------------------------------------------------------------------

/**
 * Inserts the first n records of 'data' into 'store' and prints a summary.
 * shuffled = true  : records are inserted in random order
 * shuffled = false : records are inserted in file order (increasing key order)
 */
void buildStructure(RecordStore& store, Record* data, int dataCount, int n,
                    bool shuffled, int structureChoice) {
    if (n <= 0 || n > dataCount) {
        n = dataCount;
    }
    if (!shuffled && structureChoice == 3 && n > BST_SORTED_LIMIT) {
        cout << "Note: sorted input turns a BST into a linked list. "
             << "Using only the first " << BST_SORTED_LIMIT << " records.\n";
        n = BST_SORTED_LIMIT;
    }
    if (shuffled && structureChoice == 2 && n > LIST_RANDOM_LIMIT) {
        cout << "Note: a linked list needs a long search for every random insert. "
             << "Using only the first " << LIST_RANDOM_LIMIT << " records.\n";
        n = LIST_RANDOM_LIMIT;
    }

    Record* input = new Record[n];
    for (int i = 0; i < n; i++) {
        input[i] = data[i];
    }
    if (shuffled) {
        shuffleRecords(input, n);
    }

    cout << "Building " << store.name() << " ... please wait.\n";
    store.comparisons = 0;
    clock_t start = clock();
    for (int i = 0; i < n; i++) {
        store.insert(input[i]);
    }
    double ms = msSince(start);
    delete[] input;

    printTitle("BUILD COMPLETE");
    printLabel("Structure");        cout << store.name() << "\n";
    printLabel("Records inserted"); cout << n << "\n";
    printLabel("Insertion order");
    if (shuffled) {
        cout << "random\n";
    } else {
        cout << "file order (sorted by animal, then date)\n";
    }
    printLabel("Time taken");       cout << round2(ms) << " ms\n";
    printLabel("Memory used");      cout << round2(store.memoryMB()) << " MB\n";
    printLabel("Key comparisons");  cout << store.comparisons << "  (times two keys were compared; fewer = faster)\n";
    store.printExtra();
    cout << DOUBLE_LINE << "\n";
}

// For every animal: one range query over fromDay..toDay.
// totals[a] = milk of animal a, counts[a] = number of records found. Returns the farm total.
double farmTotals(RecordStore& store, int fromDay, int toDay, double totals[], int counts[]) {
    double farm = 0;
    for (int a = firstAnimal; a <= lastAnimal; a++) {
        double t;
        counts[a] = store.rangeQuery(makeKey(a, fromDay), makeKey(a, toDay), t);
        totals[a] = t;
        farm = farm + t;
    }
    return farm;
}

// Farm-wide report for a date range, laid out like a short document.
void farmReport(RecordStore& store, int fromDay, int toDay) {
    double totals[MAX_ANIMALS + 1];
    int counts[MAX_ANIMALS + 1];

    store.comparisons = 0;
    clock_t start = clock();
    double farm = farmTotals(store, fromDay, toDay, totals, counts);
    double ms = msSince(start);

    int withRecords = 0;
    int totalRecords = 0;
    int best = -1;
    int worst = -1;
    for (int a = firstAnimal; a <= lastAnimal; a++) {
        if (counts[a] == 0) {
            continue;
        }
        withRecords++;
        totalRecords = totalRecords + counts[a];
        if (best == -1 || totals[a] > totals[best]) best = a;
        if (worst == -1 || totals[a] < totals[worst]) worst = a;
    }

    printTitle("FARM MILK PRODUCTION REPORT");
    printLabel("Period");                 printPeriod(fromDay, toDay); cout << "\n";
    printLabel("Data structure used");    cout << store.name() << "\n";
    cout << LINE << "\n";
    printLabel("Animals in the herd");    cout << lastAnimal - firstAnimal + 1 << "\n";
    printLabel("Animals with records");   cout << withRecords << "\n";
    printLabel("Records counted");        cout << totalRecords << "\n";
    cout << LINE << "\n";
    printLabel("Total milk produced");    cout << round2(farm) << " L\n";
    if (withRecords > 0) {
        printLabel("Average per animal");     cout << round2(farm / withRecords) << " L in the period\n";
        printLabel("Average per animal-day"); cout << round2(farm / totalRecords) << " L\n";
        printLabel("Highest producer");       cout << "animal " << best << " (" << round2(totals[best]) << " L)\n";
        printLabel("Lowest producer");        cout << "animal " << worst << " (" << round2(totals[worst]) << " L)\n";
    } else {
        cout << "  No records exist in this period.\n";
    }
    cout << LINE << "\n";
    printLabel("Search work");            cout << store.comparisons << " key comparisons (fewer = faster)\n";
    printLabel("Time taken");             cout << round2(ms) << " ms\n";
    cout << DOUBLE_LINE << "\n";
}

// Prints the k animals with the most milk in fromDay..toDay.
void topProducers(RecordStore& store, int fromDay, int toDay, int k) {
    double totals[MAX_ANIMALS + 1];
    int counts[MAX_ANIMALS + 1];
    bool used[MAX_ANIMALS + 1];
    farmTotals(store, fromDay, toDay, totals, counts);
    for (int a = 0; a <= MAX_ANIMALS; a++) {
        used[a] = false;
    }

    printTitle("TOP MILK PRODUCERS");
    printLabel("Period");           printPeriod(fromDay, toDay); cout << "\n";
    printLabel("Data structure used"); cout << store.name() << "\n";
    cout << LINE << "\n";
    cout << "  Rank\tAnimal\tTotal milk (L)\tRecords\n";
    for (int rank = 1; rank <= k; rank++) {
        int best = -1;                          // largest total not used yet
        for (int a = firstAnimal; a <= lastAnimal; a++) {
            if (!used[a] && (best == -1 || totals[a] > totals[best])) {
                best = a;
            }
        }
        if (best == -1) {
            break;
        }
        used[best] = true;
        cout << "  " << rank << "\t" << best << "\t" << round2(totals[best])
             << "\t\t" << counts[best] << "\n";
    }
    cout << DOUBLE_LINE << "\n";
}

// Runs the same work on all three structures: build from shuffled records,
// 10,000 random lookups, and one farm report over (up to) 30 days.
void quickCompare(Record* data, int dataCount, int n) {
    if (n <= 0 || n > dataCount) {
        n = dataCount;
    }
    if (n > LIST_RANDOM_LIMIT) {
        cout << "Note: the linked list is very slow on large random input. "
             << "Using only " << LIST_RANDOM_LIMIT << " records.\n";
        n = LIST_RANDOM_LIMIT;
    }
    Record* input = new Record[n];
    for (int i = 0; i < n; i++) {
        input[i] = data[i];
    }
    shuffleRecords(input, n);

    int reportFrom = firstDay + (lastDay - firstDay) / 3;
    int reportTo = reportFrom + 29;
    if (reportTo > lastDay) {
        reportTo = lastDay;
    }

    cout << "Running the same work on all three structures ... please wait.\n";
    printTitle("QUICK COMPARISON OF THE THREE DATA STRUCTURES");
    printLabel("Records used");     cout << n << " (inserted in random order)\n";
    printLabel("Lookups");          cout << "10000 random single-record searches\n";
    printLabel("Farm report");      cout << "one report over " << reportTo - reportFrom + 1 << " days\n";
    printLabel("Times shown in");   cout << "milliseconds (smaller = faster)\n";
    cout << LINE << "\n";
    cout << "Structure\tBuild\tLookups\tReport\tMemory(MB)\n";

    for (int c = 1; c <= 3; c++) {
        RecordStore* s = createStructure(c);

        clock_t t0 = clock();
        for (int i = 0; i < n; i++) {
            s->insert(input[i]);
        }
        double buildMs = msSince(t0);

        srand(7);
        Record out;
        t0 = clock();
        for (int i = 0; i < 10000; i++) {
            s->find(keyOf(input[randomBelow(n)]), out);
        }
        double lookupMs = msSince(t0);

        double totals[MAX_ANIMALS + 1];
        int counts[MAX_ANIMALS + 1];
        t0 = clock();
        farmTotals(*s, reportFrom, reportTo, totals, counts);
        double reportMs = msSince(t0);

        cout << s->name() << "\t" << round2(buildMs) << "\t" << round2(lookupMs) << "\t"
             << round2(reportMs) << "\t" << round2(s->memoryMB()) << "\n";
        delete s;
    }
    cout << DOUBLE_LINE << "\n";
    delete[] input;
}

// Runs the benchmark workload on the selected structure, shows the result and saves it to a CSV file.
void benchmarkMenu(Record* data, int dataCount, int structureChoice) {
    int n = readIntInRange("How many records to use (1 to dataset size): ", 1, dataCount);
    if (structureChoice == 2 && n > 50000) {
        cout << "Note: the linked list needs a long time for this size (about a minute or more).\n";
    }

    Record* pool = new Record[dataCount];           // shuffled copy, so the records are a random sample
    for (int i = 0; i < dataCount; i++) {
        pool[i] = data[i];
    }
    shuffleRecords(pool, dataCount);

    cout << "Running the benchmark on " << structureName(structureChoice) << " ... please wait.\n";
    BenchResult res = runBenchmark(structureChoice, pool, n);
    delete[] pool;

    printTitle("BENCHMARK RESULT");
    printLabel("Structure");          cout << structureName(structureChoice) << "\n";
    printLabel("Records used");       cout << n << "\n";
    cout << LINE << "\n";
    cout << "  Operation\t\t\tTime (ms)\tKey comparisons\n";
    cout << "  Build (insert N)\t\t" << round2(res.buildMs) << "\t\t" << res.buildCmp << "\n";
    cout << "  10,000 lookups\t\t" << round2(res.lookupMs) << "\t\t" << res.lookupCmp << "\n";
    cout << "  1,000 animal histories\t" << round2(res.historyMs) << "\t\t" << res.historyCmp << "\n";
    cout << "  20 farm reports\t\t" << round2(res.reportMs) << "\t\t" << res.reportCmp << "\n";
    cout << "  10,000 mixed operations\t" << round2(res.mixedMs) << "\t\t" << res.mixedCmp << "\n";
    cout << "  5,000 deletes\t\t" << round2(res.deleteMs) << "\n";
    cout << LINE << "\n";
    printLabel("Structure memory");   cout << round2(res.structMB) << " MB\n";
    printLabel("Peak RAM growth");    cout << round2(res.peakRamMB) << " MB  (approximate inside the menu)\n";

    const char* file = "benchmarks/results/cli_results.csv";
    if (appendCsvRow(file, res, 1)) {
        printLabel("Saved to");       cout << file << "\n";
    } else {
        cout << "ERROR: could not write " << file << " (create the folder benchmarks/results first).\n";
    }
    cout << DOUBLE_LINE << "\n";
}

// ---------------------------------------------------------------------------
// Main program
// ---------------------------------------------------------------------------
int main(int argc, char** argv) {
    const char* path = "data/milk_data.csv";
    if (argc > 1) {
        path = argv[1];
    }

    Record* data = NULL;            // records loaded from the file
    int dataCount = 0;
    RecordStore* store = NULL;      // the selected data structure
    int structureChoice = 0;

    printMenu();

    while (true) {
        printStatus(store, data, dataCount);
        int choice = readInt("Enter option (13 = show menu, 0 = exit): ");

        if (choice == 0) {
            break;
        }

        if (choice == 13) {                                 // show the menu again
            printMenu();
            continue;
        }

        if (choice == 1) {                                  // load the dataset
            delete[] data;
            data = loadCSV(path, dataCount, 0);
            if (data != NULL) {
                updateDatasetRange(data, dataCount);
                printDatasetInfo(data, dataCount);
            }
            continue;
        }

        if (choice == 2) {                                  // select a structure
            cout << "  1. Sorted Array  - records kept in key order, binary search\n";
            cout << "  2. Linked List   - sorted chain of nodes, searched node by node\n";
            cout << "  3. BST           - binary search tree (not balanced)\n";
            int c = readIntInRange("Select structure (1 to 3): ", 1, 3);
            delete store;
            store = createStructure(c);
            structureChoice = c;
            printStructureInfo(c, *store);
            continue;
        }

        if (choice == 4) {                                  // dataset information
            if (data == NULL) {
                cout << "ERROR: load the dataset first (option 1).\n";
            } else {
                printDatasetInfo(data, dataCount);
            }
            continue;
        }

        if (choice == 12) {                                 // compare all three
            if (data == NULL) {
                cout << "ERROR: load the dataset first (option 1).\n";
                continue;
            }
            int n = readIntInRange("How many records to use (0 = all): ", 0, dataCount);
            quickCompare(data, dataCount, n);
            continue;
        }

        if (choice < 0 || choice > 14) {
            cout << "ERROR: please choose a number from the menu (0 to 14).\n";
            continue;
        }

        if (store == NULL) {
            cout << "ERROR: select a data structure first (option 2).\n";
            continue;
        }

        if (choice == 3) {                                  // build
            if (data == NULL) {
                cout << "ERROR: load the dataset first (option 1).\n";
                continue;
            }
            int n = readIntInRange("How many records to insert (0 = all): ", 0, dataCount);
            int order = readIntInRange("Insertion order (1 = file order, 2 = random order): ", 1, 2);
            delete store;
            store = createStructure(structureChoice);
            buildStructure(*store, data, dataCount, n, order == 2, structureChoice);

        } else if (choice == 5) {                           // add a record
            cout << "\n----- ADD A RECORD (option 4 shows the allowed values) -----\n";
            Record r;
            if (!readAnimal(r.animal_id)) continue;
            if (!readDate("Date of the record", r.day_idx)) continue;
            r.morning_L    = (float)readDoubleInRange("Morning milk in litres (0 to 50): ", 0, 50);
            r.evening_L    = (float)readDoubleInRange("Evening milk in litres (0 to 50): ", 0, 50);
            r.fat_pct      = (float)readDoubleInRange("Fat percentage (0 to 10): ", 0, 10);
            r.snf_pct      = (float)readDoubleInRange("SNF percentage (0 to 15): ", 0, 15);
            r.breed        = readIntInRange("Breed (0=Holstein 1=Sahiwal 2=Cholistani 3=Nili-Ravi): ", 0, 3);
            r.lactation_no = readIntInRange("Lactation number (1 to 15): ", 1, 15);
            if (store->insert(r)) {
                printTitle("RECORD ADDED");
                printRecord(r);
                cout << DOUBLE_LINE << "\n";
            } else {
                cout << "ERROR: a record for animal " << r.animal_id << " on ";
                printDate(r.day_idx);
                cout << " already exists. Nothing was added.\n";
            }

        } else if (choice == 6) {                           // look up
            if (!storeReady(store)) continue;
            int a, day;
            if (!readAnimal(a)) continue;
            if (!readDate("Date", day)) continue;
            Record r;
            store->comparisons = 0;
            bool found = store->find(makeKey(a, day), r);

            printTitle("RECORD LOOKUP");
            printLabel("Searched for");  cout << "animal " << a << " on "; printDate(day); cout << "\n";
            printLabel("Result");
            if (found) {
                cout << "FOUND\n";
                cout << LINE << "\n";
                printRecord(r);
            } else {
                cout << "NOT FOUND (no record exists for that animal on that day)\n";
            }
            cout << LINE << "\n";
            printLabel("Search cost");   cout << store->comparisons << " key comparisons (fewer = faster)\n";
            printLabel("Structure used"); cout << store->name() << "\n";
            cout << DOUBLE_LINE << "\n";

        } else if (choice == 7) {                           // animal history
            if (!storeReady(store)) continue;
            int a, from, to;
            if (!readAnimal(a)) continue;
            if (!readDateRange(from, to)) continue;
            double total;
            store->comparisons = 0;
            int n = store->rangeQuery(makeKey(a, from), makeKey(a, to), total);

            printTitle("ANIMAL HISTORY");
            printLabel("Animal id");     cout << a << "\n";
            printLabel("Period");        printPeriod(from, to); cout << "\n";
            cout << LINE << "\n";
            printLabel("Records found"); cout << n << "  (" << (to - from + 1) - n << " days have no record)\n";
            printLabel("Total milk");    cout << round2(total) << " L\n";
            if (n > 0) {
                printLabel("Average per day"); cout << round2(total / n) << " L\n";
            }
            cout << LINE << "\n";
            printLabel("Search cost");   cout << store->comparisons << " key comparisons (fewer = faster)\n";
            printLabel("Structure used"); cout << store->name() << "\n";
            cout << DOUBLE_LINE << "\n";

        } else if (choice == 8) {                           // farm report
            if (!storeReady(store)) continue;
            int from, to;
            if (!readDateRange(from, to)) continue;
            farmReport(*store, from, to);

        } else if (choice == 9) {                           // top-K
            if (!storeReady(store)) continue;
            int from, to;
            if (!readDateRange(from, to)) continue;
            int k = readIntInRange("How many animals to show (1 to 20): ", 1, 20);
            topProducers(*store, from, to, k);

        } else if (choice == 10) {                          // delete
            if (!storeReady(store)) continue;
            int a, day;
            if (!readAnimal(a)) continue;
            if (!readDate("Date", day)) continue;
            bool removed = store->remove(makeKey(a, day));

            printTitle("DELETE A RECORD");
            printLabel("Record");        cout << "animal " << a << " on "; printDate(day); cout << "\n";
            printLabel("Result");
            if (removed) {
                cout << "DELETED\n";
            } else {
                cout << "NOT FOUND (nothing was deleted)\n";
            }
            printLabel("Records now stored"); cout << store->size() << "\n";
            cout << DOUBLE_LINE << "\n";

        } else if (choice == 11) {                          // statistics
            printStats(*store);

        } else if (choice == 14) {                          // benchmark
            if (data == NULL) {
                cout << "ERROR: load the dataset first (option 1).\n";
                continue;
            }
            benchmarkMenu(data, dataCount, structureChoice);
        }
    }

    delete store;
    delete[] data;
    cout << "Goodbye.\n";
    return 0;
}
