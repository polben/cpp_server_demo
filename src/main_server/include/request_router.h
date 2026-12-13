#pragma once

#include <boost/beast.hpp>

namespace beast = boost::beast;

class RequestRouter {
public:
    RequestRouter();

    static std::optional<boost::beast::http::response<boost::beast::http::string_body>> 
        route(const beast::http::request<beast::http::string_body>& request);

};