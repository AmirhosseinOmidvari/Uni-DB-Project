#pragma once
#include <string>
#include <vector>
#include <sstream>
#include <cctype>
#include <algorithm>

struct Student {
    int id;
    std::string name;
    double gpa;

    Student(int i = 0, const std::string& n = "", double g = 0.0)
        : id(i), name(n), gpa(g) {
    }

    std::string toString() const;

    bool operator==(const Student& other) const {
        return id == other.id;
    }

    std::vector<std::string> tokenizeName() const;
};