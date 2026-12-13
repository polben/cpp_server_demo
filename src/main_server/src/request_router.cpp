#include "request_router.h"

RequestRouter::RequestRouter() {


};

beast::http::response<beast::http::string_body> RequestRouter::route(const beast::http::request<beast::http::string_body>& request){
    (void) request;
    
    beast::http::response<beast::http::string_body> response;

    response.keep_alive(false);

    return response;
}
