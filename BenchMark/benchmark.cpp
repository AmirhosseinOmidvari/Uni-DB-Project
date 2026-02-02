#include "Benchmark.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <cmath>
#include "../Storage/ArrayCollection.h"

Benchmark::Benchmark(Collection* coll) : collection(coll) {}

double Benchmark::measureInsert(int numRecords) {
    auto start = std::chrono::high_resolution_clock::now();

    for (int i = 0; i < numRecords; i++) {
        Student student(i, "Student" + std::to_string(i), 10.0 + (i % 10));
        try {
            collection->insertOne(student);
        }
        catch (...) {
            // ممکن است ID تکراری باشد
        }
    }

    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> duration = end - start;
    return duration.count();
}

double Benchmark::measureFindByID(int numSearches) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, collection->count() - 1);

    auto start = std::chrono::high_resolution_clock::now();

    for (int i = 0; i < numSearches; i++) {
        int randomID = dist(gen);
        collection->findByID(randomID);
    }

    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> duration = end - start;
    return duration.count();
}

double Benchmark::measureFilter(int numSearches) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, 9);

    auto start = std::chrono::high_resolution_clock::now();

    for (int i = 0; i < numSearches; i++) {
        int randomGPA = 10 + dist(gen);
        collection->filter("gpa", std::to_string(randomGPA));
    }

    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> duration = end - start;
    return duration.count();
}

double Benchmark::measureDeleteFromBeginning(int numDeletes) {
    auto start = std::chrono::high_resolution_clock::now();

    for (int i = 0; i < numDeletes; i++) {
        try {
            collection->deleteOne(i);
        }
        catch (...) {
            continue;
        }
    }

    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> duration = end - start;
    return duration.count();
}

double Benchmark::measureDeleteFromEnd(int numDeletes) {
    int count = collection->count();
    auto start = std::chrono::high_resolution_clock::now();

    for (int i = 0; i < numDeletes; i++) {
        try {
            collection->deleteOne(count - i - 1);
        }
        catch (...) {
            continue;
        }
    }

    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> duration = end - start;
    return duration.count();
}

double Benchmark::measureSearch(int numSearches) {
    auto start = std::chrono::high_resolution_clock::now();

    for (int i = 0; i < numSearches; i++) {
        collection->search("name", "Student");
    }

    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> duration = end - start;
    return duration.count();
}

void Benchmark::runAllTests(int numRecords, int numOperations) {
    std::cout << "\n" << std::string(60, '=') << "\n";
    std::cout << "         UniDB Benchmark Tests\n";
    std::cout << std::string(60, '=') << "\n";

    std::cout << "\nTest Parameters:\n";
    std::cout << "Number of records: " << numRecords << "\n";
    std::cout << "Number of operations: " << numOperations << "\n";

    std::cout << "\n" << std::string(60, '-') << "\n";
    std::cout << "1. Insert Test (" << numRecords << " records)\n";
    std::cout << std::string(60, '-') << "\n";
    double insertTime = measureInsert(numRecords);
    std::cout << "Time: " << std::fixed << std::setprecision(4) << insertTime << " seconds\n";
    std::cout << "Average per insert: " << (insertTime / numRecords * 1000) << " ms\n";

    std::cout << "\n" << std::string(60, '-') << "\n";
    std::cout << "2. Find By ID Test (" << numOperations << " searches)\n";
    std::cout << std::string(60, '-') << "\n";
    double findTime = measureFindByID(numOperations);
    std::cout << "Time: " << findTime << " seconds\n";
    std::cout << "Average per search: " << (findTime / numOperations * 1000) << " ms\n";

    std::cout << "\n" << std::string(60, '-') << "\n";
    std::cout << "3. Filter Test (" << numOperations << " searches)\n";
    std::cout << std::string(60, '-') << "\n";
    double filterTime = measureFilter(numOperations);
    std::cout << "Time: " << filterTime << " seconds\n";
    std::cout << "Average per filter: " << (filterTime / numOperations * 1000) << " ms\n";

    std::cout << "\n" << std::string(60, '-') << "\n";
    std::cout << "4. Delete from Beginning (" << numOperations << " deletes)\n";
    std::cout << std::string(60, '-') << "\n";
    double deleteBeginTime = measureDeleteFromBeginning(numOperations);
    std::cout << "Time: " << deleteBeginTime << " seconds\n";
    std::cout << "Average per delete: " << (deleteBeginTime / numOperations * 1000) << " ms\n";

    std::cout << "\n" << std::string(60, '-') << "\n";
    std::cout << "5. Delete from End (" << numOperations << " deletes)\n";
    std::cout << std::string(60, '-') << "\n";
    double deleteEndTime = measureDeleteFromEnd(numOperations);
    std::cout << "Time: " << deleteEndTime << " seconds\n";
    std::cout << "Average per delete: " << (deleteEndTime / numOperations * 1000) << " ms\n";

    std::cout << "\n" << std::string(60, '-') << "\n";
    std::cout << "6. Search Test (" << numOperations << " searches)\n";
    std::cout << std::string(60, '-') << "\n";
    double searchTime = measureSearch(numOperations);
    std::cout << "Time: " << searchTime << " seconds\n";
    std::cout << "Average per search: " << (searchTime / numOperations * 1000) << " ms\n";

    std::cout << "\n" << std::string(60, '=') << "\n";
    std::cout << "         Summary\n";
    std::cout << std::string(60, '=') << "\n";

    std::cout << "\nTotal Time: " << std::fixed << std::setprecision(4)
        << (insertTime + findTime + filterTime + deleteBeginTime + deleteEndTime + searchTime)
        << " seconds\n";
}

