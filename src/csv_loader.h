// csv_loader.h
// CSV file ko padh ke vector<Record> mein daalta hai.
// Yahan std::vector / std::string sirf I/O ke liye allowed hain (guidelines ke mutabiq).
#pragma once
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "record.h"

inline uint8_t breedCode(const std::string& b) {
    if (b == "Holstein")   return 0;
    if (b == "Sahiwal")    return 1;
    if (b == "Cholistani") return 2;
    return 3; // Nili-Ravi
}

// maxN = kitne records load karne hain (0 = sab). Benchmark mein N=10k,25k.. ke liye kaam aata hai.
inline bool loadCSV(const std::string& path, std::vector<Record>& out, size_t maxN = 0) {
    std::ifstream in(path);
    if (!in) { std::cerr << "File nahi khuli: " << path << "\n"; return false; }

    std::string line;
    std::getline(in, line);                      // pehli line (header) skip

    while (std::getline(in, line)) {
        if (maxN && out.size() >= maxN) break;
        std::stringstream ss(line);
        std::string f[9];
        for (int i = 0; i < 9; i++) std::getline(ss, f[i], ',');
        // columns: 0 animal_id, 1 date, 2 day_idx, 3 morning, 4 evening,
        //          5 fat, 6 snf, 7 breed, 8 lactation_no
        Record r;
        r.animal_id    = std::stoi(f[0]);
        r.day_idx      = std::stoi(f[2]);
        r.morning_L    = std::stof(f[3]);
        r.evening_L    = std::stof(f[4]);
        r.fat_pct      = std::stof(f[5]);
        r.snf_pct      = std::stof(f[6]);
        r.breed        = breedCode(f[7]);
        r.lactation_no = (uint8_t)std::stoi(f[8]);
        out.push_back(r);
    }
    return true;
}
