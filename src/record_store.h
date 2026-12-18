/**
 * @file record_store.h
 * @brief Base class that every data structure of the project inherits from.
 *
 * It lists the operations each data structure must provide. The menu and the tests only
 * use this base class, so one piece of code works for all three structures.
 * Every function marked "= 0" is written separately by each data structure.
 */
#pragma once
#include <iostream>
#include "record.h"
using namespace std;

class RecordStore {
public:
    long long comparisons;      // Number of key comparisons done so far

    RecordStore() {
        comparisons = 0;
    }

    // Virtual, so that "delete" on a base pointer also runs the destructor of the real class.
    virtual ~RecordStore() {}

    // Adds a record. Returns false if the key already exists.
    virtual bool insert(Record r) = 0;

    // Searches a key. On success the record is copied into 'result' and true is returned.
    virtual bool find(long long key, Record& result) = 0;

    // Deletes the record with this key. Returns false if it does not exist.
    virtual bool remove(long long key) = 0;

    // Adds up the milk of all records with low <= key <= high.
    // Returns how many records were in the range; the sum is stored in 'total'.
    virtual int rangeQuery(long long low, long long high, double& total) = 0;

    virtual int size() = 0;                 // Number of records stored
    virtual double memoryMB() = 0;          // Memory used, in megabytes
    virtual const char* name() = 0;         // Name of the data structure
    virtual void printExtra() = 0;          // Prints the structure's own counters
};
