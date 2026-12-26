#ifndef HASH_TABLE_HPP
#define HASH_TABLE_HPP

#include "Node.hpp"

class HashTable {
public:
    HashTable();
    ~HashTable();

    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;

    void insert(Node* node);
    Node* find(int number) const;

private:
    struct Entry {
        Node* node;
        Entry* next;
    };

    static constexpr int kCapacity = 1009;
    Entry** buckets_ = nullptr;

    int hash(int number) const;
};

#endif