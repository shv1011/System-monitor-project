#include "http_server.h"
#include "system_stats.h"

#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>
#include <fstream>
#include <sstream>

#pragma comment(lib, "ws2_32.lib")

#define PORT 8080

// 📁 Read file helper
std::string readFile(const std::string& path) {
    std::ifstream file(path);
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

void startServer() {
    WSADATA wsa;
    SOCKET server_fd, client_socket;
    sockaddr_in address;
    int addrlen = sizeof(address);

    WSAStartup(MAKEWORD(2, 2), &wsa);

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    bind(server_fd, (sockaddr*)&address, sizeof(address));
    listen(server_fd, 5);

    std::cout << "Server running at http://localhost:8080\n";

    while (true) {
        client_socket = accept(server_fd, (sockaddr*)&address, &addrlen);

        char buffer[30000] = {0};
        recv(client_socket, buffer, sizeof(buffer), 0);

        std::string request(buffer);
        std::string response;

        // 🔍 ROUTING

        if (request.find("GET / ") != std::string::npos ||
            request.find("GET /HTTP") != std::string::npos) {

            std::string html = readFile("web/index.html");

            response =
                "HTTP/1.1 200 OK\r\n"
                "Content-Type: text/html\r\n\r\n" + html;
        }

        else if (request.find("GET /style.css") != std::string::npos) {
            std::string css = readFile("web/style.css");

            response =
                "HTTP/1.1 200 OK\r\n"
                "Content-Type: text/css\r\n\r\n" + css;
        }

        else if (request.find("GET /script.js") != std::string::npos) {
            std::string js = readFile("web/script.js");

            response =
                "HTTP/1.1 200 OK\r\n"
                "Content-Type: application/javascript\r\n\r\n" + js;
        }

        else if (request.find("GET /stats") != std::string::npos) {
            std::string json = getSystemStatsJSON();

            response =
                "HTTP/1.1 200 OK\r\n"
                "Content-Type: application/json\r\n\r\n" + json;
        }

        else {
            response =
                "HTTP/1.1 404 Not Found\r\n"
                "Content-Type: text/plain\r\n\r\n404 Not Found";
        }

        send(client_socket, response.c_str(), response.length(), 0);
        closesocket(client_socket);
    }

    WSACleanup();
}