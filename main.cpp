#include <iostream>
#include <string>
#include "Storage/arrayCollection.h"
#include "Storage/LinkedListCollection.h"
#include "Engine/ExecutionEngine.h"
#include "Parser/QueryParser.h"

int main() {
    int choice;
    std::cout << "Select collection type:\n";
    std::cout << "1. ArrayCollection\n2. LinkedListCollection\n";
    std::cout << "Choice: ";
    std::cin >> choice;
    std::cin.ignore();

    Collection* collection;
    if (choice == 1) {
        collection = new ArrayCollection();
        std::cout << "Using ArrayCollection\n";
    }
    else {
        collection = new LinkedListCollection();
        std::cout << "Using LinkedListCollection\n";
    }

    ExecutionEngine engine(collection);
    QueryParser parser;

    std::cout << "\nUniDB Shell - Type 'exit' to quit\n";
    std::cout << "Supported commands:\n";
    std::cout << "  db.students.insertOne({_id:1, name:\"Ali\", gpa:19.5})\n";
    std::cout << "  db.students.findAll()\n";
    std::cout << "  db.students.findByID(1)\n";
    std::cout << "  db.students.filter(\"name\", \"Ali\")\n";
    std::cout << "  db.students.deleteOne({_id:1})\n";
    std::cout << "  db.students.createIndex(\"name\", \"inverted\")\n";
    std::cout << "  db.students.search(\"name\", \"Ali\")\n";
    std::cout << "  db.beginTransaction()\n";
    std::cout << "  db.batch.start()\n";
    std::cout << "> ";

    std::string line;
    while (std::getline(std::cin, line)) {
        if (line == "exit" || line == "quit") break;
        if (line.empty()) {
            std::cout << "> ";
            continue;
        }

        try {
            Command cmd = parser.parse(line);
            engine.execute(cmd);
        }
        catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << std::endl;
        }

        std::cout << "> ";
    }

    delete collection;
    std::cout << "Goodbye!\n";
    return 0;
}