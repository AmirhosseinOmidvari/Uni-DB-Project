#include "Student.h"

std::string Student::toString() const {
    std::ostringstream oss;
    oss << "{_id: " << id
        << ", name: \"" << name
        << "\", gpa: " << gpa << "}";
    return oss.str();
}

std::vector<std::string> Student::tokenizeName() const {
    std::vector<std::string> tokens;
    std::string token;

    for (char c : name) {
        if (std::isalnum(c)) {
            token += std::tolower(c);
        }
        else if (!token.empty()) {
            tokens.push_back(token);
            token.clear();
        }
    }

    if (!token.empty()) {
        tokens.push_back(token);
    }

    return tokens;
}