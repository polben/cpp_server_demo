#pragma once


#include <boost/beast/http.hpp>


namespace beast = boost::beast;

class HttpMapping {
public:
    HttpMapping() = default;
    virtual ~HttpMapping() = default;


    virtual bool match(const beast::http::request<beast::http::string_body>& request) = 0;
    virtual beast::http::response<beast::http::string_body> 
        respond(const beast::http::request<beast::http::string_body>& request) = 0;
    

};