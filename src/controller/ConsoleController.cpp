#include "controller/ConsoleController.h"

#include <iostream>

ConsoleController::ConsoleController(LibraryService& service) : service_(service) {}

void ConsoleController::run() {
    std::string username;
    std::string password;
    std::cout << "Admin username: ";
    std::cin >> username;
    std::cout << "Admin password: ";
    std::cin >> password;
    if (!service_.login(username, password)) {
        std::cout << "Invalid login.\n";
        return;
    }

    int choice = 0;
    while (choice != 7) {
        std::cout << "\n1. Add book\n2. Register student\n3. Issue book\n4. Return book\n5. List books\n6. List issues\n7. Exit\nChoice: ";
        std::cin >> choice;
        if (choice == 1) {
            Book book;
            std::cout << "Title: ";
            std::cin.ignore();
            std::getline(std::cin, book.title);
            std::cout << "Author: ";
            std::getline(std::cin, book.author);
            std::cout << "ISBN: ";
            std::getline(std::cin, book.isbn);
            std::cout << "Copies: ";
            std::cin >> book.totalCopies;
            std::cout << (service_.addBook(book) ? "Book added.\n" : "Could not add book.\n");
        } else if (choice == 2) {
            Student student;
            std::cout << "Name: ";
            std::cin.ignore();
            std::getline(std::cin, student.name);
            std::cout << "Email: ";
            std::getline(std::cin, student.email);
            std::cout << "Department: ";
            std::getline(std::cin, student.department);
            std::cout << (service_.registerStudent(student) ? "Student registered.\n" : "Could not register student.\n");
        } else if (choice == 3) {
            int bookId;
            int studentId;
            std::cout << "Book ID: ";
            std::cin >> bookId;
            std::cout << "Student ID: ";
            std::cin >> studentId;
            std::cout << (service_.issueBook(bookId, studentId) ? "Book issued.\n" : "Could not issue book.\n");
        } else if (choice == 4) {
            int issueId;
            std::cout << "Issue ID: ";
            std::cin >> issueId;
            std::cout << (service_.returnBook(issueId) ? "Book returned.\n" : "Could not return book.\n");
        } else if (choice == 5) {
            for (const auto& book : service_.books()) {
                std::cout << book.id << " | " << book.title << " | " << book.author << " | " << book.availableCopies << "/" << book.totalCopies << "\n";
            }
        } else if (choice == 6) {
            for (const auto& issue : service_.issues()) {
                std::cout << issue.id << " | " << issue.bookTitle << " -> " << issue.studentName << " | " << issue.status << "\n";
            }
        }
    }
}
