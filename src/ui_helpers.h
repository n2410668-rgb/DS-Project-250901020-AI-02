/**
 * @file ui_helpers.h
 * @brief Input reading (with checks) and printing for the menu program.
 *
 * Dates are typed as DD MM YYYY. Every animal id and date is checked against the animal
 * ids and the period of the loaded dataset; wrong values give an ERROR message.
 * All result blocks use the same layout: a title, then "label : value" lines.
 */
#pragma once
#include <iostream>
#include "record.h"
#include "record_store.h"
#include "date_utils.h"
using namespace std;

const int MAX_ANIMALS = 1000;           // size of the per-animal arrays
const char* LINE = "--------------------------------------------------";
const char* DOUBLE_LINE = "==================================================";

// Period and animal ids covered by the dataset. The starting values match the data
// generator; they are replaced by the real values when a dataset is loaded.
int firstDay = 0;
int lastDay = 1094;
int firstAnimal = 1;
int lastAnimal = 150;

// Finds the first/last day and animal id of the loaded records.
void updateDatasetRange(Record* data, int count) {
    if (count == 0) {
        return;
    }
    firstDay = lastDay = data[0].day_idx;
    firstAnimal = lastAnimal = data[0].animal_id;
    for (int i = 1; i < count; i++) {
        if (data[i].day_idx < firstDay) firstDay = data[i].day_idx;
        if (data[i].day_idx > lastDay) lastDay = data[i].day_idx;
        if (data[i].animal_id < firstAnimal) firstAnimal = data[i].animal_id;
        if (data[i].animal_id > lastAnimal) lastAnimal = data[i].animal_id;
    }
    if (lastAnimal > MAX_ANIMALS) {
        cout << "Warning: animal ids above " << MAX_ANIMALS << " are ignored in reports.\n";
        lastAnimal = MAX_ANIMALS;
    }
}

// Rounds to 2 decimal places (for printing positive numbers).
double round2(double x) {
    return (long long)(x * 100 + 0.5) / 100.0;
}

// ---------------------------------------------------------------------------
// Reading input
// ---------------------------------------------------------------------------

// Asks for a whole number until a valid one is typed.
int readInt(const char* prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            return value;
        }
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "  Error: please enter a whole number.\n";
    }
}

// Whole number that must lie between low and high (asks again if it does not).
int readIntInRange(const char* prompt, int low, int high) {
    while (true) {
        int value = readInt(prompt);
        if (value >= low && value <= high) {
            return value;
        }
        cout << "  Error: please enter a value from " << low << " to " << high << ".\n";
    }
}

// Number (decimals allowed) between low and high (asks again if it does not).
double readDoubleInRange(const char* prompt, double low, double high) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            if (value >= low && value <= high) {
                return value;
            }
            cout << "  Error: please enter a value from " << low << " to " << high << ".\n";
        } else {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "  Error: please enter a number.\n";
        }
    }
}

// Reads an animal id. Prints an error and returns false if the id is not in the dataset.
bool readAnimal(int& animal) {
    cout << "Animal id (" << firstAnimal << " to " << lastAnimal << "): ";
    animal = readInt("");
    if (animal < firstAnimal || animal > lastAnimal) {
        cout << "ERROR: animal id " << animal << " does not exist. Valid ids are "
             << firstAnimal << " to " << lastAnimal << ".\n";
        return false;
    }
    return true;
}

// Reads a date (DD, MM, YYYY) and converts it to a day index. Prints an error and returns
// false if the date is not a real date or lies outside the period of the dataset.
bool readDate(const char* label, int& day) {
    cout << label << " (DD MM YYYY, for example 25 01 2023)\n";
    int d = readInt("  Day   : ");
    int m = readInt("  Month : ");
    int y = readInt("  Year  : ");

    if (!isValidDate(d, m, y)) {
        cout << "ERROR: " << d << "-" << m << "-" << y << " is not a valid date.\n";
        return false;
    }
    day = dateToDay(d, m, y);                       // -1 for dates before 01-01-2023
    if (day < firstDay || day > lastDay) {
        cout << "ERROR: " << d << "-" << m << "-" << y << " is outside the dataset period (";
        printDate(firstDay);
        cout << " to ";
        printDate(lastDay);
        cout << ").\n";
        return false;
    }
    return true;
}

