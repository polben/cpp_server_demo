#pragma once


#include <boost/beast/core/tcp_stream.hpp>

class ClientProcess {
public:
    ClientProcess(std::unique_ptr<boost::beast::tcp_stream> clientStream);

    void process();

private:
    boost::asio::ip::tcp::endpoint cRemoteEndpoint;
    std::unique_ptr<boost::beast::tcp_stream> cStream;

private:
    bool cInitialized = false;
    bool cTerminate = false;
};