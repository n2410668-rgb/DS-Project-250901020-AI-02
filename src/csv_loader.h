/**
 * @file csv_loader.h
 * @brief Reads the dataset file into an array of Records.
 *
 * File format (first line is a header and is skipped):
 *   animal_id,day_idx,morning_L,evening_L,fat_pct,snf_pct,breed,lactation_no
 *   1,0,10.54,8.62,3.76,8.48,0,1
 */
#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include "record.h"
using namespace std;

/**
 * Loads the records of the file into a new array.
 *
 * @param path   Path of the CSV file.
 * @param count  Receives the number of records loaded.
 * @param maxN   Maximum number of records to load (0 = the whole file).
 * @return       The array (release it with delete[]), or NULL if the file cannot be opened.
 */
Record* loadCSV(const char* path, int& count, int maxN) {
    count = 0;
    ifstream file(path);
    if (!file) {
        cout << "Cannot open file: " << path << "\n";
        return NULL;
    }

    // Pass 1: count the data lines so the array can be allocated at the right size.
    string line;
    getline(file, line);                        // skip the header line
    int lines = 0;
    while (getline(file, line)) {
        lines++;
    }
    if (maxN > 0 && lines > maxN) {
        lines = maxN;
    }
    Record* data = new Record[lines];

    // Pass 2: go back to the start and read the numbers. The commas are read into 'comma'.
    file.clear();
    file.seekg(0);
    getline(file, line);                        // skip the header line again
    char comma;
    while (count < lines &&
           file >> data[count].animal_id >> comma
                >> data[count].day_idx >> comma
                >> data[count].morning_L >> comma
                >> data[count].evening_L >> comma
                >> data[count].fat_pct >> comma
                >> data[count].snf_pct >> comma
                >> data[count].breed >> comma
                >> data[count].lactation_no) {
        count++;
    }

    file.close();
    return data;
}
