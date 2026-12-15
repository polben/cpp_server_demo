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

    bool match(const beast::http::request<beast::http::string_body>& request) override {
        // Only handle GET requests.
        if (request.method() != beast::http::verb::get) {
            return false;
        }

        const std::string target(request.target());

        // Only accept origin-form request targets.
        if (target.empty() || target[0] != '/') {
            return false;
        }

        // Reject malformed URL targets.
        if (target.find('#') != std::string::npos) {
            return false;
        }

        // Strip query parameters.
        const std::string path = target.substr(0, target.find('?'));

        if (target == "/favicon.ico") {
            return true;
        } else {
            return false;
        }
    }

    beast::http::response<beast::http::string_body> 
        respond(const beast::http::request<beast::http::string_body>& request) override {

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