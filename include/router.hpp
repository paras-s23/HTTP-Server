#pragma once

#include "Http.hpp"

#include <functional>
#include <unordered_map>

class Router
{
public:
    using Handler = std::function<HttpResponse(HttpRequest&)>;

    void get(const std::string& path, Handler handler)
    {
        getRoutes[path] = handler;
    }

    void post(const std::string& path, Handler handler)
    {
        postRoutes[path] = handler;
    }

    void put(const std::string& path, Handler handler)
    {
        putRoutes[path] = handler;
    }

    void patch(const std::string& path, Handler handler)
    {
        patchRoutes[path] = handler;
    }

    void del(const std::string& path, Handler handler)
    {
        deleteRoutes[path] = handler;
    }

    HttpResponse route(HttpRequest& request)
    {
        switch (request.method)
        {
        case HttpMethod::GET:
            return handle(getRoutes, request);

        case HttpMethod::POST:
            return handle(postRoutes, request);

        case HttpMethod::PUT:
            return handle(putRoutes, request);

        case HttpMethod::PATCH:
            return handle(patchRoutes, request);

        case HttpMethod::DELETE_METHOD:
            return handle(deleteRoutes, request);

        default:
        {
            HttpResponse response;
            response.statusCode = 405;
            response.body = "Method Not Allowed";
            response.setText();
            return response;
        }
        }
    }

private:
    std::unordered_map<std::string, Handler> getRoutes;
    std::unordered_map<std::string, Handler> postRoutes;
    std::unordered_map<std::string, Handler> putRoutes;
    std::unordered_map<std::string, Handler> patchRoutes;
    std::unordered_map<std::string, Handler> deleteRoutes;

    HttpResponse handle(
        std::unordered_map<std::string, Handler>& routes,
        HttpRequest& request)
    {
        auto it = routes.find(request.path);

        if (it == routes.end())
        {
            HttpResponse response;
            response.statusCode = 404;
            response.body = "Not Found";
            response.setText();
            return response;
        }

        return it->second(request);
    }
};