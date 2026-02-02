#pragma once
#include "../Models/student.h"
#include <string>
#include <vector>
#include <memory>

class BSTIndex {
private:
    struct Node {
        std::string key;
        std::vector<Student*> values;
        std::unique_ptr<Node> left;
        std::unique_ptr<Node> right;

        Node(const std::string& k, Student* v) : key(k) {
            values.push_back(v);
        }
    };

    std::unique_ptr<Node> root;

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
        }

        return node;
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
    BSTIndex() = default;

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