// ---------------------------------------------------------------------------
// Printing: every result block is  title + "label : value" lines + closing line
// ---------------------------------------------------------------------------

// Blank line, line of "=", the title, line of "=".
void printTitle(const char* title) {
    cout << "\n" << DOUBLE_LINE << "\n" << title << "\n" << DOUBLE_LINE << "\n";
}

// Prints "  label" padded to a fixed width, then ": ", so that all values line up.
void printLabel(const char* label) {
    int length = 0;
    while (label[length] != '\0') {
        length++;
    }
    cout << "  " << label;
    for (int i = length; i < 24; i++) {
        cout << " ";
    }
    cout << ": ";
}

// Prints "DD-MM-YYYY to DD-MM-YYYY (N days)".
void printPeriod(int fromDay, int toDay) {
    printDate(fromDay);
    cout << " to ";
    printDate(toDay);
    cout << " (" << toDay - fromDay + 1 << " days)";
}

// One line that is shown before every question: what is loaded and selected.
void printStatus(RecordStore* store, Record* data, int dataCount) {
    cout << "\n[Dataset: ";
    if (data != NULL) {
        cout << dataCount << " records";
    } else {
        cout << "not loaded";
    }
    cout << "  |  Structure: ";
    if (store != NULL) {
        cout << store->name() << ", " << store->size() << " records stored";
    } else {
        cout << "none selected";
    }
    cout << "]\n";
}

// The details of one record, one value per line.
void printRecord(Record& r) {
    printLabel("Animal id");     cout << r.animal_id << "\n";
    printLabel("Date");          printDate(r.day_idx); cout << "\n";
    printLabel("Morning milk");  cout << r.morning_L << " L\n";
    printLabel("Evening milk");  cout << r.evening_L << " L\n";
    printLabel("Total milk");    cout << round2(r.total()) << " L\n";
    printLabel("Fat");           cout << r.fat_pct << " %\n";
    printLabel("SNF");           cout << r.snf_pct << " %\n";
    printLabel("Breed");         cout << breedName(r.breed) << "\n";
    printLabel("Lactation number"); cout << r.lactation_no << "\n";
}

// The first rows of the dataset, so the user can see what a record looks like.
void printSamples(Record* data, int count) {
    cout << "Sample records (first 3 rows of the dataset):\n";
    cout << "  Animal\tDate\t\tMorning\tEvening\tTotal\tBreed\n";
    for (int i = 0; i < 3 && i < count; i++) {
        Record r = data[i];
        cout << "  " << r.animal_id << "\t";
        printDate(r.day_idx);
        cout << "\t" << r.morning_L << "\t" << r.evening_L << "\t"
             << round2(r.total()) << "\t" << breedName(r.breed) << "\n";
    }
}

