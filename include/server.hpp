#pragma once

#include "Router.hpp"

#include <string>

class Server
{
private:
    int port;
    int serverSocket;

    Router router;

public:
    explicit Server(int port);

    ~Server();

    Router& getRouter();

    void start();

private:
    void createSocket();

    void bindSocket();

    void listenForConnections();

    void handleClient(int clientSocket);

    HttpRequest parseRequest(const std::string& rawRequest);

    void sendResponse(int clientSocket,
                      const HttpResponse& response);
};