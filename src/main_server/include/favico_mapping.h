#pragma once

#include "file_reader.h"
#include "http_mapping.h"

#include <boost/beast/http.hpp>
#include <filesystem>
#include <fstream>
#include <iterator>


class FaviconMapping : public HttpMapping {
public:
    FaviconMapping() : HttpMapping() {}

    bool match(std::string requestUrl) override {
        return requestUrl == "/favicon.ico";
    }

    beast::http::response<beast::http::string_body> respond(
        const beast::http::request<beast::http::string_body>& request
    ) override {

        beast::http::response<beast::http::string_body> response{
            beast::http::status::ok,
            request.version()
        };

        std::filesystem::path faviconPath =
            std::filesystem::path(FileReader::ProjectRootDirectory()) /
            "src/www/favicon.ico";

        std::ifstream file(faviconPath, std::ios::binary);

        if (!file) {
            response.result(beast::http::status::not_found);
            response.prepare_payload();
            return response;
        }

        response.set(
            beast::http::field::content_type,
            "image/x-icon"
        );

        response.body() = std::string(
            std::istreambuf_iterator<char>(file),
            std::istreambuf_iterator<char>()
        );

        response.prepare_payload();

        return response;
    }
};