void Benchmark::generateReport(const std::string& filename) {
    std::ofstream file(filename);

    if (!file.is_open()) {
        std::cerr << "Cannot open file: " << filename << std::endl;
        return;
    }

    file << "UniDB Benchmark Report\n";
    file << "=====================\n\n";

    file << "Date: " << __DATE__ << " " << __TIME__ << "\n";
    file << "Collection Type: " << (dynamic_cast<ArrayCollection*>(collection) != nullptr ? "ArrayCollection" : "LinkedListCollection") << "\n\n";

    int numRecords = 50000;
    int numOperations = 500;

    file << "Test Configuration:\n";
    file << "-------------------\n";
    file << "Number of records: " << numRecords << "\n";
    file << "Number of operations: " << numOperations << "\n\n";

    file << "Test Results:\n";
    file << "-------------\n";

    double insertTime = measureInsert(numRecords);
    file << "1. Insert " << numRecords << " records:\n";
    file << "   Total time: " << std::fixed << std::setprecision(4) << insertTime << " s\n";
    file << "   Average per insert: " << (insertTime / numRecords * 1000) << " ms\n\n";

    double findTime = measureFindByID(numOperations);
    file << "2. Find By ID " << numOperations << " times:\n";
    file << "   Total time: " << findTime << " s\n";
    file << "   Average per search: " << (findTime / numOperations * 1000) << " ms\n\n";

    double filterTime = measureFilter(numOperations);
    file << "3. Filter " << numOperations << " times:\n";
    file << "   Total time: " << filterTime << " s\n";
    file << "   Average per filter: " << (filterTime / numOperations * 1000) << " ms\n\n";

    double deleteBeginTime = measureDeleteFromBeginning(numOperations);
    file << "4. Delete from beginning " << numOperations << " times:\n";
    file << "   Total time: " << deleteBeginTime << " s\n";
    file << "   Average per delete: " << (deleteBeginTime / numOperations * 1000) << " ms\n\n";

    double deleteEndTime = measureDeleteFromEnd(numOperations);
    file << "5. Delete from end " << numOperations << " times:\n";
    file << "   Total time: " << deleteEndTime << " s\n";
    file << "   Average per delete: " << (deleteEndTime / numOperations * 1000) << " ms\n\n";

    double searchTime = measureSearch(numOperations);
    file << "6. Search " << numOperations << " times:\n";
    file << "   Total time: " << searchTime << " s\n";
    file << "   Average per search: " << (searchTime / numOperations * 1000) << " ms\n\n";

    file << "Summary:\n";
    file << "--------\n";
    file << "Total execution time: "
        << (insertTime + findTime + filterTime + deleteBeginTime + deleteEndTime + searchTime)
        << " s\n";

    file << "\nBig O Complexity Analysis:\n";
    file << "--------------------------\n";
    file << "Operation          | Expected Complexity | Notes\n";
    file << "-------------------|---------------------|------------------------\n";
    file << "insertOne (end)    | O(1) average        | Array may need resize\n";
    file << "insertOne (begin)  | O(n) / O(1)         | Array: O(n), List: O(1)\n";
    file << "deleteOne (begin)  | O(n) / O(1)         | Array: O(n), List: O(1)\n";
    file << "deleteOne (end)    | O(1)                | Both O(1)\n";
    file << "findById (no idx)  | O(n)                | Linear search\n";
    file << "findById (hash)    | O(1)                | Hash index\n";
    file << "filter (no idx)    | O(n)                | Linear search\n";
    file << "filter (BST)       | O(log n)            | Binary search tree\n";
    file << "filter (AVL)       | O(log n)            | Balanced tree\n";
    file << "search (inverted)  | O(k)                | k: number of results\n";

    file.close();
    std::cout << "Report generated: " << filename << std::endl;
}

