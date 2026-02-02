#pragma once
#include <string>
#include "../Models/student.h"

struct Command {
    std::string type;
    Student student;
    int intParam;
    std::string field;
    std::string value;
    std::string stringParam;

    Command(const std::string& t = "") : type(t), intParam(0) {}
};