/**
 * @file linked_list.h
 * @brief Data structure 2: sorted singly linked list.
 *
 * Every node holds one record and a pointer to the next node. The nodes are kept in
 * increasing key order. A pointer to the last node (tail) is also kept, so a record
 * whose key is larger than all existing keys can be added at the end without searching.
 *
 * A linked list has no index, so a node can only be reached by walking from the head.
 *
 * Complexity (n = records, k = records inside a range):
 *   find        O(n)    walk from the head (stops early when a larger key is met)
 *   insert      O(n)    walk to the right position; O(1) if the key is larger than all
 *                       others (added at the tail)
 *   remove      O(n)    walk to the node
 *   rangeQuery  O(n)    always starts at the head
 *   space       O(n)    one pointer per node
 */
#pragma once
#include <iostream>
#include "record.h"
#include "record_store.h"
using namespace std;

struct ListNode {
    Record rec;
    ListNode* next;
};

class LinkedList : public RecordStore {
private:
    ListNode* head;     // First node (smallest key), NULL when empty
    ListNode* tail;     // Last node (largest key), NULL when empty
    int count;          // Records stored

    ListNode* newNode(Record r) {
        ListNode* node = new ListNode;
        node->rec = r;
        node->next = NULL;
        return node;
    }

public:
    long long appends;  // Inserts that were added at the tail without searching

    LinkedList() {
        head = NULL;
        tail = NULL;
        count = 0;
        appends = 0;
    }

    ~LinkedList() {
        ListNode* cur = head;
        while (cur != NULL) {
            ListNode* following = cur->next;
            delete cur;
            cur = following;
        }
    }

    const char* name() { return "Linked List"; }
    int size() { return count; }
    void printExtra() {
        cout << "  Tail appends            : " << appends << "  (records added at the end without searching)\n";
    }

    bool insert(Record r) {
        long long key = keyOf(r);

        // Case 1: the list is empty, or the key is larger than the last key.
        // The new node goes at the end; no search is needed.
        if (tail != NULL) {
            comparisons++;
        }
        if (tail == NULL || key > keyOf(tail->rec)) {
            ListNode* node = newNode(r);
            if (tail == NULL) {
                head = node;
            } else {
                tail->next = node;
            }
            tail = node;
            count++;
            appends++;
            return true;
        }

        // Case 2: walk from the head until the first node whose key is >= the new key.
        // 'prev' is the node before 'cur', so the new node can be linked in between.
        ListNode* prev = NULL;
        ListNode* cur = head;
        while (cur != NULL && keyOf(cur->rec) < key) {
            comparisons++;
            prev = cur;
            cur = cur->next;
        }

        // cur cannot be NULL here, because the key is not larger than the last key.
        comparisons++;
        if (keyOf(cur->rec) == key) {
            return false;                       // key already exists
        }

        ListNode* node = newNode(r);
        node->next = cur;
        if (prev == NULL) {
            head = node;                        // new smallest key
        } else {
            prev->next = node;
        }
        count++;
        return true;
    }

    bool find(long long key, Record& result) {
        ListNode* cur = head;
        while (cur != NULL) {
            comparisons++;
            long long curKey = keyOf(cur->rec);
            if (curKey == key) {
                result = cur->rec;
                return true;
            }
            if (curKey > key) {
                return false;                   // sorted list: the key cannot come later
            }
            cur = cur->next;
        }
        return false;
    }

    bool remove(long long key) {
        ListNode* prev = NULL;
        ListNode* cur = head;
        while (cur != NULL) {
            comparisons++;
            long long curKey = keyOf(cur->rec);
            if (curKey == key) {
                if (prev == NULL) {
                    head = cur->next;           // removing the first node
                } else {
                    prev->next = cur->next;
                }
                if (cur == tail) {
                    tail = prev;                // removing the last node
                }
                delete cur;
                count--;
                return true;
            }
            if (curKey > key) {
                return false;
            }
            prev = cur;
            cur = cur->next;
        }
        return false;
    }

    // Always starts at the head; stops as soon as a key larger than 'high' is reached.
    int rangeQuery(long long low, long long high, double& total) {
        total = 0;
        int found = 0;
        ListNode* cur = head;
        while (cur != NULL) {
            comparisons++;
            long long curKey = keyOf(cur->rec);
            if (curKey > high) {
                break;
            }
            if (curKey >= low) {
                total = total + cur->rec.total();
                found++;
            }
            cur = cur->next;
        }
        return found;
    }

    double memoryMB() {
        return (double)count * sizeof(ListNode) / (1024.0 * 1024.0);
    }
};
