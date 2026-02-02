#pragma once
#include "Collection.h"
#include "HashIndex.h"
#include "BSTIndex.h"
#include "AVLIndex.h"
#include "InvertedIndex.h"

class LinkedListCollection : public Collection {
private:
    struct Node {
        Student data;
        Node* next;
        Node* prev;

        Node(const Student& student)
            : data(student), next(nullptr), prev(nullptr) {
        }
    };

    Node* head;
    Node* tail;
    int listSize;

    std::unique_ptr<HashIndex> idIndex;
    std::unique_ptr<BSTIndex> nameBSTIndex;
    std::unique_ptr<AVLIndex> nameAVLIndex;
    std::unique_ptr<BSTIndex> gpaBSTIndex;
    std::unique_ptr<AVLIndex> gpaAVLIndex;
    std::unique_ptr<InvertedIndex> nameInvertedIndex;

    bool useNameBST;
    bool useNameAVL;
    bool useGpaBST;
    bool useGpaAVL;
    bool useNameInverted;

    void reindexAll();
    Node* findNodeByID(int id);

public:
    LinkedListCollection();
    ~LinkedListCollection();

    LinkedListCollection(const LinkedListCollection&) = delete;
    LinkedListCollection& operator=(const LinkedListCollection&) = delete;

    void insertOne(const Student& student) override;
    void deleteOne(int id) override;
    Student* findByID(int id) override;
    std::vector<Student> findAll() const override;
    std::vector<Student> filter(const std::string& field,
        const std::string& value) const override;
    std::vector<Student> search(const std::string& field,
        const std::string& query) override;
    int count() const override;
    double sum(const std::string& field) const override;
    double average(const std::string& field) const override;

    void createIndex(const std::string& field, const std::string& type) override;
    void dropIndex(const std::string& field) override;
};