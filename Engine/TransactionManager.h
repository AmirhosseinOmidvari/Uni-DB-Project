#pragma once
#include <vector>
#include <functional>
#include "CustomStack.h"

class TransactionManager {
private:
    struct Transaction {
        std::vector<std::function<void()>> undoOperations;
    };

    CustomStack<Transaction> transactionStack;
    bool inTransaction;

public:
    TransactionManager() : inTransaction(false) {}

    void begin() {
        transactionStack.push(Transaction());
        inTransaction = true;
    }

    void addUndoOperation(const std::function<void()>& op) {
        if (inTransaction && !transactionStack.empty()) {
            transactionStack.top().undoOperations.push_back(op);
        }
    }

    void rollback() {
        if (transactionStack.empty()) {
            throw std::runtime_error("No transaction to rollback");
        }

        Transaction& trans = transactionStack.top();
        for (auto it = trans.undoOperations.rbegin(); it != trans.undoOperations.rend(); ++it) {
            (*it)();
        }

        transactionStack.pop();
        inTransaction = !transactionStack.empty();
    }

    void commit() {
        if (transactionStack.empty()) {
            throw std::runtime_error("No transaction to commit");
        }

        transactionStack.pop();
        inTransaction = !transactionStack.empty();
    }

    bool isInTransaction() const {
        return inTransaction;
    }
};