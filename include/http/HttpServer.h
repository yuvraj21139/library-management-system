#pragma once

#include <functional>
#include <map>
#include <string>

struct HttpRequest {
    std::string method;
    std::string path;
    std::string body;
};

struct HttpResponse {
    int status = 200;
    std::string contentType = "application/json";
    std::string body;
};

class HttpServer {
public:
    using Handler = std::function<HttpResponse(const HttpRequest&)>;

    explicit HttpServer(int port);
    void route(const std::string& method, const std::string& path, Handler handler);
    void serveStatic(const std::string& directory);
    void start();

private:
    int port_;
    std::string staticDirectory_;
    std::map<std::string, Handler> routes_;

    HttpResponse handle(const HttpRequest& request);
};
