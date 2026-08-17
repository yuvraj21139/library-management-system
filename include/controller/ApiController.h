#pragma once

#include "http/HttpServer.h"
#include "service/LibraryService.h"

class ApiController {
public:
    explicit ApiController(LibraryService& service);
    void registerRoutes(HttpServer& server);

private:
    LibraryService& service_;
};
