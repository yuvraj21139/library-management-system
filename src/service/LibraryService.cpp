#include "service/LibraryService.h"

LibraryService::LibraryService(AuthRepository& auth, BookRepository& books, StudentRepository& students, IssueRepository& issues)
    : auth_(auth), books_(books), students_(students), issues_(issues) {}

bool LibraryService::login(const std::string& username, const std::string& password) {
    return auth_.validateAdmin(username, password);
}

std::vector<Book> LibraryService::books() {
    return books_.list();
}

std::vector<Student> LibraryService::students() {
    return students_.list();
}

std::vector<Issue> LibraryService::issues() {
    return issues_.list();
}

bool LibraryService::addBook(const Book& book) {
    return book.totalCopies > 0 && books_.add(book);
}

bool LibraryService::updateBook(const Book& book) {
    return book.id > 0 && book.totalCopies > 0 && books_.update(book);
}

bool LibraryService::deleteBook(int id) {
    return id > 0 && books_.remove(id);
}

bool LibraryService::registerStudent(const Student& student) {
    return !student.name.empty() && !student.email.empty() && !student.department.empty() && students_.add(student);
}

bool LibraryService::issueBook(int bookId, int studentId) {
    if (bookId <= 0 || studentId <= 0 || !books_.decrementAvailable(bookId)) {
        return false;
    }
    if (!issues_.issueBook(bookId, studentId)) {
        books_.incrementAvailable(bookId);
        return false;
    }
    return true;
}

bool LibraryService::returnBook(int issueId) {
    int bookId = issues_.findIssuedBookId(issueId);
    if (bookId <= 0 || !issues_.returnBook(issueId)) {
        return false;
    }
    return books_.incrementAvailable(bookId);
}
