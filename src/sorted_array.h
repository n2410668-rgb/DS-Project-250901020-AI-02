/**
 * @file sorted_array.h
 * @brief Data structure 1: array kept sorted by key.
 *
 * The records are always stored in increasing key order, so binary search can be used.
 *
 * Complexity (n = records, k = records inside a range):
 *   find        O(log n)        binary search
 *   insert      O(n)            the records after the position must be shifted
 *                               (no shifting if keys arrive in increasing order)
 *   remove      O(n)            the records after the position must be shifted back
 *   rangeQuery  O(log n + k)    binary search for the start, then read forward
 *   space       O(n)
 */
#pragma once
#include <iostream>
#include "record.h"
#include "record_store.h"
using namespace std;

class SortedArray : public RecordStore {
private:
    Record* data;       // The array
    int count;          // Records stored
    int capacity;       // Size of the array

    // The array is full: make a new one of double size and copy the records over.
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
     * Binary search. Returns the first position whose key is >= target
     * (or 'count' if all keys are smaller). Every other operation uses this function.
     *
     * Example: keys [10, 20, 30, 40, 50], target 30:
     *   left=0 right=5 mid=2 -> key 30 is not < 30 -> right=2
     *   left=0 right=2 mid=1 -> key 20 < 30        -> left=2
     *   left=2 right=2 -> stop, position 2.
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
    long long shifts;   // Number of records moved by insert and remove

    SortedArray() {
        capacity = 16;
        data = new Record[capacity];
        count = 0;
        shifts = 0;
    }

    ~SortedArray() {
        delete[] data;
    }

    const char* name() { return "Sorted Array"; }
    int size() { return count; }
    void printExtra() {
        cout << "  Record shifts           : " << shifts << "  (records moved to make room for inserts)\n";
    }

    // Finds the position, moves the later records one place to the right, stores the record.
    bool insert(Record r) {
        long long key = keyOf(r);
        int pos = lowerBound(key);

        if (pos < count && keyOf(data[pos]) == key) {
            return false;                       // key already exists
        }
        if (count == capacity) {
            grow();
        }
        for (int i = count; i > pos; i--) {     // shift to the right, last record first
            data[i] = data[i - 1];
            shifts++;
        }
        data[pos] = r;
        count++;
        return true;
    }

    bool find(long long key, Record& result) {
        int pos = lowerBound(key);
        if (pos < count && keyOf(data[pos]) == key) {
            result = data[pos];
            return true;
        }
        return false;
    }

    // Finds the position and moves the later records one place to the left.
    bool remove(long long key) {
        int pos = lowerBound(key);
        if (pos >= count || keyOf(data[pos]) != key) {
            return false;                       // key does not exist
        }
        for (int i = pos; i < count - 1; i++) {
            data[i] = data[i + 1];
            shifts++;
        }
        count--;
        return true;
    }

    // Binary search finds the first record of the range, then the records are read forward.
    int rangeQuery(long long low, long long high, double& total) {
        total = 0;
        int found = 0;
        int i = lowerBound(low);
        while (i < count && keyOf(data[i]) <= high) {
            total = total + data[i].total();
            found++;
            i++;
        }
        return found;
    }

    double memoryMB() {
        return (double)capacity * sizeof(Record) / (1024.0 * 1024.0);
    }

    // Used by the tests: checks that the keys are still in increasing order.
    bool isSorted() {
        for (int i = 1; i < count; i++) {
            if (keyOf(data[i - 1]) >= keyOf(data[i])) {
                return false;
            }
        }
        return true;
    }
};
