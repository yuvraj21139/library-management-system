#pragma once

#include "database/MySQLDatabase.h"
#include "model/Models.h"

#include <vector>

class StudentRepository {
public:
    explicit StudentRepository(MySQLDatabase& db);

    std::vector<Student> list();
    bool add(const Student& student);

private:
    MySQLDatabase& db_;
};
