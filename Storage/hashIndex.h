#pragma once
#include "../Models/student.h"
#include <vector>
#include <list>
#include <functional>
#include <algorithm>

class HashIndex {
private:
    static const int TABLE_SIZE = 10007;
    std::vector<std::list<std::pair<int, Student*>>> buckets;

    size_t hash(int key) const {
        return std::hash<int>{}(key) % TABLE_SIZE;
    }

public:
    HashIndex() : buckets(TABLE_SIZE) {}

    void insert(int key, Student* value) {
        size_t h = hash(key);
        for (auto& p : buckets[h]) {
            if (p.first == key) {
                p.second = value;
                return;
            }
        }
        buckets[h].push_back({ key, value });
    }

    Student* find(int key) const {
        size_t h = hash(key);
        for (const auto& p : buckets[h]) {
            if (p.first == key) return p.second;
        }
        return nullptr;
    }

    void remove(int key) {
        size_t h = hash(key);
        auto& bucket = buckets[h];
        bucket.remove_if([key](const auto& p) {
            return p.first == key;
            });
    }

    void clear() {
        for (auto& bucket : buckets) {
            bucket.clear();
        }
    }

    bool contains(int key) const {
        return find(key) != nullptr;
    }
};