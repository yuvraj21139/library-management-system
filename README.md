# Library Management System

A C++ and MySQL Library Management System with an MVC-like structure, a console interface, and a browser frontend backed by a small C++ HTTP API.

## Features

- Admin login backed by MySQL
- Book add, update, delete, search, and listing
- Student registration and listing
- Issue and return workflow with availability tracking
- Persistent MySQL storage
- Prepared statements through `MYSQL_STMT` to reduce SQL injection risk
- Console mode and web frontend mode

## Tech Stack

- C++17
- MySQL / MySQL Connector C API
- CMake
- HTML, CSS, JavaScript frontend

## Project Structure

```text
include/
  config/          App configuration
  controller/      Console and HTTP API controllers
  database/        MySQL connection and statement helpers
  http/            Minimal HTTP server
  model/           Data models
  repository/      Data access layer
  service/         Business logic
public/            Frontend files
sql/schema.sql     Database schema and seed admin
src/               C++ implementation
```

## Database Setup

1. Create the database and tables:

```bash
mysql -u root -p < sql/schema.sql
```

2. Default admin login:

```text
Username: admin
Password: admin123
```

For a real deployment, replace the seeded password hash with a proper password hashing flow.

## Build

```bash
cmake -S . -B build
cmake --build build
```

If CMake cannot find MySQL, install MySQL Connector/C or MariaDB Connector/C and make sure `mysql.h` and the client library are on your compiler path.

## Run

Console mode:

```bash
./build/library_management --console
```

Web frontend mode:

```bash
./build/library_management --web
```

Then open:

```text
http://127.0.0.1:8080
```

Optional environment variables:

```bash
LMS_DB_HOST=127.0.0.1
LMS_DB_PORT=3306
LMS_DB_USER=root
LMS_DB_PASSWORD=your_password
LMS_DB_NAME=library_management
LMS_WEB_PORT=8080
```

## Notes

This project intentionally separates responsibilities:

- Controllers handle user/API interaction.
- Services enforce library workflow rules.
- Repositories perform database operations with prepared statements.
- Models carry structured data across layers.
