/**
 * @file record_store.h
 * @brief Abstract interface implemented by every data structure under comparison.
 *
 * The benchmark harness and the command-line driver depend only on this interface, so
 * a structure can be swapped without changing the calling code (runtime polymorphism).
 */
#pragma once

#include <string>
#include "record.h"
using namespace std;

class RecordStore {
public:
    /// Number of key comparisons performed so far (reset by the caller when needed).
    long long comparisons;

    RecordStore() { comparisons = 0; }

    /// Virtual so that deleting through a base pointer runs the derived destructor.
    virtual ~RecordStore() {}

    /// Inserts a record. Returns false if a record with the same key already exists.
    virtual bool insert(Record r) = 0;

    /// Looks up a record by key. On success copies it into @p result and returns true.
    virtual bool find(long long key, Record& result) = 0;

    /// Removes the record with the given key. Returns false if it does not exist.
    virtual bool remove(long long key) = 0;

    /**
     * Sums the daily yield of all records with low <= key <= high.
     * @param total  Receives the summed yield in litres.
     * @return       Number of records in the range.
     */
    virtual int rangeQuery(long long low, long long high, double& total) = 0;

    /// Number of stored records.
    virtual int size() = 0;

    /// Memory held by the structure, in megabytes.
    virtual double memoryMB() = 0;

    /// Human-readable structure name (used in reports and menus).
    virtual string name() = 0;

    /// Structure-specific statistic, e.g. "shifts=...", "collisions=...", "height=...".
    virtual string extraInfo() = 0;
};
