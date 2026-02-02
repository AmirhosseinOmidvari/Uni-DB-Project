#pragma once
#include "../Models/student.h"
#include <string>
#include <unordered_map>
#include <vector>
#include <algorithm>
#include <cctype>

class InvertedIndex {
private:
    std::unordered_map<std::string, std::vector<Student*>> index;

public:
    void insert(const std::string& text, Student* student) {
        std::string token;
        for (char c : text) {
            if (std::isalnum(c)) {
                token += std::tolower(c);
            }
            else if (!token.empty()) {
                index[token].push_back(student);
                token.clear();
            }
        }

        if (!token.empty()) {
            index[token].push_back(student);
        }
    }

    std::vector<Student*> search(const std::string& query) const {
        std::vector<Student*> results;
        std::string token;

        for (char c : query) {
            if (std::isalnum(c)) {
                token += std::tolower(c);
            }
            else if (!token.empty()) {
                auto it = index.find(token);
                if (it != index.end()) {
                    for (Student* student : it->second) {
                        if (std::find(results.begin(), results.end(), student) == results.end()) {
                            results.push_back(student);
                        }
                    }
                }
                token.clear();
            }
        }

        if (!token.empty()) {
            auto it = index.find(token);
            if (it != index.end()) {
                for (Student* student : it->second) {
                    if (std::find(results.begin(), results.end(), student) == results.end()) {
                        results.push_back(student);
                    }
                }
            }
        }

        return results;
    }

    void clear() {
        index.clear();
    }
};