#include "repository/BookRepository.h"

#include <array>

namespace {
void bindString(MYSQL_BIND& bind, const std::string& value, unsigned long& length) {
    length = static_cast<unsigned long>(value.size());
    bind.buffer_type = MYSQL_TYPE_STRING;
    bind.buffer = const_cast<char*>(value.c_str());
    bind.buffer_length = length;
    bind.length = &length;
}
}

BookRepository::BookRepository(MySQLDatabase& db) : db_(db) {}

std::vector<Book> BookRepository::list() {
    MYSQL_STMT* stmt = db_.prepare("SELECT id, title, author, isbn, total_copies, available_copies FROM books ORDER BY id DESC");
    std::vector<Book> books;
    if (mysql_stmt_execute(stmt)) {
        mysql_stmt_close(stmt);
        return books;
    }

    Book book;
    char title[151]{};
    char author[101]{};
    char isbn[41]{};
    unsigned long lengths[3]{};
    MYSQL_BIND result[6]{};
    result[0].buffer_type = MYSQL_TYPE_LONG;
    result[0].buffer = &book.id;
    result[1].buffer_type = MYSQL_TYPE_STRING;
    result[1].buffer = title;
    result[1].buffer_length = sizeof(title);
    result[1].length = &lengths[0];
    result[2].buffer_type = MYSQL_TYPE_STRING;
    result[2].buffer = author;
    result[2].buffer_length = sizeof(author);
    result[2].length = &lengths[1];
    result[3].buffer_type = MYSQL_TYPE_STRING;
    result[3].buffer = isbn;
    result[3].buffer_length = sizeof(isbn);
    result[3].length = &lengths[2];
    result[4].buffer_type = MYSQL_TYPE_LONG;
    result[4].buffer = &book.totalCopies;
    result[5].buffer_type = MYSQL_TYPE_LONG;
    result[5].buffer = &book.availableCopies;

    mysql_stmt_bind_result(stmt, result);
    while (mysql_stmt_fetch(stmt) == 0) {
        book.title.assign(title, lengths[0]);
        book.author.assign(author, lengths[1]);
        book.isbn.assign(isbn, lengths[2]);
        books.push_back(book);
    }
    mysql_stmt_close(stmt);
    return books;
}

bool BookRepository::add(const Book& book) {
    MYSQL_STMT* stmt = db_.prepare("INSERT INTO books (title, author, isbn, total_copies, available_copies) VALUES (?, ?, ?, ?, ?)");
    MYSQL_BIND params[5]{};
    unsigned long lengths[3]{};
    int total = book.totalCopies;
    int available = book.totalCopies;
    bindString(params[0], book.title, lengths[0]);
    bindString(params[1], book.author, lengths[1]);
    bindString(params[2], book.isbn, lengths[2]);
    params[3].buffer_type = MYSQL_TYPE_LONG;
    params[3].buffer = &total;
    params[4].buffer_type = MYSQL_TYPE_LONG;
    params[4].buffer = &available;
    bool ok = !mysql_stmt_bind_param(stmt, params) && !mysql_stmt_execute(stmt);
    mysql_stmt_close(stmt);
    return ok;
}

bool BookRepository::update(const Book& book) {
    MYSQL_STMT* stmt = db_.prepare("UPDATE books SET title = ?, author = ?, isbn = ?, total_copies = ?, available_copies = LEAST(available_copies, ?) WHERE id = ?");
    MYSQL_BIND params[6]{};
    unsigned long lengths[3]{};
    int total = book.totalCopies;
    int id = book.id;
    bindString(params[0], book.title, lengths[0]);
    bindString(params[1], book.author, lengths[1]);
    bindString(params[2], book.isbn, lengths[2]);
    params[3].buffer_type = MYSQL_TYPE_LONG;
    params[3].buffer = &total;
    params[4].buffer_type = MYSQL_TYPE_LONG;
    params[4].buffer = &total;
    params[5].buffer_type = MYSQL_TYPE_LONG;
    params[5].buffer = &id;
    bool ok = !mysql_stmt_bind_param(stmt, params) && !mysql_stmt_execute(stmt);
    mysql_stmt_close(stmt);
    return ok;
}

bool BookRepository::remove(int id) {
    MYSQL_STMT* stmt = db_.prepare("DELETE FROM books WHERE id = ?");
    MYSQL_BIND params[1]{};
    params[0].buffer_type = MYSQL_TYPE_LONG;
    params[0].buffer = &id;
    bool ok = !mysql_stmt_bind_param(stmt, params) && !mysql_stmt_execute(stmt);
    mysql_stmt_close(stmt);
    return ok;
}

bool BookRepository::decrementAvailable(int bookId) {
    MYSQL_STMT* stmt = db_.prepare("UPDATE books SET available_copies = available_copies - 1 WHERE id = ? AND available_copies > 0");
    MYSQL_BIND params[1]{};
    params[0].buffer_type = MYSQL_TYPE_LONG;
    params[0].buffer = &bookId;
    bool ok = !mysql_stmt_bind_param(stmt, params) && !mysql_stmt_execute(stmt) && mysql_stmt_affected_rows(stmt) == 1;
    mysql_stmt_close(stmt);
    return ok;
}

bool BookRepository::incrementAvailable(int bookId) {
    MYSQL_STMT* stmt = db_.prepare("UPDATE books SET available_copies = available_copies + 1 WHERE id = ? AND available_copies < total_copies");
    MYSQL_BIND params[1]{};
    params[0].buffer_type = MYSQL_TYPE_LONG;
    params[0].buffer = &bookId;
    bool ok = !mysql_stmt_bind_param(stmt, params) && !mysql_stmt_execute(stmt);
    mysql_stmt_close(stmt);
    return ok;
}
