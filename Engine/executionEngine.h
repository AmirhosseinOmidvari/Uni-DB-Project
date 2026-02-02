#pragma once
#include "Command.h"
#include "CustomQueue.h"
#include "../Storage/Collection.h"
#include <stack>
#include <functional>

class ExecutionEngine {
private:
    Collection* collection;
    CustomQueue<Command> batchQueue;
    bool inBatchMode;
    bool inTransaction;
    std::stack<std::function<void()>> transactionUndoStack;

    void processCommandDirectly(const Command& cmd);

public:
    ExecutionEngine(Collection* coll);

    void execute(const Command& cmd);
    void executeBatch();

    void beginTransaction();
    void commit();
    void rollback();
    void startBatch();
};