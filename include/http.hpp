#pragma once

#include <string>
#include <unordered_map>

enum class HttpMethod
{
    GET,
    POST,
    PUT,
    PATCH,
    DELETE_METHOD,
    HEAD,
    OPTIONS,
    UNKNOWN
};

inline HttpMethod stringToMethod(const std::string& method)
{
    if (method == "GET") return HttpMethod::GET;
    if (method == "POST") return HttpMethod::POST;
    if (method == "PUT") return HttpMethod::PUT;
    if (method == "PATCH") return HttpMethod::PATCH;
    if (method == "DELETE") return HttpMethod::DELETE_METHOD;
    if (method == "HEAD") return HttpMethod::HEAD;
    if (method == "OPTIONS") return HttpMethod::OPTIONS;

    return HttpMethod::UNKNOWN;
}

inline std::string methodToString(HttpMethod method)
{
    switch (method)
    {
        case HttpMethod::GET:
            return "GET";

        case HttpMethod::POST:
            return "POST";

        case HttpMethod::PUT:
            return "PUT";

        case HttpMethod::PATCH:
            return "PATCH";

        case HttpMethod::DELETE_METHOD:
            return "DELETE";

        case HttpMethod::HEAD:
            return "HEAD";

        case HttpMethod::OPTIONS:
            return "OPTIONS";

        default:
            return "UNKNOWN";
    }
}

class HttpRequest
{
public:
    HttpMethod method = HttpMethod::UNKNOWN;

    std::string path;
    std::string version = "HTTP/1.1";

    std::unordered_map<std::string, std::string> headers;

    std::unordered_map<std::string, std::string> queryParams;

    std::unordered_map<std::string, std::string> pathParams;

    std::string body;

    void clear()
    {
        method = HttpMethod::UNKNOWN;
        path.clear();
        version = "HTTP/1.1";

        headers.clear();
        queryParams.clear();
        pathParams.clear();

        body.clear();
    }
};

class HttpResponse
{
public:
    int statusCode = 200;

    std::unordered_map<std::string, std::string> headers;

    std::string body;

    std::string getStatusMessage() const
    {
        switch (statusCode)
        {
            case 200:
                return "OK";

            case 201:
                return "Created";

            case 202:
                return "Accepted";

            case 204:
                return "No Content";

            case 301:
                return "Moved Permanently";

            case 302:
                return "Found";

            case 304:
                return "Not Modified";

            case 400:
                return "Bad Request";

            case 401:
                return "Unauthorized";

            case 403:
                return "Forbidden";

            case 404:
                return "Not Found";

            case 405:
                return "Method Not Allowed";

            case 409:
                return "Conflict";

            case 415:
                return "Unsupported Media Type";

            case 429:
                return "Too Many Requests";

            case 500:
                return "Internal Server Error";

            case 501:
                return "Not Implemented";

            case 503:
                return "Service Unavailable";

            default:
                return "Unknown";
        }
    }

    std::string toString() const
    {
        std::string response;

        response += "HTTP/1.1 ";
        response += std::to_string(statusCode);
        response += " ";
        response += getStatusMessage();
        response += "\r\n";

        bool hasContentLength = false;

        for (const auto& header : headers)
        {
            if (header.first == "Content-Length")
            {
                hasContentLength = true;
            }

            response += header.first;
            response += ": ";
            response += header.second;
            response += "\r\n";
        }

        if (!hasContentLength)
        {
            response += "Content-Length: ";
            response += std::to_string(body.size());
            response += "\r\n";
        }

        response += "\r\n";
        response += body;

        return response;
    }

    void setHeader(const std::string& key,
                   const std::string& value)
    {
        headers[key] = value;
    }

    void setJson()
    {
        headers["Content-Type"] = "application/json";
    }

    void setText()
    {
        headers["Content-Type"] = "text/plain";
    }

    void clear()
    {
        statusCode = 200;
        headers.clear();
        body.clear();
    }
};