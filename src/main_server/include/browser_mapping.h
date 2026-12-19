#pragma once

#include "file_reader.h"
#include "http_mapping.h"
#include <boost/beast/http.hpp>
#include <boost/beast/http/field.hpp>
#include <boost/beast/http/message_fwd.hpp>
#include <boost/beast/http/status.hpp>
#include <boost/beast/http/string_body_fwd.hpp>
#include <iostream>
#include <unordered_map>


class TextMapping : public HttpMapping {
public:
    TextMapping() : HttpMapping() {
    };

    bool match(
        const beast::http::request<beast::http::string_body>& request
    ) override
    {
        // Only handle GET requests.
        if (request.method() != beast::http::verb::get) {
            return false;
        }

        const std::string target(request.target());

        // Only accept origin-form request targets.
        if (target.empty()) {
            return false;
        }

        // Reject malformed URL targets.
        if (target.find('#') != std::string::npos) {
            return false;
        }

        // Strip query parameters.
        const std::string path = target.substr(0, target.find('?'));

        // Reject directory traversal.
        if (path.find("..") != std::string::npos) {
            return false;
        }

        if(request.target() == "/") {
            return true;
        }

        if(request.target() == "/api/health") {
            return true;
        }

        return FileReader::pathExists(path);
    }

    beast::http::response<beast::http::string_body> 
        handleHealthCheck(const beast::http::request<beast::http::string_body>& request) {
        beast::http::response<boost::beast::http::string_body> response;
        response.version(request.version());

        response.result(beast::http::status::ok);
        response.body() = "health api ok";
        response.set(beast::http::field::content_type, getContentType("text/plain"));

        response.prepare_payload();

        return response;
    };

    beast::http::response<beast::http::string_body> 
        respond(const beast::http::request<beast::http::string_body>& request) override {

        std::string webTarget = request.target();
        if(webTarget == "/") {
            webTarget = "/index.html";
        }

        if(webTarget == "/api/health") {
            return handleHealthCheck(request);
        }


        beast::http::response<boost::beast::http::string_body> response;
        response.version(request.version());

        const auto& it = loadedResources.find(webTarget);

        if (it == loadedResources.end() || true /*always read never buffer*/) {
            std::string textResource;

            if (!FileReader::readTextFile(webTarget, textResource)) {
                std::cerr << "[TextMapping::respond]: unable to load resource: " << request.target() << std::endl;
            } else {
                loadedResources[webTarget] = std::move(textResource);
            }
        }

        const auto& contentIt = loadedResources.find(webTarget);

        if (contentIt == loadedResources.end()) {
            response.result(beast::http::status::not_found);
            response.body() = "resource not found: " + webTarget;
            response.set(beast::http::field::content_type, "text/plain");
        } else {
            response.result(beast::http::status::ok);
            response.body() = contentIt->second;

            std::string contentType = getContentType(webTarget);
            response.set(beast::http::field::content_type, contentType);

        }

        response.prepare_payload();

        return response;
    }

private:
    std::string getContentType(const std::string& requestMapping) {
        if (requestMapping.find(".html") != std::string::npos) {
            return "text/html";
        } else if (requestMapping.find(".css") != std::string::npos) {
            return "text/css";
        } else if (requestMapping.find(".js") != std::string::npos) {
            return "application/javascript";
        }

        return "text/plain";
    }


    std::unordered_map<std::string, std::string> loadedResources;
};