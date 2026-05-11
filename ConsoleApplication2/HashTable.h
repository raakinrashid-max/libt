#ifndef HASHTABLE_H
#define HASHTABLE_H

#include "Book.h"
#include <vector>
using namespace std;

struct HashNode {
    long long key;
    int bookIndex;
    bool occupied;
    bool deleted;

    HashNode();
};

class HashTable {
private:
    vector<HashNode> table;
    int capacity;
    int count;

    int hashFunction(long long key) const;
    void rehash();

public:
    HashTable(int size = 101);

    // Average Time: O(1), Worst Case: O(n) if many collisions happen.
    // Space: O(n), because the table stores keys and indexes.
    void insert(long long key, int bookIndex);
    int search(long long key) const;
    void remove(long long key);
    void clear();
};

#endif
