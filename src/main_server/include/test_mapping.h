#pragma once

#include "http_mapping.h"
#include <boost/beast/http.hpp>


class TestMapping : public HttpMapping {
public:
    TestMapping(std::string resourcePath) : HttpMapping() {
        this->resourceMapping = resourcePath;
    };

    bool match(std::string requestUrl) override {
        return requestUrl == resourceMapping;
    }



    beast::http::response<beast::http::string_body> respond(
        const beast::http::request<beast::http::string_body>& request
    ) override {

        beast::http::response<beast::http::string_body> response{
            beast::http::status::ok,
            request.version()
        };
        
        response.set(beast::http::field::content_type, "text/html");
        response.body() = "";

        response.prepare_payload();

        return response;
    }

private:
    std::string resourceMapping;


};