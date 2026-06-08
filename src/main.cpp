#include "Server.hpp"
#include <iostream>

int main()
{
    try
    {
        Server server(8080);

        // GET route
        server.getRouter().get("/hello", [](HttpRequest& req)
        {
            HttpResponse res;
            res.statusCode = 200;
            res.body = "Hello World from C++ server!";
            res.setText();
            return res;
        });

        // GET route 2
        server.getRouter().get("/ping", [](HttpRequest& req)
        {
            HttpResponse res;
            res.statusCode = 200;
            res.body = "pong";
            res.setText();
            return res;
        });

        // POST route
        server.getRouter().post("/echo", [](HttpRequest& req)
        {
            HttpResponse res;
            res.statusCode = 200;
            res.body = req.body; // echoes request body
            res.setText();
            return res;
        });

        std::cout << "Starting server...\n";
        server.start();
    }
    catch (const std::exception& e)
    {
        std::cerr << "Server error: " << e.what() << std::endl;
    }

    return 0;
}