void Benchmark::printResults() {
    int numRecords = 10000;
    int numOperations = 100;

    std::cout << "\nQuick Benchmark Results:\n";
    std::cout << std::string(40, '-') << "\n";

    std::cout << std::left << std::setw(25) << "Operation"
        << std::setw(15) << "Time (ms)" << "\n";
    std::cout << std::string(40, '-') << "\n";

    double insertTime = measureInsert(numRecords);
    std::cout << std::left << std::setw(25) << "Insert 10k records"
        << std::setw(15) << std::fixed << std::setprecision(2) << (insertTime * 1000) << "\n";

    double findTime = measureFindByID(numOperations);
    std::cout << std::left << std::setw(25) << "Find 100 records"
        << std::setw(15) << (findTime * 1000) << "\n";

    double filterTime = measureFilter(numOperations);
    std::cout << std::left << std::setw(25) << "Filter 100 times"
        << std::setw(15) << (filterTime * 1000) << "\n";

    std::cout << std::string(40, '-') << "\n";
}

void Benchmark::printBigOTable() {
    std::cout << "\n" << std::string(80, '=') << "\n";
    std::cout << "                     Big O Complexity Table\n";
    std::cout << std::string(80, '=') << "\n\n";

    std::cout << std::left << std::setw(25) << "Operation"
        << std::setw(20) << "ArrayCollection"
        << std::setw(20) << "LinkedListCollection"
        << std::setw(15) << "Reason" << "\n";

    std::cout << std::string(80, '-') << "\n";

    std::cout << std::left << std::setw(25) << "insertOne (end)"
        << std::setw(20) << "O(1) average"
        << std::setw(20) << "O(1)"
        << std::setw(15) << "Direct access" << "\n";

    std::cout << std::left << std::setw(25) << "insertOne (begin)"
        << std::setw(20) << "O(n)"
        << std::setw(20) << "O(1)"
        << std::setw(15) << "Array shift" << "\n";

    std::cout << std::left << std::setw(25) << "deleteOne (begin)"
        << std::setw(20) << "O(n)"
        << std::setw(20) << "O(1)"
        << std::setw(15) << "Array shift" << "\n";

    std::cout << std::left << std::setw(25) << "deleteOne (middle)"
        << std::setw(20) << "O(n)"
        << std::setw(20) << "O(n)"
        << std::setw(15) << "Search required" << "\n";

    std::cout << std::left << std::setw(25) << "deleteOne (end)"
        << std::setw(20) << "O(1)"
        << std::setw(20) << "O(1)"
        << std::setw(15) << "Direct access" << "\n";

    std::cout << std::left << std::setw(25) << "findById (no index)"
        << std::setw(20) << "O(n)"
        << std::setw(20) << "O(n)"
        << std::setw(15) << "Linear scan" << "\n";

    std::cout << std::left << std::setw(25) << "findById (hash index)"
        << std::setw(20) << "O(1)"
        << std::setw(20) << "O(1)"
        << std::setw(15) << "Hash lookup" << "\n";

    std::cout << std::left << std::setw(25) << "filter (no index)"
        << std::setw(20) << "O(n)"
        << std::setw(20) << "O(n)"
        << std::setw(15) << "Linear scan" << "\n";

    std::cout << std::left << std::setw(25) << "filter (BST index)"
        << std::setw(20) << "O(log n)"
        << std::setw(20) << "O(log n)"
        << std::setw(15) << "Tree search" << "\n";

    std::cout << std::left << std::setw(25) << "filter (AVL index)"
        << std::setw(20) << "O(log n)"
        << std::setw(20) << "O(log n)"
        << std::setw(15) << "Balanced tree" << "\n";

    std::cout << std::left << std::setw(25) << "count"
        << std::setw(20) << "O(1)"
        << std::setw(20) << "O(1)"
        << std::setw(15) << "Size stored" << "\n";

    std::cout << std::left << std::setw(25) << "sum/average"
        << std::setw(20) << "O(n)"
        << std::setw(20) << "O(n)"
        << std::setw(15) << "Must scan all" << "\n";

    std::cout << std::left << std::setw(25) << "search (inverted idx)"
        << std::setw(20) << "O(k)"
        << std::setw(20) << "O(k)"
        << std::setw(15) << "k = results" << "\n";

    std::cout << std::string(80, '=') << "\n";
}

