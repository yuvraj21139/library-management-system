#pragma once

#include "repository/AuthRepository.h"
#include "repository/BookRepository.h"
#include "repository/IssueRepository.h"
#include "repository/StudentRepository.h"

class LibraryService {
public:
    LibraryService(AuthRepository& auth, BookRepository& books, StudentRepository& students, IssueRepository& issues);

    bool login(const std::string& username, const std::string& password);
    std::vector<Book> books();
    std::vector<Student> students();
    std::vector<Issue> issues();
    bool addBook(const Book& book);
    bool updateBook(const Book& book);
    bool deleteBook(int id);
    bool registerStudent(const Student& student);
    bool issueBook(int bookId, int studentId);
    bool returnBook(int issueId);

private:
    AuthRepository& auth_;
    BookRepository& books_;
    StudentRepository& students_;
    IssueRepository& issues_;
};
