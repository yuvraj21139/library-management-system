#pragma once

#include "config/Config.h"

#include <mysql.h>
#include <stdexcept>
#include <string>

class DatabaseError : public std::runtime_error {
public:
    explicit DatabaseError(const std::string& message) : std::runtime_error(message) {}
};

class MySQLDatabase {
public:
    explicit MySQLDatabase(Config config);
    ~MySQLDatabase();

    MySQLDatabase(const MySQLDatabase&) = delete;
    MySQLDatabase& operator=(const MySQLDatabase&) = delete;

    void connect();
    MYSQL* connection();
    MYSQL_STMT* prepare(const std::string& sql);
    void executeSimple(const std::string& sql);

private:
    Config config_;
    MYSQL* connection_{};
};
