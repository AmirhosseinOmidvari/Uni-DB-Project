#pragma once
#include <stdexcept>

template <typename T>
class CustomQueue {
private:
    struct Node {
        T data;
        Node* next;
        Node(const T& d) : data(d), next(nullptr) {}
    };

    Node* frontNode;
    Node* rearNode;
    int queueSize;

public:
    CustomQueue() : frontNode(nullptr), rearNode(nullptr), queueSize(0) {}

    ~CustomQueue() {
        clear();
    }

    void enqueue(const T& value) {
        Node* newNode = new Node(value);
        if (rearNode) {
            rearNode->next = newNode;
        }
        else {
            frontNode = newNode;
        }
        rearNode = newNode;
        queueSize++;
    }

    void dequeue() {
        if (empty()) {
            return;
        }

        Node* temp = frontNode;
        frontNode = frontNode->next;
        if (!frontNode) {
            rearNode = nullptr;
        }
        delete temp;
        queueSize--;
    }

    T& front() {
        if (empty()) {
            throw std::runtime_error("Queue is empty");
        }
        return frontNode->data;
    }

    const T& front() const {
        if (empty()) {
            throw std::runtime_error("Queue is empty");
        }
        return frontNode->data;
    }

    bool empty() const {
        return frontNode == nullptr;
    }

    int size() const {
        return queueSize;
    }

    void clear() {
        while (!empty()) {
            dequeue();
        }
    }
};