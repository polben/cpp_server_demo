#include "request_router.h"
#include "favico_mapping.h"
#include "test_mapping.h"
#include "text_mapping.h"
#include <iostream>

RequestRouter::RequestRouter() {
    urlMappings.emplace("/", std::make_unique<TextMapping>(
        "/", "index.html", "text/html"));
    urlMappings.emplace("/css/style.css", std::make_unique<TextMapping>(
        "/css/style.css", "style.css", "text/css"));
    urlMappings.emplace("/js/app.js", std::make_unique<TextMapping>(
        "/js/app.js", "app.js", "text/js"));
    urlMappings.emplace("/api/health", std::make_unique<TestMapping>("/api/health"));
    urlMappings.emplace("/favicon.ico", std::make_unique<FaviconMapping>());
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

    for (const auto& [mapping, mapper] : urlMappings) {
        if (mapper->match(requestUrl)) {
            return mapper->respond(request);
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
