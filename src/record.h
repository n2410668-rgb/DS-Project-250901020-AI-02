// record.h
// Ek din ka ek janwar ka doodh record. Poore project mein yehi struct use hoga.
#pragma once
#include <cstdint>

struct Record {
    int   animal_id;     // 1..150
    int   day_idx;       // 0 = 2023-01-01, 1 = 2023-01-02, ...
    float morning_L;     // subah ka doodh (liter)
    float evening_L;     // shaam ka doodh (liter)
    float fat_pct;
    float snf_pct;
    uint8_t breed;       // 0=Holstein 1=Sahiwal 2=Cholistani 3=Nili-Ravi
    uint8_t lactation_no;

    float total() const { return morning_L + evening_L; }
};

// Key = (animal_id, day_idx) ko ek hi number bana dete hain taake
// teeno structures sirf ek integer compare/hash karein.
// Example: animal 7, day 25  ->  7 * 10000 + 25 = 70025
inline int64_t makeKey(int animal_id, int day_idx) {
    return (int64_t)animal_id * 10000 + day_idx;
}
inline int64_t keyOf(const Record& r) { return makeKey(r.animal_id, r.day_idx); }
