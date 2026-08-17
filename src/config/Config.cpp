#include "config/Config.h"

#include <cstdlib>

namespace {
std::string envOr(const char* name, const std::string& fallback) {
    const char* value = std::getenv(name);
    return value ? value : fallback;
}
}

Config Config::fromEnvironment() {
    Config config;
    config.host = envOr("LMS_DB_HOST", config.host);
    config.user = envOr("LMS_DB_USER", config.user);
    config.password = envOr("LMS_DB_PASSWORD", config.password);
    config.database = envOr("LMS_DB_NAME", config.database);
    config.port = static_cast<unsigned int>(std::stoi(envOr("LMS_DB_PORT", std::to_string(config.port))));
    config.webPort = std::stoi(envOr("LMS_WEB_PORT", std::to_string(config.webPort)));
    return config;
}
