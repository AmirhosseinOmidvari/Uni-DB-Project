#include "ExecutionEngine.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <iostream>
#include <functional>

ExecutionEngine::ExecutionEngine(Collection* coll)
    : collection(coll), inBatchMode(false), inTransaction(false) {
}

void ExecutionEngine::processCommandDirectly(const Command& cmd)
{
    
    if (cmd.type == "insert") {
        collection->insertOne(cmd.student);
    }
    else if (cmd.type == "delete") {
        collection->deleteOne(cmd.intParam);
    }
    else if (cmd.type == "find") {
        Student* result = collection->findByID(cmd.intParam);
        if (result) {
            std::cout << result->toString() << std::endl;
        }
        else {
            std::cout << "Student not found." << std::endl;
        }
    }

}

void ExecutionEngine::execute(const Command& cmd) {
    if (inBatchMode && cmd.type != "batch.execute" && cmd.type != "batch.start") {
        batchQueue.enqueue(cmd);
        std::cout << "Command added to batch queue. Total: " << batchQueue.size() << std::endl;
        return;
    }

    if (cmd.type == "insertOne") {
        if (inTransaction) {
            int id = cmd.student.id;
            Student studentCopy = cmd.student;
            transactionUndoStack.push([this, id]() {
                collection->deleteOne(id);
                });
        }

        collection->insertOne(cmd.student);
        std::cout << "Inserted: " << cmd.student.toString() << std::endl;
    }
    else if (cmd.type == "findAll") {
        auto results = collection->findAll();
        std::cout << "Found " << results.size() << " documents:" << std::endl;
        for (const auto& student : results) {
            std::cout << student.toString() << std::endl;
        }
    }
    else if (cmd.type == "findByID") {
        Student* student = collection->findByID(cmd.intParam);
        if (student) {
            std::cout << student->toString() << std::endl;
        }
        else {
            std::cout << "Document not found" << std::endl;
        }
    }
    else if (cmd.type == "filter") {
        auto results = collection->filter(cmd.field, cmd.value);
        std::cout << "Found " << results.size() << " documents:" << std::endl;
        for (const auto& student : results) {
            std::cout << student.toString() << std::endl;
        }
    }
    else if (cmd.type == "deleteOne") {
        Student* studentToDelete = collection->findByID(cmd.intParam);
        if (!studentToDelete) {
            std::cout << "Document not found" << std::endl;
            return;
        }

        if (inTransaction) {
            Student studentCopy = *studentToDelete;
            transactionUndoStack.push([this, studentCopy]() {
                collection->insertOne(studentCopy);
                });
        }

        collection->deleteOne(cmd.intParam);
        std::cout << "Deleted document with id: " << cmd.intParam << std::endl;
    }
    else if (cmd.type == "createIndex") {
        collection->createIndex(cmd.field, cmd.stringParam);
        std::cout << "Index created on field: " << cmd.field
            << " with type: " << cmd.stringParam << std::endl;
    }
    else if (cmd.type == "dropIndex") {
        collection->dropIndex(cmd.field);
        std::cout << "Index dropped on field: " << cmd.field << std::endl;
    }
    else if (cmd.type == "count") {
        std::cout << "Count: " << collection->count() << std::endl;
    }
    else if (cmd.type == "sum") {
        try {
            double sum = collection->sum(cmd.field);
            std::cout << "Sum of " << cmd.field << ": " << sum << std::endl;
        }
        catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << std::endl;
        }
    }
    else if (cmd.type == "average") {
        try {
            double avg = collection->average(cmd.field);
            std::cout << "Average of " << cmd.field << ": " << avg << std::endl;
        }
        catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << std::endl;
        }
    }
    else if (cmd.type == "search") {
        auto results = collection->search(cmd.field, cmd.value);
        std::cout << "Found " << results.size() << " documents:" << std::endl;
        for (const auto& student : results) {
            std::cout << student.toString() << std::endl;
        }
    }
    else if (cmd.type == "import") {
        std::ifstream file(cmd.stringParam);
        if (!file.is_open()) {
            throw std::runtime_error("Cannot open file: " + cmd.stringParam);
        }

        std::string line;
        int imported = 0;

        std::getline(file, line);

        while (std::getline(file, line)) {
            std::stringstream ss(line);
            std::string idStr, name, gpaStr;

            if (std::getline(ss, idStr, ',') &&
                std::getline(ss, name, ',') &&
                std::getline(ss, gpaStr)) {

                try {
                    int id = std::stoi(idStr);
                    double gpa = std::stod(gpaStr);
                    Student student(id, name, gpa);
                    collection->insertOne(student);
                    imported++;

                    if (imported % 1000 == 0) {
                        std::cout << "Imported " << imported << " records..." << std::endl;
                    }
                }
                catch (...) {
                    continue;
                }
            }
        }

        file.close();
        std::cout << "Import completed. Total records: " << imported << std::endl;
    }
    else if (cmd.type == "beginTransaction") {
        beginTransaction();
    }
    else if (cmd.type == "commit") {
        commit();
    }
    else if (cmd.type == "rollback") {
        rollback();
    }
    else if (cmd.type == "batch.start") {
        startBatch();
    }
    else if (cmd.type == "batch.execute") {
        executeBatch();
    }
    else {
        throw std::runtime_error("Unknown command: " + cmd.type);
    }
}

