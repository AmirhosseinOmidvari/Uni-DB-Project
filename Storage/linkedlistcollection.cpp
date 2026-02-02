#include "LinkedListCollection.h"
#include <algorithm>
#include <stdexcept>

LinkedListCollection::LinkedListCollection()
    : head(nullptr), tail(nullptr), listSize(0),
    useNameBST(false), useNameAVL(false),
    useGpaBST(false), useGpaAVL(false),
    useNameInverted(false) {

    idIndex = std::make_unique<HashIndex>();
    nameBSTIndex = std::make_unique<BSTIndex>();
    nameAVLIndex = std::make_unique<AVLIndex>();
    gpaBSTIndex = std::make_unique<BSTIndex>();
    gpaAVLIndex = std::make_unique<AVLIndex>();
    nameInvertedIndex = std::make_unique<InvertedIndex>();
}

LinkedListCollection::~LinkedListCollection() {
    Node* current = head;
    while (current) {
        Node* next = current->next;
        delete current;
        current = next;
    }
}

void LinkedListCollection::reindexAll() {
    idIndex->clear();

    if (useNameBST) nameBSTIndex->clear();
    if (useNameAVL) nameAVLIndex->clear();
    if (useGpaBST) gpaBSTIndex->clear();
    if (useGpaAVL) gpaAVLIndex->clear();
    if (useNameInverted) nameInvertedIndex->clear();

    Node* current = head;
    while (current) {
        Student* ptr = &current->data;

        idIndex->insert(current->data.id, ptr);

        if (useNameBST) nameBSTIndex->insert(current->data.name, ptr);
        if (useNameAVL) nameAVLIndex->insert(current->data.name, ptr);
        if (useGpaBST) gpaBSTIndex->insert(std::to_string(current->data.gpa), ptr);
        if (useGpaAVL) gpaAVLIndex->insert(std::to_string(current->data.gpa), ptr);
        if (useNameInverted) nameInvertedIndex->insert(current->data.name, ptr);

        current = current->next;
    }
}

LinkedListCollection::Node* LinkedListCollection::findNodeByID(int id) {
    Student* student = idIndex->find(id);
    if (!student) return nullptr;

    Node* current = head;
    while (current) {
        if (&current->data == student) {
            return current;
        }
        current = current->next;
    }

    return nullptr;
}

void LinkedListCollection::insertOne(const Student& student) {
    if (idIndex->find(student.id)) {
        throw std::runtime_error("Duplicate ID: " + std::to_string(student.id));
    }

    Node* newNode = new Node(student);

    if (!head) {
        head = tail = newNode;
    }
    else {
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }

    Student* ptr = &newNode->data;
    idIndex->insert(student.id, ptr);

    if (useNameBST) nameBSTIndex->insert(student.name, ptr);
    if (useNameAVL) nameAVLIndex->insert(student.name, ptr);
    if (useGpaBST) gpaBSTIndex->insert(std::to_string(student.gpa), ptr);
    if (useGpaAVL) gpaAVLIndex->insert(std::to_string(student.gpa), ptr);
    if (useNameInverted) nameInvertedIndex->insert(student.name, ptr);

    listSize++;
}

void LinkedListCollection::deleteOne(int id) {
    Node* nodeToDelete = findNodeByID(id);
    if (!nodeToDelete) {
        throw std::runtime_error("Student not found with ID: " + std::to_string(id));
    }

    std::string name = nodeToDelete->data.name;
    std::string gpaStr = std::to_string(nodeToDelete->data.gpa);

    if (nodeToDelete->prev) {
        nodeToDelete->prev->next = nodeToDelete->next;
    }
    else {
        head = nodeToDelete->next;
    }

    if (nodeToDelete->next) {
        nodeToDelete->next->prev = nodeToDelete->prev;
    }
    else {
        tail = nodeToDelete->prev;
    }

    idIndex->remove(id);

    if (useNameBST) nameBSTIndex->clear();
    if (useNameAVL) nameAVLIndex->clear();
    if (useGpaBST) gpaBSTIndex->clear();
    if (useGpaAVL) gpaAVLIndex->clear();
    if (useNameInverted) nameInvertedIndex->clear();

    delete nodeToDelete;
    listSize--;

    reindexAll();
}

