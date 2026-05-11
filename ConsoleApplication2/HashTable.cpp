#include "HashTable.h"
using namespace std;

HashNode::HashNode() {
    key = 0;
    bookIndex = -1;
    occupied = false;
    deleted = false;
}

HashTable::HashTable(int size) {
    capacity = size;
    count = 0;
    table.resize(capacity);
}

int HashTable::hashFunction(long long key) const {
    return (int)(key % capacity);
}

void HashTable::rehash() {
    vector<HashNode> oldTable = table;
    capacity = capacity * 2 + 1;
    table.clear();
    table.resize(capacity);
    count = 0;

    for (int i = 0; i < (int)oldTable.size(); i++) {
        if (oldTable[i].occupied && !oldTable[i].deleted) {
            insert(oldTable[i].key, oldTable[i].bookIndex);
        }
    }
}

void HashTable::insert(long long key, int bookIndex) {
    if ((double)count / capacity > 0.70) {
        rehash();
    }

    int index = hashFunction(key);
    int start = index;

    while (table[index].occupied && !table[index].deleted && table[index].key != key) {
        index = (index + 1) % capacity;
        if (index == start) return;
    }

    if (!table[index].occupied || table[index].deleted) {
        count++;
    }

    table[index].key = key;
    table[index].bookIndex = bookIndex;
    table[index].occupied = true;
    table[index].deleted = false;
}

int HashTable::search(long long key) const {
    int index = hashFunction(key);
    int start = index;

    while (table[index].occupied) {
        if (!table[index].deleted && table[index].key == key) {
            return table[index].bookIndex;
        }
        index = (index + 1) % capacity;
        if (index == start) break;
    }
    return -1;
}

void HashTable::remove(long long key) {
    int index = hashFunction(key);
    int start = index;

    while (table[index].occupied) {
        if (!table[index].deleted && table[index].key == key) {
            table[index].deleted = true;
            return;
        }
        index = (index + 1) % capacity;
        if (index == start) break;
    }
}

void HashTable::clear() {
    table.clear();
    table.resize(capacity);
    count = 0;
}
