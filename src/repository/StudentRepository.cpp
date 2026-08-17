#include "repository/StudentRepository.h"

namespace {
void bindString(MYSQL_BIND& bind, const std::string& value, unsigned long& length) {
    length = static_cast<unsigned long>(value.size());
    bind.buffer_type = MYSQL_TYPE_STRING;
    bind.buffer = const_cast<char*>(value.c_str());
    bind.buffer_length = length;
    bind.length = &length;
}
}

StudentRepository::StudentRepository(MySQLDatabase& db) : db_(db) {}

std::vector<Student> StudentRepository::list() {
    MYSQL_STMT* stmt = db_.prepare("SELECT id, name, email, department FROM students ORDER BY id DESC");
    std::vector<Student> students;
    if (mysql_stmt_execute(stmt)) {
        mysql_stmt_close(stmt);
        return students;
    }

    Student student;
    char name[101]{};
    char email[121]{};
    char department[81]{};
    unsigned long lengths[3]{};
    MYSQL_BIND result[4]{};
    result[0].buffer_type = MYSQL_TYPE_LONG;
    result[0].buffer = &student.id;
    result[1].buffer_type = MYSQL_TYPE_STRING;
    result[1].buffer = name;
    result[1].buffer_length = sizeof(name);
    result[1].length = &lengths[0];
    result[2].buffer_type = MYSQL_TYPE_STRING;
    result[2].buffer = email;
    result[2].buffer_length = sizeof(email);
    result[2].length = &lengths[1];
    result[3].buffer_type = MYSQL_TYPE_STRING;
    result[3].buffer = department;
    result[3].buffer_length = sizeof(department);
    result[3].length = &lengths[2];

    mysql_stmt_bind_result(stmt, result);
    while (mysql_stmt_fetch(stmt) == 0) {
        student.name.assign(name, lengths[0]);
        student.email.assign(email, lengths[1]);
        student.department.assign(department, lengths[2]);
        students.push_back(student);
    }
    mysql_stmt_close(stmt);
    return students;
}

bool StudentRepository::add(const Student& student) {
    MYSQL_STMT* stmt = db_.prepare("INSERT INTO students (name, email, department) VALUES (?, ?, ?)");
    MYSQL_BIND params[3]{};
    unsigned long lengths[3]{};
    bindString(params[0], student.name, lengths[0]);
    bindString(params[1], student.email, lengths[1]);
    bindString(params[2], student.department, lengths[2]);
    bool ok = !mysql_stmt_bind_param(stmt, params) && !mysql_stmt_execute(stmt);
    mysql_stmt_close(stmt);
    return ok;
}
