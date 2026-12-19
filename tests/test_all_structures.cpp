/**
 * @file test_all_structures.cpp
 * @brief The same tests run on SortedArray, LinkedList and BST.
 *
 * All three are used through the RecordStore base class. A random test also compares each
 * structure with a simple table (present[animal][day]) that records what should be stored.
 *
 * Build: g++ -std=c++17 tests/test_all_structures.cpp -I src -o test_all
 * Run:   ./test_all        (Windows: .\test_all.exe)
 */
#include <iostream>
#include <cstdlib>
#include "sorted_array.h"
#include "linked_list.h"
#include "bst.h"
#include "date_utils.h"
using namespace std;

int passed = 0;
int failed = 0;
const char* currentStructure = "";

// Counts a passed test; prints the name of a failed one.
void check(bool condition, const char* name) {
    if (condition) {
        passed++;
    } else {
        failed++;
        cout << "  [FAIL] " << currentStructure << ": " << name << "\n";
    }
}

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

bool present[151][1095];        // what the structure is expected to contain

// Tests that every data structure must pass.
void runSuite(RecordStore& s) {
    Record out;
    double total;

    // 1. Empty structure
    check(s.size() == 0,                         "empty: size is 0");
    check(s.find(makeKey(1, 1), out) == false,   "empty: find fails");
    check(s.remove(makeKey(1, 1)) == false,      "empty: remove fails");
    check(s.rangeQuery(0, 99999999, total) == 0, "empty: range is empty");

    // 2. Insert, find, duplicate
    check(s.insert(makeRecord(5, 10, 6, 4)) == true,          "insert works");
    check(s.find(makeKey(5, 10), out) && out.animal_id == 5,  "find returns the record");
    check(s.find(makeKey(5, 11), out) == false,               "find of a missing key fails");
    check(s.insert(makeRecord(5, 10, 1, 1)) == false,         "duplicate is rejected");
    check(s.size() == 1,                                      "size unchanged by duplicate");
    check(s.remove(makeKey(5, 10)) == true && s.size() == 0,  "remove the only record");

    // 3. Removing different kinds of nodes (insert order 50,30,70,20,40,60,80)
    int days[7] = {50, 30, 70, 20, 40, 60, 80};
    for (int i = 0; i < 7; i++) {
        s.insert(makeRecord(1, days[i], 5, 5));
    }
    check(s.remove(makeKey(1, 20)) == true,  "remove a leaf");
    check(s.remove(makeKey(1, 30)) == true,  "remove a node with one child");
    check(s.remove(makeKey(1, 50)) == true,  "remove the root (two children)");
    check(s.remove(makeKey(1, 50)) == false, "removing it again fails");
    check(s.size() == 4,                     "four records remain");
    check(s.find(makeKey(1, 40), out) && s.find(makeKey(1, 60), out) &&
          s.find(makeKey(1, 70), out) && s.find(makeKey(1, 80), out), "remaining keys found");
    for (int i = 0; i < 7; i++) {
        s.remove(makeKey(1, days[i]));
    }
    check(s.size() == 0, "everything removed, structure empty again");

    // 4. Range query: 3 animals x 10 days, 10 litres per record
    for (int animal = 1; animal <= 3; animal++) {
        for (int day = 0; day < 10; day++) {
            s.insert(makeRecord(animal, day, 5, 5));
        }
    }
    int n = s.rangeQuery(makeKey(2, 3), makeKey(2, 7), total);
    check(n == 5 && total == 50.0, "range: animal 2, days 3..7 = 5 records, 50 L");
    n = s.rangeQuery(makeKey(2, 50), makeKey(2, 60), total);
    check(n == 0, "range: no records");
    n = s.rangeQuery(makeKey(1, 0), makeKey(3, 9), total);
    check(n == 30 && total == 300.0, "range: all records");
    n = s.rangeQuery(makeKey(3, 9), makeKey(3, 9), total);
    check(n == 1, "range: a single key");

    // 5. Random insert / remove / find, compared with the table 'present'
    srand(2026);
    for (int a = 0; a <= 150; a++) {
        for (int d = 0; d < 1095; d++) {
            present[a][d] = false;
        }
    }
    for (int animal = 1; animal <= 3; animal++) {
        for (int day = 0; day < 10; day++) {
            present[animal][day] = true;
        }
    }
    int expectedSize = 30;
    bool allAgree = true;

    for (int i = 0; i < 20000; i++) {
        int a = rand() % 5 + 1;
        int d = rand() % 40;
        int op = rand() % 3;
        if (op == 0) {
            bool ok = s.insert(makeRecord(a, d, 5, 5));
            if (ok == present[a][d]) allAgree = false;
            if (ok) { present[a][d] = true; expectedSize++; }
        } else if (op == 1) {
            bool ok = s.remove(makeKey(a, d));
            if (ok != present[a][d]) allAgree = false;
            if (ok) { present[a][d] = false; expectedSize--; }
        } else {
            bool ok = s.find(makeKey(a, d), out);
            if (ok != present[a][d]) allAgree = false;
        }
    }
    check(allAgree, "random operations agree with the table");
    check(s.size() == expectedSize, "size agrees with the table");

    bool rangesAgree = true;
    for (int a = 1; a <= 5; a++) {
        int expected = 0;
        for (int d = 5; d <= 30; d++) {
            if (present[a][d]) expected++;
        }
        int got = s.rangeQuery(makeKey(a, 5), makeKey(a, 30), total);
        if (got != expected || total != expected * 10.0) rangesAgree = false;
    }
    check(rangesAgree, "range queries agree with the table");
}

