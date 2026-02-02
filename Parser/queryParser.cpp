#include "QueryParser.h"
#include <sstream>
#include <algorithm>
#include <cctype>
#include <stdexcept>

Command QueryParser::parse(const std::string& query) {
    Command cmd;

    if (query.find("insertOne") != std::string::npos) {
        cmd.type = "insertOne";

        size_t start = query.find('{');
        size_t end = query.find('}', start);
        if (start != std::string::npos && end != std::string::npos) {
            std::string json = query.substr(start, end - start + 1);

            size_t idPos = json.find("_id:");
            if (idPos != std::string::npos) {
                size_t idStart = json.find_first_of("0123456789", idPos);
                size_t idEnd = json.find_first_not_of("0123456789", idStart);
                cmd.student.id = std::stoi(json.substr(idStart, idEnd - idStart));
            }

            size_t namePos = json.find("name:");
            if (namePos != std::string::npos) {
                size_t quote1 = json.find('"', namePos);
                size_t quote2 = json.find('"', quote1 + 1);
                if (quote1 != std::string::npos && quote2 != std::string::npos) {
                    cmd.student.name = json.substr(quote1 + 1, quote2 - quote1 - 1);
                }
            }

            size_t gpaPos = json.find("gpa:");
            if (gpaPos != std::string::npos) {
                size_t gpaStart = json.find_first_of("0123456789.", gpaPos);
                size_t gpaEnd = json.find_first_not_of("0123456789.", gpaStart);
                cmd.student.gpa = std::stod(json.substr(gpaStart, gpaEnd - gpaStart));
            }
        }
    }
    else if (query.find("findAll") != std::string::npos) {
        cmd.type = "findAll";
    }
    else if (query.find("findByID") != std::string::npos) {
        cmd.type = "findByID";

        size_t start = query.find('(');
        size_t end = query.find(')', start);
        if (start != std::string::npos && end != std::string::npos) {
            std::string idStr = query.substr(start + 1, end - start - 1);
            cmd.intParam = std::stoi(idStr);
        }
    }
    else if (query.find("deleteOne") != std::string::npos) {
        cmd.type = "deleteOne";

        size_t start = query.find('{');
        size_t end = query.find('}', start);
        if (start != std::string::npos && end != std::string::npos) {
            std::string json = query.substr(start, end - start + 1);

            size_t idPos = json.find("_id:");
            if (idPos != std::string::npos) {
                size_t idStart = json.find_first_of("0123456789", idPos);
                size_t idEnd = json.find_first_not_of("0123456789", idStart);
                cmd.intParam = std::stoi(json.substr(idStart, idEnd - idStart));
            }
        }
    }
    else if (query.find("filter") != std::string::npos) {
        cmd.type = "filter";

        size_t start = query.find('(');
        size_t end = query.find(')', start);
        if (start != std::string::npos && end != std::string::npos) {
            std::string params = query.substr(start + 2, end - start - 3);
            size_t comma = params.find(',');
            if (comma != std::string::npos) {
                cmd.field = params.substr(1, comma - 2);
                cmd.value = params.substr(comma + 3, params.length() - comma - 4);
            }
        }
    }
    else if (query.find("createIndex") != std::string::npos) {
        cmd.type = "createIndex";

        size_t start = query.find('(');
        size_t end = query.find(')', start);
        if (start != std::string::npos && end != std::string::npos) {
            std::string params = query.substr(start + 2, end - start - 3);
            size_t comma = params.find(',');
            if (comma != std::string::npos) {
                cmd.field = params.substr(1, comma - 2);
                cmd.stringParam = params.substr(comma + 3, params.length() - comma - 4);
            }
        }
    }
    else if (query.find("dropIndex") != std::string::npos) {
        cmd.type = "dropIndex";

        size_t start = query.find('(');
        size_t end = query.find(')', start);
        if (start != std::string::npos && end != std::string::npos) {
            cmd.field = query.substr(start + 2, end - start - 3);
        }
    }
    else if (query.find("count") != std::string::npos) {
        cmd.type = "count";
    }
    else if (query.find("sum") != std::string::npos) {
        cmd.type = "sum";

        size_t start = query.find('(');
        size_t end = query.find(')', start);
        if (start != std::string::npos && end != std::string::npos) {
            cmd.field = query.substr(start + 2, end - start - 3);
        }
    }
    else if (query.find("average") != std::string::npos) {
        cmd.type = "average";

        size_t start = query.find('(');
        size_t end = query.find(')', start);
        if (start != std::string::npos && end != std::string::npos) {
            cmd.field = query.substr(start + 2, end - start - 3);
        }
    }
    else if (query.find("search") != std::string::npos) {
        cmd.type = "search";

        size_t start = query.find('(');
        size_t end = query.find(')', start);
        if (start != std::string::npos && end != std::string::npos) {
            std::string params = query.substr(start + 2, end - start - 3);
            size_t comma = params.find(',');
            if (comma != std::string::npos) {
                cmd.field = params.substr(1, comma - 2);
                cmd.value = params.substr(comma + 3, params.length() - comma - 4);
            }
        }
    }
    else if (query.find("beginTransaction") != std::string::npos) {
        cmd.type = "beginTransaction";
    }
    else if (query.find("commit") != std::string::npos) {
        cmd.type = "commit";
    }
    else if (query.find("rollback") != std::string::npos) {
        cmd.type = "rollback";
    }
    else if (query.find("batch.start") != std::string::npos) {
        cmd.type = "batch.start";
    }
    else if (query.find("batch.execute") != std::string::npos) {
        cmd.type = "batch.execute";
    }
    else if (query.find("import") != std::string::npos) {
        cmd.type = "import";

        size_t start = query.find('(');
        size_t end = query.find(')', start);
        if (start != std::string::npos && end != std::string::npos) {
            cmd.stringParam = query.substr(start + 2, end - start - 3);
        }
    }
    else {
        throw std::runtime_error("Unknown command: " + query);
    }

    return cmd;
}