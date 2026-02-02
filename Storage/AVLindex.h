#pragma once
#include "../Models/student.h"
#include <string>
#include <vector>
#include <memory>
#include <algorithm>

class AVLIndex {
private:
    struct Node {
        std::string key;
        std::vector<Student*> values;
        std::unique_ptr<Node> left;
        std::unique_ptr<Node> right;
        int height;

        Node(const std::string& k, Student* v) : key(k), height(1) {
            values.push_back(v);
        }
    };

    std::unique_ptr<Node> root;

    int height(Node* node) const {
        return node ? node->height : 0;
    }

    int balanceFactor(Node* node) const {
        return node ? height(node->left.get()) - height(node->right.get()) : 0;
    }

    void updateHeight(Node* node) {
        if (node) {
            node->height = 1 + std::max(height(node->left.get()),
                height(node->right.get()));
        }
    }

    Node* rotateRight(Node* y) {
        Node* x = y->left.release();
        Node* T2 = x->right.release();

        x->right.reset(y);
        y->left.reset(T2);

        updateHeight(y);
        updateHeight(x);

        return x;
    }

    Node* rotateLeft(Node* x) {
        Node* y = x->right.release();
        Node* T2 = y->left.release();

        y->left.reset(x);
        x->right.reset(T2);

        updateHeight(x);
        updateHeight(y);

        return y;
    }

    Node* balance(Node* node) {
        updateHeight(node);

        int bf = balanceFactor(node);

        if (bf > 1 && balanceFactor(node->left.get()) >= 0) {
            return rotateRight(node);
        }

        if (bf < -1 && balanceFactor(node->right.get()) <= 0) {
            return rotateLeft(node);
        }

        if (bf > 1 && balanceFactor(node->left.get()) < 0) {
            node->left.reset(rotateLeft(node->left.release()));
            return rotateRight(node);
        }

        if (bf < -1 && balanceFactor(node->right.get()) > 0) {
            node->right.reset(rotateRight(node->right.release()));
            return rotateLeft(node);
        }

        return node;
    }

    Node* insertRec(Node* node, const std::string& key, Student* value) {
        if (!node) {
            return new Node(key, value);
        }

        if (key < node->key) {
            node->left.reset(insertRec(node->left.release(), key, value));
        }
        else if (key > node->key) {
            node->right.reset(insertRec(node->right.release(), key, value));
        }
        else {
            node->values.push_back(value);
            return node;
        }

        return balance(node);
    }

    std::vector<Student*> findRec(Node* node, const std::string& key) const {
        if (!node) {
            return {};
        }

        if (key < node->key) {
            return findRec(node->left.get(), key);
        }
        if (key > node->key) {
            return findRec(node->right.get(), key);
        }

        return node->values;
    }

public:
    AVLIndex() = default;

    void insert(const std::string& key, Student* value) {
        root.reset(insertRec(root.release(), key, value));
    }

    std::vector<Student*> find(const std::string& key) const {
        return findRec(root.get(), key);
    }

    void clear() {
        root.reset();
    }

    bool contains(const std::string& key) const {
        return !find(key).empty();
    }
};