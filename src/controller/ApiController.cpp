#include "controller/ApiController.h"

#include <sstream>

namespace {
std::string escape(const std::string& value) {
    std::string out;
    for (char ch : value) {
        if (ch == '"') out += "\\\"";
        else if (ch == '\\') out += "\\\\";
        else out += ch;
    }
    return out;
}

std::string jsonValue(const std::string& body, const std::string& key) {
    std::string token = "\"" + key + "\"";
    size_t pos = body.find(token);
    if (pos == std::string::npos) return "";
    pos = body.find(':', pos);
    if (pos == std::string::npos) return "";
    pos = body.find_first_not_of(" \t\r\n", pos + 1);
    if (pos == std::string::npos) return "";
    size_t end = body[pos] == '"' ? body.find('"', pos + 1) : body.find_first_of(",}", pos);
    if (body[pos] == '"') return body.substr(pos + 1, end - pos - 1);
    return body.substr(pos, end - pos);
}

int jsonInt(const std::string& body, const std::string& key) {
    std::string value = jsonValue(body, key);
    return value.empty() ? 0 : std::stoi(value);
}

HttpResponse ok(bool success, const std::string& message) {
    return {success ? 200 : 400, "application/json", std::string("{\"ok\":") + (success ? "true" : "false") + ",\"message\":\"" + escape(message) + "\"}"};
}
}

ApiController::ApiController(LibraryService& service) : service_(service) {}

void ApiController::registerRoutes(HttpServer& server) {
    server.route("POST", "/api/login", [this](const HttpRequest& req) {
        bool valid = service_.login(jsonValue(req.body, "username"), jsonValue(req.body, "password"));
        return ok(valid, valid ? "Login successful" : "Invalid username or password");
    });

    server.route("GET", "/api/books", [this](const HttpRequest&) {
        std::ostringstream json;
        json << "[";
        auto books = service_.books();
        for (size_t i = 0; i < books.size(); ++i) {
            const auto& b = books[i];
            if (i) json << ",";
            json << "{\"id\":" << b.id << ",\"title\":\"" << escape(b.title) << "\",\"author\":\"" << escape(b.author)
                 << "\",\"isbn\":\"" << escape(b.isbn) << "\",\"totalCopies\":" << b.totalCopies
                 << ",\"availableCopies\":" << b.availableCopies << "}";
        }
        json << "]";
        return HttpResponse{200, "application/json", json.str()};
    });

    server.route("POST", "/api/books", [this](const HttpRequest& req) {
        Book book{0, jsonValue(req.body, "title"), jsonValue(req.body, "author"), jsonValue(req.body, "isbn"), jsonInt(req.body, "totalCopies"), 0};
        return ok(service_.addBook(book), "Book saved");
    });

    server.route("POST", "/api/books/update", [this](const HttpRequest& req) {
        Book book{jsonInt(req.body, "id"), jsonValue(req.body, "title"), jsonValue(req.body, "author"), jsonValue(req.body, "isbn"), jsonInt(req.body, "totalCopies"), 0};
        return ok(service_.updateBook(book), "Book updated");
    });

    server.route("POST", "/api/books/delete", [this](const HttpRequest& req) {
        return ok(service_.deleteBook(jsonInt(req.body, "id")), "Book deleted");
    });

    server.route("GET", "/api/students", [this](const HttpRequest&) {
        std::ostringstream json;
        json << "[";
        auto students = service_.students();
        for (size_t i = 0; i < students.size(); ++i) {
            const auto& s = students[i];
            if (i) json << ",";
            json << "{\"id\":" << s.id << ",\"name\":\"" << escape(s.name) << "\",\"email\":\"" << escape(s.email)
                 << "\",\"department\":\"" << escape(s.department) << "\"}";
        }
        json << "]";
        return HttpResponse{200, "application/json", json.str()};
    });

    server.route("POST", "/api/students", [this](const HttpRequest& req) {
        Student student{0, jsonValue(req.body, "name"), jsonValue(req.body, "email"), jsonValue(req.body, "department")};
        return ok(service_.registerStudent(student), "Student registered");
    });

    server.route("GET", "/api/issues", [this](const HttpRequest&) {
        std::ostringstream json;
        json << "[";
        auto issues = service_.issues();
        for (size_t i = 0; i < issues.size(); ++i) {
            const auto& item = issues[i];
            if (i) json << ",";
            json << "{\"id\":" << item.id << ",\"bookId\":" << item.bookId << ",\"studentId\":" << item.studentId
                 << ",\"bookTitle\":\"" << escape(item.bookTitle) << "\",\"studentName\":\"" << escape(item.studentName)
                 << "\",\"issueDate\":\"" << item.issueDate << "\",\"returnDate\":\"" << item.returnDate
                 << "\",\"status\":\"" << item.status << "\"}";
        }
        json << "]";
        return HttpResponse{200, "application/json", json.str()};
    });

    server.route("POST", "/api/issues", [this](const HttpRequest& req) {
        return ok(service_.issueBook(jsonInt(req.body, "bookId"), jsonInt(req.body, "studentId")), "Book issued");
    });

    server.route("POST", "/api/issues/return", [this](const HttpRequest& req) {
        return ok(service_.returnBook(jsonInt(req.body, "issueId")), "Book returned");
    });
}
