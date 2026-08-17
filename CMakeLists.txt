cmake_minimum_required(VERSION 3.16)
project(LibraryManagementSystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_path(MYSQL_INCLUDE_DIR mysql.h
    PATH_SUFFIXES mysql mariadb
)

find_library(MYSQL_LIBRARY
    NAMES mysqlclient libmysql mysql mariadb
)

if(NOT MYSQL_INCLUDE_DIR OR NOT MYSQL_LIBRARY)
    message(FATAL_ERROR "MySQL client library not found. Install MySQL Connector/C or MariaDB Connector/C.")
endif()

add_executable(library_management
    src/main.cpp
    src/config/Config.cpp
    src/database/MySQLDatabase.cpp
    src/repository/AuthRepository.cpp
    src/repository/BookRepository.cpp
    src/repository/StudentRepository.cpp
    src/repository/IssueRepository.cpp
    src/service/LibraryService.cpp
    src/controller/ApiController.cpp
    src/controller/ConsoleController.cpp
    src/http/HttpServer.cpp
)

target_include_directories(library_management PRIVATE include ${MYSQL_INCLUDE_DIR})
target_link_libraries(library_management PRIVATE ${MYSQL_LIBRARY})

if(WIN32)
    target_link_libraries(library_management PRIVATE ws2_32)
endif()
