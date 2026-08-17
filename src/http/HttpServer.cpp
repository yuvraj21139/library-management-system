#include "http/HttpServer.h"

#include <fstream>
#include <iostream>
#include <sstream>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#endif

namespace {
void closeSocket(int socketFd) {
#ifdef _WIN32
    closesocket(socketFd);
#else
    close(socketFd);
#endif
}

std::string reason(int status) {
    if (status == 200) return "OK";
    if (status == 201) return "Created";
    if (status == 400) return "Bad Request";
    if (status == 404) return "Not Found";
    return "Internal Server Error";
}

std::string contentTypeFor(const std::string& path) {
    if (path.find(".css") != std::string::npos) return "text/css";
    if (path.find(".js") != std::string::npos) return "application/javascript";
    return "text/html";
}
}

HttpServer::HttpServer(int port) : port_(port) {}

void HttpServer::route(const std::string& method, const std::string& path, Handler handler) {
    routes_[method + " " + path] = std::move(handler);
}

void HttpServer::serveStatic(const std::string& directory) {
    staticDirectory_ = directory;
}

HttpResponse HttpServer::handle(const HttpRequest& request) {
    auto it = routes_.find(request.method + " " + request.path);
    if (it != routes_.end()) {
        return it->second(request);
    }

    if (!staticDirectory_.empty() && request.method == "GET") {
        std::string file = request.path == "/" ? "/index.html" : request.path;
        if (file.find("..") != std::string::npos) {
            return {400, "text/plain", "Bad path"};
        }
        std::ifstream in(staticDirectory_ + file, std::ios::binary);
        if (in) {
            std::ostringstream buffer;
            buffer << in.rdbuf();
            return {200, contentTypeFor(file), buffer.str()};
        }
    }
    return {404, "application/json", "{\"ok\":false,\"message\":\"Not found\"}"};
}

void HttpServer::start() {
#ifdef _WIN32
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);
#endif

    int serverFd = static_cast<int>(socket(AF_INET, SOCK_STREAM, 0));
    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(static_cast<unsigned short>(port_));

    int opt = 1;
    setsockopt(serverFd, SOL_SOCKET, SO_REUSEADDR, reinterpret_cast<const char*>(&opt), sizeof(opt));
    bind(serverFd, reinterpret_cast<sockaddr*>(&address), sizeof(address));
    listen(serverFd, 16);
    std::cout << "Library frontend running at http://127.0.0.1:" << port_ << "\n";

    while (true) {
        int client = static_cast<int>(accept(serverFd, nullptr, nullptr));
        if (client < 0) {
            continue;
        }
        char buffer[8192]{};
        int received = recv(client, buffer, sizeof(buffer) - 1, 0);
        if (received <= 0) {
            closeSocket(client);
            continue;
        }

        std::string raw(buffer, received);
        std::istringstream stream(raw);
        HttpRequest request;
        stream >> request.method >> request.path;
        size_t headerEnd = raw.find("\r\n\r\n");
        if (headerEnd != std::string::npos) {
            request.body = raw.substr(headerEnd + 4);
        }

        HttpResponse response = handle(request);
        std::ostringstream out;
        out << "HTTP/1.1 " << response.status << " " << reason(response.status) << "\r\n"
            << "Content-Type: " << response.contentType << "\r\n"
            << "Access-Control-Allow-Origin: *\r\n"
            << "Content-Length: " << response.body.size() << "\r\n"
            << "Connection: close\r\n\r\n"
            << response.body;
        std::string payload = out.str();
        send(client, payload.c_str(), static_cast<int>(payload.size()), 0);
        closeSocket(client);
    }
}
