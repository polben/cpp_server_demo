#include "request_router.h"
#include "favicon_mapping.h"
#include "browser_mapping.h"
#include <iostream>

RequestRouter::RequestRouter() {
    urlMappings.push_back(std::make_unique<TextMapping>());
    urlMappings.push_back(std::make_unique<FaviconMapping>());
}

RequestRouter& RequestRouter::getInstance() {
    static RequestRouter instance;
    return instance;
}

std::optional<beast::http::response<beast::http::string_body>>
RequestRouter::route(
    const beast::http::request<beast::http::string_body>& request
) {
    namespace http = beast::http;

    std::string requestUrl(request.target());

    for (const auto& mapping : urlMappings) {
        if (mapping->match(request)) {
            return mapping->respond(request);
        }
    }

    // Route not found.
    http::response<http::string_body> response{
        http::status::not_found,
        request.version()
    };

    std::cout << "not found: " << request.base() << std::endl;

    response.set(http::field::content_type, "text/plain");
    response.body() = "404 Not Found";
    response.prepare_payload();
    response.keep_alive(false);

    return response;
}