void ExecutionEngine::executeBatch() {
    if (!inBatchMode) {
        std::cout << "Not in batch mode!" << std::endl;
        return;
    }

    if (batchQueue.empty()) {
        std::cout << "Batch queue is empty!" << std::endl;
        inBatchMode = false;
        return;
    }

    // Capture the number of commands that were queued when batch execution started.
    // This prevents an infinite loop if commands executed during the batch
    // enqueue additional commands (re-entrancy).
    int commandsToProcess = batchQueue.size();
    std::cout << "Executing batch with " << commandsToProcess << " commands..." << std::endl;

    // Turn off batch mode so calls to execute() don't re-enqueue commands.
    inBatchMode = false;

    for (int i = 0; i < commandsToProcess; ++i) {
        if (batchQueue.empty()) {
            break;
        }

        Command cmd = batchQueue.front();
        batchQueue.dequeue();

        try {
            
            if (cmd.type == "batch.execute" || cmd.type == "batch.start") {
                std::cout << "Ignoring nested batch control command: " << cmd.type << std::endl;
                continue;
            }

            
            execute(cmd);
        }
        catch (const std::exception& e) {
            std::cout << "Error executing batch command: " << e.what() << std::endl;
        }
    }

    std::cout << "Batch execution completed." << std::endl;
}

void ExecutionEngine::startBatch() {
    inBatchMode = true;
    batchQueue.clear();
    std::cout << "Batch mode started. Commands will be queued." << std::endl;
}

void ExecutionEngine::beginTransaction() {
    if (inTransaction) {
        std::cout << "Transaction already in progress!" << std::endl;
        return;
    }

    inTransaction = true;
    while (!transactionUndoStack.empty()) {
        transactionUndoStack.pop();
    }
    std::cout << "Transaction started" << std::endl;
}

void ExecutionEngine::commit() {
    if (!inTransaction) {
        std::cout << "No transaction to commit!" << std::endl;
        return;
    }

    while (!transactionUndoStack.empty()) {
        transactionUndoStack.pop();
    }

    inTransaction = false;
    std::cout << "Transaction committed" << std::endl;
}

void ExecutionEngine::rollback() {
    if (!inTransaction) {
        std::cout << "No transaction to rollback!" << std::endl;
        return;
    }

    std::cout << "Rolling back transaction..." << std::endl;
    int undoCount = 0;

    while (!transactionUndoStack.empty()) {
        auto undoOp = transactionUndoStack.top();
        transactionUndoStack.pop();
        undoOp();
        undoCount++;
    }

    inTransaction = false;
    std::cout << "Transaction rolled back. Undid " << undoCount << " operations." << std::endl;
}