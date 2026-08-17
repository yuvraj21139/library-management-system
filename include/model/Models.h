#pragma once

#include <string>
#include <vector>

struct Admin {
    int id{};
    std::string username;
};

struct Book {
    int id{};
    std::string title;
    std::string author;
    std::string isbn;
    int totalCopies{};
    int availableCopies{};
};

struct Student {
    int id{};
    std::string name;
    std::string email;
    std::string department;
};

struct Issue {
    int id{};
    int bookId{};
    int studentId{};
    std::string bookTitle;
    std::string studentName;
    std::string issueDate;
    std::string returnDate;
    std::string status;
};
