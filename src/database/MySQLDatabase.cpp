#include "database/MySQLDatabase.h"

#include <utility>

MySQLDatabase::MySQLDatabase(Config config) : config_(std::move(config)) {}

MySQLDatabase::~MySQLDatabase() {
    if (connection_) {
        mysql_close(connection_);
    }
}

void MySQLDatabase::connect() {
    connection_ = mysql_init(nullptr);
    if (!connection_) {
        throw DatabaseError("mysql_init failed");
    }

    if (!mysql_real_connect(connection_, config_.host.c_str(), config_.user.c_str(),
                            config_.password.c_str(), config_.database.c_str(),
                            config_.port, nullptr, 0)) {
        throw DatabaseError(mysql_error(connection_));
    }
}

MYSQL* MySQLDatabase::connection() {
    if (!connection_) {
        throw DatabaseError("Database is not connected");
    }
    return connection_;
}

MYSQL_STMT* MySQLDatabase::prepare(const std::string& sql) {
    MYSQL_STMT* stmt = mysql_stmt_init(connection());
    if (!stmt) {
        throw DatabaseError("mysql_stmt_init failed");
    }
    if (mysql_stmt_prepare(stmt, sql.c_str(), static_cast<unsigned long>(sql.size()))) {
        std::string error = mysql_stmt_error(stmt);
        mysql_stmt_close(stmt);
        throw DatabaseError(error);
    }
    return stmt;
}

void MySQLDatabase::executeSimple(const std::string& sql) {
    if (mysql_query(connection(), sql.c_str())) {
        throw DatabaseError(mysql_error(connection()));
    }
}
