#pragma once

#include "service/LibraryService.h"

class ConsoleController {
public:
    explicit ConsoleController(LibraryService& service);
    void run();

private:
    LibraryService& service_;
};
