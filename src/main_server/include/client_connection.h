#pragma once


#include "request_router.h"
#include <boost/beast/core/flat_buffer.hpp>
#include <boost/beast/core/tcp_stream.hpp>
#include <boost/beast/http.hpp>

#include <cstdint>
#include <memory>

class ClientProcess {
public:
    ClientProcess(std::unique_ptr<boost::beast::tcp_stream> clientStream);

    void process();

private:
    boost::asio::ip::tcp::endpoint remoteEndpoint;
    std::unique_ptr<boost::beast::tcp_stream> clientStream;

    boost::beast::flat_buffer beastBuffer;
    std::unique_ptr<boost::beast::http::request_parser<boost::beast::http::string_body>> parser;



private:
    bool initialized = false;
    bool terminate = false;
};