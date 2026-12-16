/**
 * @file sorted_array.h
 * @brief Data structure 1: dynamic array kept sorted by key.
 *
 * Invariant: data[0..count-1] is strictly increasing by key (no duplicates).
 *
 * Complexity (n = number of records, k = records returned by a range query):
 *   find         O(log n)     binary search
 *   insert       O(n)         O(log n) search + shifting of the tail
 *                             (O(log n) when keys arrive in ascending order)
 *   remove       O(n)         O(log n) search + shifting of the tail
 *   rangeQuery   O(log n + k) binary search for the start, then a sequential scan
 *   space        O(n)         contiguous array, capacity doubles when full
 *
 * Implemented from scratch with a raw array; no standard container is used.
 * Instances must not be copied (the object owns its array).
 */
#pragma once

#include <iostream>
#include <string>
#include "record.h"
#include "record_store.h"
using namespace std;

class SortedArray : public RecordStore {

private:
    Record* data;       // Underlying storage.
    int     count;      // Number of records currently stored.
    int     capacity;   // Number of slots allocated.

    /// Doubles the capacity and copies the existing records (amortised O(1) per insert).
    void grow() {
        int newCapacity = capacity * 2;
        Record* newData = new Record[newCapacity];

        for (int i = 0; i < count; i++) {
            newData[i] = data[i];
        }

        delete[] data;
        data = newData;
        capacity = newCapacity;
    }

    /**
     * Binary search. Returns the smallest index i such that key(data[i]) >= target,
     * or count if every stored key is smaller than target.
     * All lookups, insertions and removals are built on this function.
     */
    int lowerBound(long long target) {
        int left = 0;
        int right = count;

        while (left < right) {
            int mid = (left + right) / 2;
            comparisons++;

            if (keyOf(data[mid]) < target) {
                left = mid + 1;
            } else {
                right = mid;
            }
        }
        return left;
    }

public:
    /// Number of element moves performed by insert() and remove().
    long long shifts;

    SortedArray() {
        capacity = 16;
        data = new Record[capacity];
        count = 0;
        shifts = 0;
    }

    ~SortedArray() override {
        delete[] data;
    }

    string name() override { return "Sorted Array"; }
    string extraInfo() override { return "shifts=" + to_string(shifts); }
    int size() override { return count; }

    /**
     * Inserts a record at its sorted position.
     * Steps: locate the position, reject duplicates, grow if full,
     * shift the tail one slot to the right, store the record.
     */
    bool insert(Record r) override {
        long long key = keyOf(r);
        int pos = lowerBound(key);

        if (pos < count && keyOf(data[pos]) == key) {
            return false;                       // duplicate key
        }

        if (count == capacity) {
            grow();
        }

        for (int i = count; i > pos; i--) {
            data[i] = data[i - 1];
            shifts++;
        }

        data[pos] = r;
        count++;
        return true;
    }

    /// Binary-search lookup by key.
    bool find(long long key, Record& result) override {
        int pos = lowerBound(key);

        if (pos < count && keyOf(data[pos]) == key) {
            result = data[pos];
            return true;
        }
        return false;
    }

    /// Removes a record and shifts the tail one slot to the left to close the gap.
    bool remove(long long key) override {
        int pos = lowerBound(key);
        if (pos >= count || keyOf(data[pos]) != key) {
            return false;                       // key not present
        }

        for (int i = pos; i < count - 1; i++) {
            data[i] = data[i + 1];
            shifts++;
        }

        count--;
        return true;
    }

    /**
     * Range query over [low, high] (both inclusive).
     * Binary search finds the first candidate; records are then scanned sequentially
     * until the key exceeds high.
     * Example: 30-day history of animal 7 = rangeQuery(makeKey(7,71), makeKey(7,100), total).
     */
    int rangeQuery(long long low, long long high, double& total) override {
        total = 0.0;
        int found = 0;

        int i = lowerBound(low);
        while (i < count && keyOf(data[i]) <= high) {
            total = total + data[i].total();
            found++;
            i++;
        }
        return found;
    }

    /// Allocated memory in megabytes (capacity, not just the used part).
    double memoryMB() override {
        return (double)capacity * sizeof(Record) / (1024.0 * 1024.0);
    }

    /// Verifies the sortedness invariant (used by the unit tests).
    bool isSorted() {
        for (int i = 1; i < count; i++) {
            if (keyOf(data[i - 1]) >= keyOf(data[i])) {
                return false;
            }
        }
        return true;
    }
};
