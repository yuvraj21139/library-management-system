#include "repository/AuthRepository.h"

#include <array>
#include <cstring>

AuthRepository::AuthRepository(MySQLDatabase& db) : db_(db) {}

bool AuthRepository::validateAdmin(const std::string& username, const std::string& password) {
    MYSQL_STMT* stmt = db_.prepare("SELECT id FROM admins WHERE username = ? AND password = ? LIMIT 1");

    MYSQL_BIND params[2]{};
    unsigned long usernameLength = static_cast<unsigned long>(username.size());
    unsigned long passwordLength = static_cast<unsigned long>(password.size());
    params[0].buffer_type = MYSQL_TYPE_STRING;
    params[0].buffer = const_cast<char*>(username.c_str());
    params[0].buffer_length = usernameLength;
    params[0].length = &usernameLength;
    params[1].buffer_type = MYSQL_TYPE_STRING;
    params[1].buffer = const_cast<char*>(password.c_str());
    params[1].buffer_length = passwordLength;
    params[1].length = &passwordLength;

    int id = 0;
    MYSQL_BIND result[1]{};
    result[0].buffer_type = MYSQL_TYPE_LONG;
    result[0].buffer = &id;

    bool valid = false;
    if (!mysql_stmt_bind_param(stmt, params) && !mysql_stmt_execute(stmt) &&
        !mysql_stmt_bind_result(stmt, result) && mysql_stmt_fetch(stmt) == 0) {
        valid = true;
    }
    mysql_stmt_close(stmt);
    return valid;
}