// Explains the dataset and how to type the values of a record.
void printDatasetInfo(Record* data, int recordCount) {
    printTitle("DATASET INFORMATION");
    printLabel("Records loaded");   cout << recordCount << "\n";
    printLabel("Period covered");   printPeriod(firstDay, lastDay); cout << "\n";
    printLabel("Animal ids");       cout << firstAnimal << " to " << lastAnimal << " ("
                                         << lastAnimal - firstAnimal + 1 << " animals)\n";
    printLabel("One record");       cout << "the milk of ONE animal on ONE day\n";
    cout << LINE << "\n";
    printSamples(data, recordCount);
    cout << LINE << "\n";
    cout << "How to type a new record (option 5):\n";
    printLabel("Animal id");        cout << "whole number, " << firstAnimal << " to " << lastAnimal << "\n";
    printLabel("Date");             cout << "day, month, year one by one, inside the period\n";
    printLabel("Morning / Evening"); cout << "milk in litres, 0 to 50\n";
    printLabel("Fat %");            cout << "0 to 10 (usual value 3 to 7)\n";
    printLabel("SNF %");            cout << "0 to 15 (usual value 8 to 9.5)\n";
    printLabel("Breed");            cout << "0 Holstein, 1 Sahiwal, 2 Cholistani, 3 Nili-Ravi\n";
    printLabel("Lactation number"); cout << "1 to 15\n";
    cout << "A record outside the animal ids or the period is rejected.\n";
    cout << "Only one record per animal and day is allowed.\n";
    cout << DOUBLE_LINE << "\n";
}

// Describes the structure the user has just selected.
void printStructureInfo(int choice, RecordStore& store) {
    printTitle("STRUCTURE SELECTED");
    printLabel("Structure");        cout << store.name() << "\n";
    if (choice == 1) {
        printLabel("How it stores data"); cout << "one array, always kept in key order\n";
        printLabel("Strength");     cout << "binary search finds a record very fast\n";
        printLabel("Weakness");     cout << "inserting in the middle moves many records\n";
    } else if (choice == 2) {
        printLabel("How it stores data"); cout << "a chain of nodes, each pointing to the next one\n";
        printLabel("Strength");     cout << "simple; adding the largest key needs no search\n";
        printLabel("Weakness");     cout << "every search starts at the first node (slow)\n";
    } else {
        printLabel("How it stores data"); cout << "a tree: smaller keys go left, larger keys go right\n";
        printLabel("Strength");     cout << "fast on random data, keeps the keys in order\n";
        printLabel("Weakness");     cout << "sorted input makes it a long chain (slow)\n";
    }
    printLabel("Records stored");   cout << store.size() << "  (it is empty)\n";
    printLabel("Next step");        cout << "choose option 3 to fill it with the dataset\n";
    cout << DOUBLE_LINE << "\n";
}

void printStats(RecordStore& s) {
    printTitle("STATISTICS OF THE DATA STRUCTURE");
    printLabel("Structure");        cout << s.name() << "\n";
    printLabel("Records stored");   cout << s.size() << "\n";
    printLabel("Memory used");      cout << round2(s.memoryMB()) << " MB\n";
    printLabel("Key comparisons");  cout << s.comparisons << "  (since the last build or reset)\n";
    s.printExtra();
    cout << DOUBLE_LINE << "\n";
}

void printMenu() {
    printTitle("DAIRY HERD MILK YIELD MANAGER  -  MENU");
    cout << " SETUP\n";
    cout << "   1. Load dataset from CSV\n";
    cout << "   2. Select data structure (Sorted Array / Linked List / BST)\n";
    cout << "   3. Build the structure from the loaded data\n";
    cout << "   4. Dataset information and input guide\n";
    cout << " OPERATIONS\n";
    cout << "   5. Add a record\n";
    cout << "   6. Look up a record (animal, date)\n";
    cout << "   7. Animal history (animal, date range)\n";
    cout << "   8. Farm report (date range)\n";
    cout << "   9. Top-K producers (date range)\n";
    cout << "  10. Delete a record\n";
    cout << " ANALYSIS\n";
    cout << "  11. Statistics of the selected structure\n";
    cout << "  12. Quick comparison of all three structures\n";
    cout << "  14. Benchmark the selected structure (saves a CSV file)\n";
    cout << " OTHER\n";
    cout << "  13. Show this menu again\n";
    cout << "   0. Exit\n";
    cout << LINE << "\n";
    cout << "Usual order: 1 (load) -> 2 (select) -> 3 (build) -> 5 to 10\n";
    cout << DOUBLE_LINE << "\n";
}
