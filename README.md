# Library Management System

![C++](https://img.shields.io/badge/C++-17-00599C?style=for-the-badge&logo=cplusplus)
![MySQL](https://img.shields.io/badge/MySQL-Database-4479A1?style=for-the-badge&logo=mysql&logoColor=white)
![CMake](https://img.shields.io/badge/CMake-Build-064F8C?style=for-the-badge&logo=cmake)
![Status](https://img.shields.io/badge/Status-Completed-1f7a6b?style=for-the-badge)

A console-based and web-enabled Library Management System built with C++ and MySQL. The project follows an MVC-like architecture to separate the user interface, business logic, and database access layers. It supports admin authentication, book management, student registration, and a complete issue/return workflow with persistent MySQL storage.

## Project Highlights

- Built using modern C++17 with a clean layered structure
- Integrated MySQL database for persistent storage
- Used prepared statements through `MYSQL_STMT` for safer database operations
- Implemented admin login, book CRUD, student registration, and issue/return workflow
- Added both console mode and browser-based frontend mode
- Organized code into controllers, services, repositories, models, database, and config layers

## Resume Description

**Library Management System | C++, MySQL**

Developed a Library Management System using C++ and MySQL with an MVC-like architecture to separate business logic, data handling, and user interface responsibilities. Implemented admin authentication, book management, student registration, and book issue/return workflows. Integrated MySQL persistent storage using prepared statements with `MYSQL_STMT` to improve query safety and reduce SQL injection risk. Added a lightweight web frontend that communicates with the C++ backend through HTTP API endpoints.

## Features

### Admin

- Admin login
- Protected management workflow
- Default seeded admin account for first-time setup

### Book Management

- Add new books
- View all books
- Update book details
- Delete books
- Track total and available copies

### Student Management

- Register students
- Store student email and department
- View registered student records

### Issue and Return

- Issue books to students
- Prevent issuing unavailable books
- Return issued books
- Track issue date, return date, and status
- Automatically update available book copies

### Frontend

- Browser dashboard
- Book management form
- Student registration form
- Issue/return interface
- Tables for books, students, and issue records

## Tech Stack

| Layer | Technology |
| --- | --- |
| Programming Language | C++17 |
| Database | MySQL |
| Database API | MySQL Connector C API |
| Build System | CMake |
| Frontend | HTML, CSS, JavaScript |
| Architecture | MVC-like layered structure |

## Architecture

```text
User / Browser
      |
      v
Controller Layer
ConsoleController / ApiController
      |
      v
Service Layer
LibraryService
      |
      v
Repository Layer
AuthRepository / BookRepository / StudentRepository / IssueRepository
      |
      v
Database Layer
MySQLDatabase + MYSQL_STMT
      |
      v
MySQL Database
```

## Folder Structure

```text
.
|-- CMakeLists.txt
|-- README.md
|-- include/
|   |-- config/
|   |-- controller/
|   |-- database/
|   |-- http/
|   |-- model/
|   |-- repository/
|   `-- service/
|-- public/
|   |-- index.html
|   |-- style.css
|   `-- app.js
|-- sql/
|   `-- schema.sql
`-- src/
    |-- config/
    |-- controller/
    |-- database/
    |-- http/
    |-- repository/
    |-- service/
    `-- main.cpp
```

## Database Setup

Create the database and tables:

```bash
mysql -u root -p < sql/schema.sql
```

Default admin credentials:

```text
Username: admin
Password: admin123
```

> Note: The default password is stored plainly for demonstration purposes. For production use, replace it with a secure password hashing system.

## Environment Variables

You can configure the database connection without changing source code:

```bash
LMS_DB_HOST=127.0.0.1
LMS_DB_PORT=3306
LMS_DB_USER=root
LMS_DB_PASSWORD=your_password
LMS_DB_NAME=library_management
LMS_WEB_PORT=8080
```

## Build Instructions

Install these dependencies first:

- C++ compiler with C++17 support
- CMake
- MySQL Server
- MySQL Connector/C or MySQL client development library

Build the project:

```bash
cmake -S . -B build
cmake --build build
```

## Run Instructions

Run in console mode:

```bash
./build/library_management --console
```

Run in web frontend mode:

```bash
./build/library_management --web
```

Open the frontend:

```text
http://127.0.0.1:8080
```

## API Endpoints

| Method | Endpoint | Description |
| --- | --- | --- |
| POST | `/api/login` | Validate admin login |
| GET | `/api/books` | Fetch all books |
| POST | `/api/books` | Add a new book |
| POST | `/api/books/update` | Update book details |
| POST | `/api/books/delete` | Delete a book |
| GET | `/api/students` | Fetch all students |
| POST | `/api/students` | Register a student |
| GET | `/api/issues` | Fetch issue records |
| POST | `/api/issues` | Issue a book |
| POST | `/api/issues/return` | Return a book |

## Security Notes

- Prepared statements are used for database queries and mutations.
- Direct string interpolation is avoided in repository operations.
- Admin authentication is implemented for demonstration.
- Password hashing should be added before production use.

## Future Enhancements

- Password hashing with bcrypt or Argon2
- Fine calculation for late returns
- Search and filter support in frontend tables
- Role-based access for librarian and admin users
- Export issue reports as CSV or PDF
- Unit tests for service and repository layers

## Author

**Yuvraj Singh**

GitHub: [yuvraj21139](https://github.com/yuvraj21139)
