#include "ArrayCollection.h"
#include <algorithm>
#include <stdexcept>

ArrayCollection::ArrayCollection()
    : useNameBST(false), useNameAVL(false),
    useGpaBST(false), useGpaAVL(false),
    useNameInverted(false) {

    idIndex = std::make_unique<HashIndex>();
    nameBSTIndex = std::make_unique<BSTIndex>();
    nameAVLIndex = std::make_unique<AVLIndex>();
    gpaBSTIndex = std::make_unique<BSTIndex>();
    gpaAVLIndex = std::make_unique<AVLIndex>();
    nameInvertedIndex = std::make_unique<InvertedIndex>();

    data.reserve(1000);
}

void ArrayCollection::reindexAll() {
    idIndex->clear();

    if (useNameBST) nameBSTIndex->clear();
    if (useNameAVL) nameAVLIndex->clear();
    if (useGpaBST) gpaBSTIndex->clear();
    if (useGpaAVL) gpaAVLIndex->clear();
    if (useNameInverted) nameInvertedIndex->clear();

    for (auto& student : data) {
        Student* ptr = &student;

        idIndex->insert(student.id, ptr);

        if (useNameBST) nameBSTIndex->insert(student.name, ptr);
        if (useNameAVL) nameAVLIndex->insert(student.name, ptr);
        if (useGpaBST) gpaBSTIndex->insert(std::to_string(student.gpa), ptr);
        if (useGpaAVL) gpaAVLIndex->insert(std::to_string(student.gpa), ptr);
        if (useNameInverted) nameInvertedIndex->insert(student.name, ptr);
    }
}

void ArrayCollection::insertOne(const Student& student) {
    if (idIndex->find(student.id)) {
        throw std::runtime_error("Duplicate ID: " + std::to_string(student.id));
    }

    data.push_back(student);
    Student* ptr = &data.back();

    idIndex->insert(student.id, ptr);

    if (useNameBST) nameBSTIndex->insert(student.name, ptr);
    if (useNameAVL) nameAVLIndex->insert(student.name, ptr);
    if (useGpaBST) gpaBSTIndex->insert(std::to_string(student.gpa), ptr);
    if (useGpaAVL) gpaAVLIndex->insert(std::to_string(student.gpa), ptr);
    if (useNameInverted) nameInvertedIndex->insert(student.name, ptr);
}

void ArrayCollection::deleteOne(int id) {
    Student* studentToDelete = idIndex->find(id);
    if (!studentToDelete) {
        throw std::runtime_error("Student not found with ID: " + std::to_string(id));
    }

    std::string name = studentToDelete->name;
    std::string gpaStr = std::to_string(studentToDelete->gpa);

    data.erase(std::remove_if(data.begin(), data.end(),
        [id](const Student& s) { return s.id == id; }), data.end());

    idIndex->remove(id);

    if (useNameBST) nameBSTIndex->clear();
    if (useNameAVL) nameAVLIndex->clear();
    if (useGpaBST) gpaBSTIndex->clear();
    if (useGpaAVL) gpaAVLIndex->clear();
    if (useNameInverted) nameInvertedIndex->clear();

    reindexAll();
}

Student* ArrayCollection::findByID(int id) {
    return idIndex->find(id);
}

std::vector<Student> ArrayCollection::findAll() const {
    return data;
}

std::vector<Student> ArrayCollection::filter(const std::string& field,
    const std::string& value) const {
    std::vector<Student> results;

    if (field == "_id") {
        int id = std::stoi(value);
        Student* student = idIndex->find(id);
        if (student) {
            results.push_back(*student);
        }
    }
    else if (field == "name") {
        if (useNameBST) {
            auto ptrs = nameBSTIndex->find(value);
            for (Student* ptr : ptrs) {
                results.push_back(*ptr);
            }
            return results;
        }
        else if (useNameAVL) {
            auto ptrs = nameAVLIndex->find(value);
            for (Student* ptr : ptrs) {
                results.push_back(*ptr);
            }
            return results;
        }
        else {
            for (const auto& student : data) {
                if (student.name == value) {
                    results.push_back(student);
                }
            }
        }
    }
    else if (field == "gpa") {
        double gpaValue = std::stod(value);

        if (useGpaBST) {
            auto ptrs = gpaBSTIndex->find(value);
            for (Student* ptr : ptrs) {
                results.push_back(*ptr);
            }
            return results;
        }
        else if (useGpaAVL) {
            auto ptrs = gpaAVLIndex->find(value);
            for (Student* ptr : ptrs) {
                results.push_back(*ptr);
            }
            return results;
        }
        else {
            for (const auto& student : data) {
                if (student.gpa == gpaValue) {
                    results.push_back(student);
                }
            }
        }
    }

    return results;
}

std::vector<Student> ArrayCollection::search(const std::string& field,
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

int ArrayCollection::count() const {
    return data.size();
}

double ArrayCollection::sum(const std::string& field) const {
    if (field != "gpa") {
        throw std::runtime_error("Sum only supported for gpa field");
    }

    double total = 0;
    for (const auto& student : data) {
        total += student.gpa;
    }
    return total;
}

double ArrayCollection::average(const std::string& field) const {
    if (data.empty()) {
        return 0;
    }

    return sum(field) / data.size();
}

void ArrayCollection::createIndex(const std::string& field, const std::string& type) {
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

void ArrayCollection::dropIndex(const std::string& field) {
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