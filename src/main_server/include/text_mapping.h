#pragma once

#include "file_reader.h"
#include "http_mapping.h"
#include <boost/beast/http.hpp>
#include <iostream>


class TextMapping : public HttpMapping {
public:
    TextMapping(std::string resourcePath, std::string filePath, std::string contentType) : HttpMapping() {
        this->resourceMapping = resourcePath;
        this->filePath = filePath;
        this->contentType = contentType;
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


        std::string indexHtmlString;
        if(!FileReader::readTextFile(filePath, indexHtmlString)) {
            std::cerr << "[TextMapping::respond] cannot load text resource: " << filePath << std::endl;
        }
        

        response.set(beast::http::field::content_type, contentType);
        response.body() = indexHtmlString;

        response.prepare_payload();

        return response;
    }

private:
    std::string resourceMapping;
    std::string filePath;
    std::string contentType;


};