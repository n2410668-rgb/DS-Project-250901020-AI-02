// main.cpp  (Day 1 version: sirf loader test)
#include <iostream>
#include <vector>
#include "csv_loader.h"

int main(int argc, char** argv) {
    std::string path = (argc > 1) ? argv[1] : "data/milk_data.csv";
    std::vector<Record> data;
    if (!loadCSV(path, data)) return 1;

    std::cout << "Loaded " << data.size() << " records\n";
    for (int i = 0; i < 5 && i < (int)data.size(); i++) {
        const Record& r = data[i];
        std::cout << "animal=" << r.animal_id << " day=" << r.day_idx
                  << " total=" << r.total() << "L key=" << keyOf(r) << "\n";
    }
    return 0;
}
