#pragma once

#include "http_mapping.h"
#include <boost/beast.hpp>

#include <memory>
#include <optional>
#include <string>
#include <unordered_map>

namespace beast = boost::beast;

class RequestRouter {

public:
    // Get the singleton instance.
    static RequestRouter& getInstance();

    // Prevent copying and moving.
    RequestRouter(const RequestRouter&) = delete;
    RequestRouter& operator=(const RequestRouter&) = delete;

    RequestRouter(RequestRouter&&) = delete;
    RequestRouter& operator=(RequestRouter&&) = delete;

    // Route an HTTP request.
    std::optional<beast::http::response<beast::http::string_body>>
        route(const beast::http::request<beast::http::string_body>& request);

private:
    RequestRouter();

    std::unordered_map<std::string, std::unique_ptr<HttpMapping>> urlMappings;
};