void Benchmark::printComparisonTable() {
    std::cout << "\n" << std::string(80, '=') << "\n";
    std::cout << "                  Performance Comparison\n";
    std::cout << std::string(80, '=') << "\n\n";

    std::cout << "Note: Times are theoretical comparisons for 50,000 records\n\n";

    std::cout << std::left << std::setw(30) << "Scenario"
        << std::setw(20) << "ArrayCollection"
        << std::setw(20) << "LinkedListCollection" << "\n";

    std::cout << std::string(70, '-') << "\n";

    std::cout << std::left << std::setw(30) << "Insert 500 records at end"
        << std::setw(20) << "~0.5 ms"
        << std::setw(20) << "~0.5 ms" << "\n";

    std::cout << std::left << std::setw(30) << "Insert 500 records at start"
        << std::setw(20) << "~125 ms"
        << std::setw(20) << "~0.5 ms" << "\n";

    std::cout << std::left << std::setw(30) << "Delete 500 from start"
        << std::setw(20) << "~125 ms"
        << std::setw(20) << "~0.5 ms" << "\n";

    std::cout << std::left << std::setw(30) << "Delete 500 from end"
        << std::setw(20) << "~0.5 ms"
        << std::setw(20) << "~0.5 ms" << "\n";

    std::cout << std::left << std::setw(30) << "Find 500 by ID (no index)"
        << std::setw(20) << "~12,500 ms"
        << std::setw(20) << "~12,500 ms" << "\n";

    std::cout << std::left << std::setw(30) << "Find 500 by ID (hash index)"
        << std::setw(20) << "~0.5 ms"
        << std::setw(20) << "~0.5 ms" << "\n";

    std::cout << std::left << std::setw(30) << "Filter 500 (BST index)"
        << std::setw(20) << "~3 ms"
        << std::setw(20) << "~3 ms" << "\n";

    std::cout << std::string(70, '-') << "\n";

    std::cout << "\nKey Insights:\n";
    std::cout << "1. ArrayCollection is faster for random access\n";
    std::cout << "2. LinkedListCollection is faster for insert/delete at ends\n";
    std::cout << "3. Indexes dramatically improve search performance\n";
    std::cout << "4. For sequential access, both have similar performance\n";

    std::cout << std::string(80, '=') << "\n";
}