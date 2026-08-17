#pragma once

#include "database/MySQLDatabase.h"
#include "model/Models.h"

#include <vector>

class BookRepository {
public:
    explicit BookRepository(MySQLDatabase& db);

    std::vector<Book> list();
    bool add(const Book& book);
    bool update(const Book& book);
    bool remove(int id);
    bool decrementAvailable(int bookId);
    bool incrementAvailable(int bookId);

private:
    MySQLDatabase& db_;
};
