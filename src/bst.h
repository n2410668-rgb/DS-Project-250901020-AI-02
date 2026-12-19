/**
 * @file bst.h
 * @brief Data structure 3: binary search tree (BST), without balancing.
 *
 * Every node holds one record. For every node, all keys in its left subtree are smaller
 * and all keys in its right subtree are larger.
 *
 * The shape of the tree depends on the order of insertion:
 *   random order      -> height about log n (fast)
 *   increasing order  -> every node is added to the right, the tree becomes a linked list
 *                        of height n (slow)
 *
 * Complexity (h = height of the tree, k = records inside a range):
 *   find / insert / remove   O(h)       O(log n) on average, O(n) worst case
 *   rangeQuery               O(h + k)
 *   space                    O(n)
 *
 * Note: remove(), rangeQuery() and the destructor use recursion. A very deep tree would
 * overflow the call stack, so the driver builds a BST from sorted data only up to 5000
 * records.
 */
#pragma once
#include <iostream>
#include "record.h"
#include "record_store.h"
using namespace std;

struct BSTNode {
    Record rec;
    BSTNode* left;
    BSTNode* right;
};

class BST : public RecordStore {
private:
    BSTNode* root;      // Top node of the tree (NULL when empty)
    int count;          // Records stored
    int maxDepth;       // Deepest level reached by an insert (root = level 1)

    // Deletes a whole subtree (children first, then the node itself).
    void freeTree(BSTNode* node) {
        if (node == NULL) {
            return;
        }
        freeTree(node->left);
        freeTree(node->right);
        delete node;
    }

    /**
     * Removes 'key' from the subtree starting at 'node' and returns the new top of that
     * subtree (the caller stores it back in its link).
     *   - no left child   : the right child takes its place
     *   - no right child  : the left child takes its place
     *   - two children    : copy the smallest record of the right subtree (the successor)
     *                       into this node, then remove that successor from the right subtree
     */
    BSTNode* removeNode(BSTNode* node, long long key, bool& removed) {
        if (node == NULL) {
            return NULL;                        // key not found
        }
        comparisons++;
        long long nodeKey = keyOf(node->rec);

        if (key < nodeKey) {
            node->left = removeNode(node->left, key, removed);
        } else if (key > nodeKey) {
            node->right = removeNode(node->right, key, removed);
        } else {
            removed = true;
            if (node->left == NULL) {
                BSTNode* rightChild = node->right;
                delete node;
                return rightChild;
            }
            if (node->right == NULL) {
                BSTNode* leftChild = node->left;
                delete node;
                return leftChild;
            }
            BSTNode* successor = node->right;
            while (successor->left != NULL) {
                successor = successor->left;
            }
            node->rec = successor->rec;
            node->right = removeNode(node->right, keyOf(successor->rec), removed);
        }
        return node;
    }

    // In-order walk that only visits the part of the tree that can hold keys in [low, high].
    void rangeHelper(BSTNode* node, long long low, long long high, double& total, int& found) {
        if (node == NULL) {
            return;
        }
        comparisons++;
        long long nodeKey = keyOf(node->rec);

        if (nodeKey > low) {                    // smaller keys exist only in the left subtree
            rangeHelper(node->left, low, high, total, found);
        }
        if (nodeKey >= low && nodeKey <= high) {
            total = total + node->rec.total();
            found++;
        }
        if (nodeKey < high) {                   // larger keys exist only in the right subtree
            rangeHelper(node->right, low, high, total, found);
        }
    }

public:
    BST() {
        root = NULL;
        count = 0;
        maxDepth = 0;
    }

    ~BST() {
        freeTree(root);
    }

    const char* name() { return "BST"; }
    int size() { return count; }
    int depthReached() { return maxDepth; }
    void printExtra() {
        cout << "  Tree height             : " << maxDepth << "  (levels from the top to the deepest record)\n";
    }

    // Walks down from the root (left if smaller, right if larger) and attaches a new leaf.
    bool insert(Record r) {
        long long key = keyOf(r);
        BSTNode* parent = NULL;
        BSTNode* cur = root;
        bool goLeft = false;
        int depth = 1;                          // level of the new node

        while (cur != NULL) {
            comparisons++;
            long long curKey = keyOf(cur->rec);
            if (key == curKey) {
                return false;                   // key already exists
            }
            parent = cur;
            if (key < curKey) {
                goLeft = true;
                cur = cur->left;
            } else {
                goLeft = false;
                cur = cur->right;
            }
            depth++;
        }

        BSTNode* node = new BSTNode;
        node->rec = r;
        node->left = NULL;
        node->right = NULL;

        if (parent == NULL) {
            root = node;                        // the tree was empty
        } else if (goLeft) {
            parent->left = node;
        } else {
            parent->right = node;
        }

        count++;
        if (depth > maxDepth) {
            maxDepth = depth;
        }
        return true;
    }

    bool find(long long key, Record& result) {
        BSTNode* cur = root;
        while (cur != NULL) {
            comparisons++;
            long long curKey = keyOf(cur->rec);
            if (key == curKey) {
                result = cur->rec;
                return true;
            }
            if (key < curKey) {
                cur = cur->left;
            } else {
                cur = cur->right;
            }
        }
        return false;
    }

    bool remove(long long key) {
        bool removed = false;
        root = removeNode(root, key, removed);
        if (removed) {
            count--;
        }
        return removed;
    }

    int rangeQuery(long long low, long long high, double& total) {
        total = 0;
        int found = 0;
        rangeHelper(root, low, high, total, found);
        return found;
    }

    double memoryMB() {
        return (double)count * sizeof(BSTNode) / (1024.0 * 1024.0);
    }
};