Student* LinkedListCollection::findByID(int id) {
    return idIndex->find(id);
}

std::vector<Student> LinkedListCollection::findAll() const {
    std::vector<Student> result;
    result.reserve(listSize);

    Node* current = head;
    while (current) {
        result.push_back(current->data);
        current = current->next;
    }

    return result;
}

std::vector<Student> LinkedListCollection::filter(const std::string& field,
    const std::string& value) const {
    std::vector<Student> result;

    if (field == "_id") {
        int id = std::stoi(value);
        Student* student = idIndex->find(id);
        if (student) {
            result.push_back(*student);
        }
    }
    else if (field == "name") {
        if (useNameBST) {
            auto ptrs = nameBSTIndex->find(value);
            for (Student* ptr : ptrs) {
                result.push_back(*ptr);
            }
            return result;
        }
        else if (useNameAVL) {
            auto ptrs = nameAVLIndex->find(value);
            for (Student* ptr : ptrs) {
                result.push_back(*ptr);
            }
            return result;
        }
        else {
            Node* current = head;
            while (current) {
                if (current->data.name == value) {
                    result.push_back(current->data);
                }
                current = current->next;
            }
        }
    }
    else if (field == "gpa") {
        double gpaValue = std::stod(value);

        if (useGpaBST) {
            auto ptrs = gpaBSTIndex->find(value);
            for (Student* ptr : ptrs) {
                result.push_back(*ptr);
            }
            return result;
        }
        else if (useGpaAVL) {
            auto ptrs = gpaAVLIndex->find(value);
            for (Student* ptr : ptrs) {
                result.push_back(*ptr);
            }
            return result;
        }
        else {
            Node* current = head;
            while (current) {
                if (current->data.gpa == gpaValue) {
                    result.push_back(current->data);
                }
                current = current->next;
            }
        }
    }

    return result;
}

std::vector<Student> LinkedListCollection::search(const std::string& field,
    const std::string& query) {
    std::vector<Student> results;

    if (field == "name" && useNameInverted) {
        auto ptrs = nameInvertedIndex->search(query);
        for (Student* ptr : ptrs) {
            results.push_back(*ptr);
        }
    }

    return results;
}

int LinkedListCollection::count() const {
    return listSize;
}

double LinkedListCollection::sum(const std::string& field) const {
    if (field != "gpa") {
        throw std::runtime_error("Sum only supported for gpa field");
    }

    double total = 0.0;
    Node* current = head;

    while (current) {
        total += current->data.gpa;
        current = current->next;
    }

    return total;
}

double LinkedListCollection::average(const std::string& field) const {
    if (listSize == 0) {
        return 0.0;
    }

    return sum(field) / listSize;
}

void LinkedListCollection::createIndex(const std::string& field, const std::string& type) {
    if (field == "name") {
        if (type == "bst") useNameBST = true;
        else if (type == "avl") useNameAVL = true;
        else if (type == "inverted") useNameInverted = true;
    }
    else if (field == "gpa") {
        if (type == "bst") useGpaBST = true;
        else if (type == "avl") useGpaAVL = true;
    }

    reindexAll();
}

void LinkedListCollection::dropIndex(const std::string& field) {
    if (field == "name") {
        useNameBST = false;
        useNameAVL = false;
        useNameInverted = false;
        nameBSTIndex->clear();
        nameAVLIndex->clear();
        nameInvertedIndex->clear();
    }
    else if (field == "gpa") {
        useGpaBST = false;
        useGpaAVL = false;
        gpaBSTIndex->clear();
        gpaAVLIndex->clear();
    }
    else if (field == "_id") {
        idIndex->clear();
    }
}