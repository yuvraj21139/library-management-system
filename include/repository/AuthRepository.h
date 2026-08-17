#pragma once

#include "database/MySQLDatabase.h"

#include <string>

class AuthRepository {
public:
    explicit AuthRepository(MySQLDatabase& db);
    bool validateAdmin(const std::string& username, const std::string& password);

private:
    MySQLDatabase& db_;
};
