#include "HashTable.hpp"

HashTable::HashTable() {
    buckets_ = new Entry*[kCapacity];
    for (int i = 0; i < kCapacity; ++i) {
        buckets_[i] = nullptr;
    }
}

HashTable::~HashTable() {
    for (int i = 0; i < kCapacity; ++i) {
        Entry* curr = buckets_[i];
        while (curr != nullptr) {
            Entry* next = curr->next;
            delete curr->node;
            delete curr;
            curr = next;
        }
    }
    delete[] buckets_;
    buckets_ = nullptr;
}

int HashTable::hash(int number) const {
    long long h = number;
    h %= kCapacity;
    if (h < 0) {
        h += kCapacity;
    }
    return static_cast<int>(h);
}

void HashTable::insert(Node* node) {
    if (node == nullptr) {
        return;
    }
    int idx = hash(node->number);
    Entry* newEntry = new Entry{node, buckets_[idx]};
    buckets_[idx] = newEntry;
}

Node* HashTable::find(int number) const {
    int idx = hash(number);
    Entry* curr = buckets_[idx];
    while (curr != nullptr) {
        if (curr->node != nullptr && curr->node->number == number) {
            return curr->node;
        }
        curr = curr->next;
    }
    return nullptr;
}