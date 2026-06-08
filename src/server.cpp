#include "Server.hpp"

#include <iostream>
#include <sstream>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <cstring>

Server::Server(int port)
    : port(port), serverSocket(-1)
{
    createSocket();
    bindSocket();
    listenForConnections();
}

Server::~Server()
{
    if (serverSocket != -1)
    {
        close(serverSocket);
    }
}

Router& Server::getRouter()
{
    return router;
}

void Server::start()
{
    std::cout << "Server running on port " << port << std::endl;

    while (true)
    {
        sockaddr_in clientAddr{};
        socklen_t clientLen = sizeof(clientAddr);

        int clientSocket = accept(serverSocket,
                                  (sockaddr*)&clientAddr,
                                  &clientLen);

        if (clientSocket < 0)
        {
            std::cerr << "Failed to accept client\n";
            continue;
        }

        handleClient(clientSocket);
        close(clientSocket);
    }
}

void Server::createSocket()
{
    serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (serverSocket < 0)
    {
        throw std::runtime_error("Failed to create socket");
    }

    int opt = 1;
    setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
}

void Server::bindSocket()
{
    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(port);

    if (bind(serverSocket,
             (sockaddr*)&serverAddr,
             sizeof(serverAddr)) < 0)
    {
        throw std::runtime_error("Bind failed");
    }
}

void Server::listenForConnections()
{
    if (listen(serverSocket, 10) < 0)
    {
        throw std::runtime_error("Listen failed");
    }
}

void Server::handleClient(int clientSocket)
{
    char buffer[4096];
    memset(buffer, 0, sizeof(buffer));

    int bytesRead = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);

    if (bytesRead <= 0)
    {
        return;
    }

    std::string rawRequest(buffer);

    HttpRequest request = parseRequest(rawRequest);

    HttpResponse response = router.route(request);

    sendResponse(clientSocket, response);
}

HttpRequest Server::parseRequest(const std::string& rawRequest)
{
    HttpRequest req;

    std::istringstream stream(rawRequest);
    std::string line;

    // ---- Request Line ----
    std::getline(stream, line);

    std::istringstream requestLine(line);
    std::string methodStr;

    requestLine >> methodStr >> req.path >> req.version;

    req.method = stringToMethod(methodStr);

    // ---- Headers ----
    while (std::getline(stream, line) && line != "\r")
    {
        auto pos = line.find(":");
        if (pos != std::string::npos)
        {
            std::string key = line.substr(0, pos);
            std::string value = line.substr(pos + 1);

            // trim spaces + \r
            if (!value.empty() && value.back() == '\r')
                value.pop_back();

            if (!value.empty() && value[0] == ' ')
                value.erase(0, 1);

            req.headers[key] = value;
        }
    }

    // ---- Body ----
    std::string body;
    while (std::getline(stream, line))
    {
        body += line + "\n";
    }

    req.body = body;

    return req;
}

void Server::sendResponse(int clientSocket,
                          const HttpResponse& response)
{
    std::string raw = response.toString();

    send(clientSocket,
         raw.c_str(),
         raw.size(),
         0);
}