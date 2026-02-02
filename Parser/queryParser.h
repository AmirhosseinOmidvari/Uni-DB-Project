#pragma once
#include <string>
#include <vector>
#include "../Engine/Command.h"

class QueryParser {
public:
    Command parse(const std::string& query);
};