int main() {
    cout << "=== Tests for all data structures ===\n";

    {
        SortedArray s;
        currentStructure = "Sorted Array";
        runSuite(s);
        check(s.isSorted(), "array is still sorted");
    }
    {
        LinkedList s;
        currentStructure = "Linked List";
        runSuite(s);
    }
    {
        BST s;
        currentStructure = "BST";
        runSuite(s);
    }

    // Linked list only
    currentStructure = "Linked List";
    {
        LinkedList l;
        double total;

        // Increasing keys are all added at the tail without searching.
        for (int d = 0; d < 1000; d++) {
            l.insert(makeRecord(1, d, 5, 5));
        }
        check(l.appends == 1000, "increasing keys are appended at the tail");

        // A smaller key becomes the new head; a key in between is linked in the middle.
        LinkedList m;
        m.insert(makeRecord(1, 50, 5, 5));
        m.insert(makeRecord(1, 90, 5, 5));
        m.insert(makeRecord(1, 10, 5, 5));
        m.insert(makeRecord(1, 70, 5, 5));
        check(m.size() == 4 && m.rangeQuery(makeKey(1, 0), makeKey(1, 99), total) == 4,
              "new head and middle insert keep all four records");
        check(m.rangeQuery(makeKey(1, 10), makeKey(1, 50), total) == 2 && total == 20.0,
              "records are in increasing key order");

        // The tail pointer must follow when the last node is removed.
        check(m.remove(makeKey(1, 90)) == true, "remove the tail");
        check(m.insert(makeRecord(1, 95, 5, 5)) == true, "append after the tail was removed");
        check(m.rangeQuery(makeKey(1, 0), makeKey(1, 99), total) == 4, "four records after re-append");

        // Remove everything, then use the list again.
        m.remove(makeKey(1, 10));
        m.remove(makeKey(1, 50));
        m.remove(makeKey(1, 70));
        m.remove(makeKey(1, 95));
        check(m.size() == 0, "list is empty after removing all nodes");
        check(m.insert(makeRecord(2, 1, 5, 5)) == true && m.size() == 1, "insert into an emptied list");
    }

    // BST only
    currentStructure = "BST";
    {
        BST t;
        for (int d = 0; d < 2000; d++) {
            t.insert(makeRecord(1, d, 5, 5));
        }
        check(t.depthReached() == 2000, "increasing inserts make a chain of height n");

        double total;
        check(t.rangeQuery(makeKey(1, 100), makeKey(1, 199), total) == 100,
              "range query on a very deep tree");

        BST r;
        srand(7);
        for (int i = 0; i < 5000; i++) {
            r.insert(makeRecord(rand() % 150 + 1, rand() % 1095, 5, 5));
        }
        check(r.depthReached() < 60, "random inserts keep the tree shallow");
    }

    // Date conversion
    currentStructure = "Dates";
    {
        check(dateToDay(1, 1, 2023) == 0,        "01-01-2023 is day 0");
        check(dateToDay(31, 12, 2023) == 364,    "31-12-2023 is day 364");
        check(dateToDay(1, 1, 2024) == 365,      "01-01-2024 is day 365");
        check(dateToDay(29, 2, 2024) == 424,     "29-02-2024 (leap day) is day 424");
        check(dateToDay(30, 12, 2025) == 1094,   "30-12-2025 is day 1094");
        check(dateToDay(29, 2, 2023) == -1,      "29-02-2023 is not a valid date");
        check(dateToDay(31, 4, 2024) == -1,      "31-04-2024 is not a valid date");
        check(dateToDay(15, 13, 2024) == -1,     "month 13 is not valid");
        check(dateToDay(31, 12, 2022) == -1,     "dates before 2023 are rejected");

        bool roundTrip = true;
        for (int day = 0; day < 1095; day++) {
            int d, m, y;
            dayToDate(day, d, m, y);
            if (dateToDay(d, m, y) != day) roundTrip = false;
        }
        check(roundTrip, "day -> date -> day works for every day of the dataset");
    }

    cout << "\nPassed: " << passed << "   Failed: " << failed << "\n";
    return failed == 0 ? 0 : 1;
}
