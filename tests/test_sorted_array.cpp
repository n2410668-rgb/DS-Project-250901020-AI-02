/**
 * @file test_sorted_array.cpp
 * @brief Unit tests for SortedArray, focused on edge cases.
 *
 * Build: g++ -std=c++17 tests/test_sorted_array.cpp -I src -o test_sa
 * Run:   ./test_sa      (Windows: .\test_sa.exe)
 */
#include <iostream>
#include <cstdlib>
#include "sorted_array.h"
using namespace std;

int passed = 0;
int failed = 0;

/// Records the result of one check and prints PASS or FAIL.
void check(bool condition, const char* name) {
    if (condition) {
        passed++;
        cout << "  [PASS] " << name << "\n";
    } else {
        failed++;
        cout << "  [FAIL] " << name << "\n";
    }
}

/// Builds a record with the given key fields and yields; other fields are zero.
Record makeRecord(int animal, int day, float morning, float evening) {
    Record r;
    r.animal_id = animal;
    r.day_idx = day;
    r.morning_L = morning;
    r.evening_L = evening;
    r.fat_pct = 0;
    r.snf_pct = 0;
    r.breed = 0;
    r.lactation_no = 1;
    return r;
}

int main() {
    cout << "=== SortedArray tests ===\n";

    cout << "Test 1: empty array\n";
    {
        SortedArray a;
        double total;
        Record out;
        check(a.size() == 0,                         "size is 0");
        check(a.find(makeKey(1, 1), out) == false,   "find returns false");
        check(a.remove(makeKey(1, 1)) == false,      "remove returns false");
        check(a.rangeQuery(0, 99999999, total) == 0, "range returns 0 records");
    }

    cout << "Test 2: insert and find\n";
    {
        SortedArray a;
        Record out;
        check(a.insert(makeRecord(5, 10, 5, 4)) == true,          "insert succeeds");
        check(a.find(makeKey(5, 10), out) && out.animal_id == 5,  "find returns the stored record");
        check(a.find(makeKey(5, 11), out) == false,               "missing key returns false");
    }

    cout << "Test 3: duplicate key\n";
    {
        SortedArray a;
        a.insert(makeRecord(3, 3, 5, 4));
        check(a.insert(makeRecord(3, 3, 5, 4)) == false, "duplicate is rejected");
        check(a.size() == 1,                             "size unchanged");
    }

    cout << "Test 4: descending-order inserts\n";
    {
        SortedArray a;
        for (int day = 100; day >= 1; day--) {
            a.insert(makeRecord(1, day, 5, 4));
        }
        check(a.size() == 100 && a.isSorted(), "100 inserts, array stays sorted");
    }

    cout << "Test 5: capacity growth\n";
    {
        SortedArray a;                          // initial capacity is 16
        Record out;
        for (int day = 0; day < 1000; day++) {
            a.insert(makeRecord(2, day, 5, 4));
        }
        bool allFound = true;
        for (int day = 0; day < 1000; day++) {
            if (a.find(makeKey(2, day), out) == false) allFound = false;
        }
        check(a.size() == 1000 && allFound, "1000 inserts, all found after growth");
    }

    cout << "Test 6: remove\n";
    {
        SortedArray a;
        Record out;
        for (int day = 1; day <= 5; day++) {
            a.insert(makeRecord(1, day, 5, 4));
        }
        check(a.remove(makeKey(1, 1)) == true,  "remove first element");
        check(a.remove(makeKey(1, 5)) == true,  "remove last element");
        check(a.remove(makeKey(1, 3)) == true,  "remove middle element");
        check(a.remove(makeKey(1, 3)) == false, "removing again returns false");
        check(a.size() == 2 && a.isSorted(),    "two elements left, still sorted");
        check(a.find(makeKey(1, 2), out) && a.find(makeKey(1, 4), out), "remaining keys found");
    }

    cout << "Test 7: range query\n";
    {
        SortedArray a;
        // 3 animals x 10 days; every record yields 5 + 5 = 10 litres.
        for (int animal = 1; animal <= 3; animal++) {
            for (int day = 0; day < 10; day++) {
                a.insert(makeRecord(animal, day, 5, 5));
            }
        }
        double total;
        int n = a.rangeQuery(makeKey(2, 3), makeKey(2, 7), total);
        check(n == 5 && total == 50.0, "animal 2, days 3..7: 5 records, 50 L");

        n = a.rangeQuery(makeKey(2, 50), makeKey(2, 60), total);
        check(n == 0, "window with no records returns 0");

        n = a.rangeQuery(makeKey(1, 0), makeKey(3, 9), total);
        check(n == 30, "full range returns all 30 records");
    }

    cout << "Test 8: randomised stress test\n";
    {
        srand(123);
        SortedArray a;
        Record out;
        int animals[3000];
        int days[3000];
        int stored = 0;

        for (int i = 0; i < 3000; i++) {
            int animal = rand() % 150 + 1;
            int day = rand() % 1095;
            if (a.insert(makeRecord(animal, day, 5, 4))) {
                animals[stored] = animal;
                days[stored] = day;
                stored++;
            }
        }

        bool allFound = true;
        for (int i = 0; i < stored; i++) {
            if (a.find(makeKey(animals[i], days[i]), out) == false) allFound = false;
        }
        check(a.size() == stored && a.isSorted() && allFound, "random inserts: sorted, all keys found");

        for (int i = 0; i < stored; i += 2) {
            a.remove(makeKey(animals[i], days[i]));
        }
        bool restFound = true;
        for (int i = 1; i < stored; i += 2) {
            if (a.find(makeKey(animals[i], days[i]), out) == false) restFound = false;
        }
        check(a.isSorted() && restFound, "after removing half: sorted, remaining keys found");
    }

    cout << "\nPassed: " << passed << "   Failed: " << failed << "\n";
    return failed == 0 ? 0 : 1;
}
