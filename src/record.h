/**
 * @file record.h
 * @brief The Record type and the search key shared by all data structures.
 *
 * One Record is one line of the dataset: the milk yield of one animal on one day.
 */
#pragma once
#include <cstdlib>          // NULL, rand()
using namespace std;

struct Record {
    int   animal_id;        // Animal number (1..150)
    int   day_idx;          // Days since 2023-01-01 (0..1094)
    float morning_L;        // Morning milk in litres
    float evening_L;        // Evening milk in litres
    float fat_pct;          // Fat percentage
    float snf_pct;          // Solids-not-fat percentage
    int   breed;            // 0 = Holstein, 1 = Sahiwal, 2 = Cholistani, 3 = Nili-Ravi
    int   lactation_no;     // Lactation number

    // Total milk of the day.
    float total() {
        return morning_L + evening_L;
    }
};

/**
 * Combines (animal_id, day_idx) into one number, so that every data structure
 * only has to compare a single integer.
 *
 *     key = animal_id * 10000 + day_idx          e.g. animal 7, day 25 -> 70025
 *
 * day_idx is always below 10000, so two different (animal, day) pairs never give the
 * same key. All days of one animal have consecutive keys, which makes
 * "history of one animal" a range query.
 */
long long makeKey(int animal_id, int day_idx) {
    return (long long)animal_id * 10000 + day_idx;
}

// Key of a given record.
long long keyOf(Record& r) {
    return makeKey(r.animal_id, r.day_idx);
}

// Name of a breed code (see Record::breed).
const char* breedName(int breed) {
    if (breed == 0) return "Holstein";
    if (breed == 1) return "Sahiwal";
    if (breed == 2) return "Cholistani";
    return "Nili-Ravi";
}
