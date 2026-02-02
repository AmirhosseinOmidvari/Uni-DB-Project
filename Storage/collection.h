#pragma once
#include "../Models/student.h"
#include <string>
#include <vector>
#include <memory>

class Collection {
public:
    virtual ~Collection() = default;

    virtual void insertOne(const Student& student) = 0;
    virtual void deleteOne(int id) = 0;
    virtual Student* findByID(int id) = 0;
    virtual std::vector<Student> findAll() const = 0;
    virtual std::vector<Student> filter(const std::string& field,
        const std::string& value) const = 0;
    virtual std::vector<Student> search(const std::string& field,
        const std::string& query) = 0;
    virtual int count() const = 0;
    virtual double sum(const std::string& field) const = 0;
    virtual double average(const std::string& field) const = 0;

    virtual void createIndex(const std::string& field, const std::string& type) = 0;
    virtual void dropIndex(const std::string& field) = 0;
};