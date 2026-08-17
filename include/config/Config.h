#pragma once

#include <string>

struct Config {
    std::string host = "127.0.0.1";
    unsigned int port = 3306;
    std::string user = "root";
    std::string password;
    std::string database = "library_management";
    int webPort = 8080;

    static Config fromEnvironment();
};
