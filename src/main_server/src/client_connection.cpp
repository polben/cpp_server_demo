#include "client_connection.h"
#include "request_router.h"
#include <boost/beast/http.hpp>
#include <boost/beast/http/error.hpp>
#include <boost/beast/http/message_fwd.hpp>
#include <boost/beast/http/string_body_fwd.hpp>
#include <iostream>


ClientProcess::ClientProcess(std::unique_ptr<boost::beast::tcp_stream> clientStream) {

    
    try {
        this->remoteEndpoint = clientStream->socket().remote_endpoint();
    } catch (std::exception& e) {
        std::cerr << "failed to get remote endpoint: " << e.what() << std::endl;
        return;
    }

    // enable non-blocking socket operations
    clientStream->socket().non_blocking(true);
    this->clientStream = std::move(clientStream);
    parser = std::make_unique<boost::beast::http::request_parser<boost::beast::http::string_body>>();
    parser->body_limit(1024 * 1024);


    initialized = true;
    terminate = false;
}

void ClientProcess::process() {
    
    if (!initialized) {
        std::cerr << "[ClientProcess::process] client process not initialized" << std::endl;
        terminate = true;
        return;
    }

    if (terminate) {
        return;
    }


    boost::system::error_code readError;

    // non-atomic, if data is read by other thread this blocks
    auto prepared = beastBuffer.prepare(1024 * 8);

    std::size_t bytesRead = clientStream->socket().read_some(prepared, readError);

    if (readError) {

        if (readError == boost::asio::error::would_block ||
            readError == boost::asio::error::try_again) {
            // no data available, try again next process() call
            return;
        }

        if (readError == boost::asio::error::eof) {
            std::cout << "[ClientProcess::process]: client disconnected" << std::endl;
        } else {
            std::cerr << "[ClientProcess::process]: read error in client stream: " << readError.message() << std::endl;
        }

        terminate = true;
        return;
    }

    beastBuffer.commit(bytesRead);

    while(beastBuffer.size() > 0) {
        boost::system::error_code parseError;

        std::size_t consumed = parser->put(
            beastBuffer.data(),
            parseError
        );

        beastBuffer.consume(consumed);

        if (parseError) {
            if(parseError == boost::beast::http::error::need_more) {
                return;
            } else {
                std::cerr << "HTTP parsing error: "
                        << parseError.message() << std::endl;

                terminate = true;
                return;
            }
        }

        if (parser->is_done()) {

            boost::beast::http::request<boost::beast::http::string_body> request = parser->release();

            //std::cout << "incoming request:" << std::endl;
            //std::cout << "base'" <<request.base() << "'" << std::endl;
            //std::cout << "body'"<< request.body() << "'" << std::endl;

            if(!request.keep_alive()){
                std::cout << "got a not-keep-alive request" << std::endl;
            }

            const std::optional<boost::beast::http::response<boost::beast::http::string_body>> httpResponse = RequestRouter::getInstance().route(request);

            if (httpResponse.has_value()) {

                boost::system::error_code writeError;

                boost::beast::http::write(
                    *clientStream,
                    *httpResponse,
                    writeError
                );

                if (writeError) {
                    std::cerr << "[ClientProcess::process]: write response error" << writeError.message() << std::endl;

                    terminate = true;
                    return;
                }
            }
            
            // reset parser for next message
            parser = std::make_unique<boost::beast::http::request_parser<boost::beast::http::string_body>>();
            parser->body_limit(1024 * 1024);

            continue;
        } else {
            std::cerr << "invalid state in http parsing" << std::endl;
            terminate = true;
            break;
        }
    }
}