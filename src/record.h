/**
 * @file record.h
 * @brief Record type and key encoding shared by every data structure in the project.
 *
 * One Record corresponds to one line of the dataset: the milk yield of a single
 * animal on a single day.
 */
#pragma once

#include <cstdint>
using namespace std;

/**
 * @brief Daily milk-yield observation for one animal.
 */
struct Record {
    int     animal_id;      ///< Animal identifier (1..150).
    int     day_idx;        ///< Days elapsed since 2023-01-01 (0..1094).
    float   morning_L;      ///< Morning yield in litres.
    float   evening_L;      ///< Evening yield in litres.
    float   fat_pct;        ///< Milk fat percentage.
    float   snf_pct;        ///< Solids-not-fat percentage.
    uint8_t breed;          ///< 0 = Holstein, 1 = Sahiwal, 2 = Cholistani, 3 = Nili-Ravi.
    uint8_t lactation_no;   ///< Lactation number of the animal on this day.

    /// Total yield for the day (morning + evening), in litres.
    float total() const {
        return morning_L + evening_L;
    }
};

/**
 * @brief Encodes (animal_id, day_idx) as a single 64-bit search key.
 *
 * key = animal_id * 10000 + day_idx
 *
 * Because day_idx < 10000, distinct (animal, day) pairs always yield distinct keys.
 * Records are ordered by animal first, then by day, so all days of one animal occupy a
 * contiguous key range. This makes "history of one animal" a true range query.
 * Every data structure compares or hashes this single integer, which keeps the
 * comparison between structures fair.
 *
 * Example: animal 7, day 25 -> 70025.
 */
inline long long makeKey(int animal_id, int day_idx) {
    return (long long)animal_id * 10000 + day_idx;
}

/// Returns the search key of a record.
inline long long keyOf(const Record& r) {
    return makeKey(r.animal_id, r.day_idx);
}
