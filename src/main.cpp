#include "config/Config.h"
#include "controller/ApiController.h"
#include "controller/ConsoleController.h"
#include "database/MySQLDatabase.h"
#include "http/HttpServer.h"
#include "repository/AuthRepository.h"
#include "repository/BookRepository.h"
#include "repository/IssueRepository.h"
#include "repository/StudentRepository.h"
#include "service/LibraryService.h"

#include <iostream>

int main(int argc, char** argv) {
    try {
        Config config = Config::fromEnvironment();
        MySQLDatabase database(config);
        database.connect();

        AuthRepository authRepository(database);
        BookRepository bookRepository(database);
        StudentRepository studentRepository(database);
        IssueRepository issueRepository(database);
        LibraryService service(authRepository, bookRepository, studentRepository, issueRepository);

        std::string mode = argc > 1 ? argv[1] : "--web";
        if (mode == "--console") {
            ConsoleController controller(service);
            controller.run();
            return 0;
        }

        HttpServer server(config.webPort);
        ApiController api(service);
        api.registerRoutes(server);
        server.serveStatic("public");
        server.start();
    } catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << "\n";
        return 1;
    }
    return 0;
}
