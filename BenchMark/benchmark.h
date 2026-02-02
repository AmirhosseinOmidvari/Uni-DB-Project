#pragma once
#include "../Storage/Collection.h"
#include <chrono>
#include <vector>
#include <string>
#include <fstream>
#include <random>

class Benchmark {
private:
    Collection* collection;

    double measureInsert(int numRecords);
    double measureFindByID(int numSearches);
    double measureFilter(int numSearches);
    double measureDeleteFromBeginning(int numDeletes);
    double measureDeleteFromEnd(int numDeletes);
    double measureSearch(int numSearches);

public:
    Benchmark(Collection* coll);

    void runAllTests(int numRecords = 50000, int numOperations = 500);
    void generateReport(const std::string& filename);
    void printResults();

    static void printBigOTable();
    static void printComparisonTable();
};