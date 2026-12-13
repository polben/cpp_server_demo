#include "request_router.h"
#include <optional>

RequestRouter::RequestRouter() {


};

std::optional<beast::http::response<beast::http::string_body>> 
    RequestRouter::route(const beast::http::request<beast::http::string_body>& request){
        
    namespace http = beast::http;

    // Route not found.
    http::response<http::string_body> response{
        http::status::not_found,
        request.version()
    };

    response.set(http::field::content_type, "text/plain");
    response.body() = "404 Not Found";
    response.prepare_payload();
    response.keep_alive(false);

    return response;
}
