/**
 * @file csv_loader.h
 * @brief Reads the dataset CSV file into memory.
 *
 * Expected column order (first line is a header and is skipped):
 *   animal_id, date, day_idx, morning_L, evening_L, fat_pct, snf_pct, breed, lactation_no
 *
 * The standard containers used here serve only for file parsing; they are not part of
 * the data structures under comparison.
 */
#pragma once

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "record.h"
using namespace std;

/// Maps a breed name to its numeric code (see Record::breed).
inline uint8_t breedCode(const string& b) {
    if (b == "Holstein")   return 0;
    if (b == "Sahiwal")    return 1;
    if (b == "Cholistani") return 2;
    return 3;                                   // Nili-Ravi
}

/**
 * @brief Loads records from a CSV file.
 *
 * @param path  Path to the CSV file.
 * @param out   Receives the parsed records (appended).
 * @param maxN  Maximum number of records to load; 0 loads the whole file.
 *              Used by the benchmark to build inputs of size N = 10k, 25k, 50k, ...
 * @return true if the file was opened, false otherwise.
 */
inline bool loadCSV(const string& path, vector<Record>& out, size_t maxN = 0) {
    ifstream in(path);
    if (!in) {
        cerr << "Cannot open file: " << path << "\n";
        return false;
    }

    string line;
    getline(in, line);                          // skip the header line

    while (getline(in, line)) {
        if (maxN != 0 && out.size() >= maxN) {
            break;
        }

        // Split the line into 9 comma-separated fields.
        stringstream ss(line);
        string f[9];
        for (int i = 0; i < 9; i++) {
            getline(ss, f[i], ',');
        }

        // Field 1 (calendar date) is informational only; day_idx (field 2) is used instead.
        Record r;
        r.animal_id    = stoi(f[0]);
        r.day_idx      = stoi(f[2]);
        r.morning_L    = stof(f[3]);
        r.evening_L    = stof(f[4]);
        r.fat_pct      = stof(f[5]);
        r.snf_pct      = stof(f[6]);
        r.breed        = breedCode(f[7]);
        r.lactation_no = (uint8_t)stoi(f[8]);

        out.push_back(r);
    }
    return true;
}
