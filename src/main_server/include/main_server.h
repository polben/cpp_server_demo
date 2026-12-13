#pragma once

#include "client_connection.h"
#include "request_router.h"
#include <atomic>
#include <boost/asio/ip/tcp.hpp>
#include <boost/beast/core/tcp_stream.hpp>
#include <memory>
#include <boost/beast.hpp>
#include <mutex>
#include <thread>
#include <unordered_map>
#include <vector>

namespace beast = boost::beast;

using tcp = boost::asio::ip::tcp;



class MainServer{

public:
    MainServer(boost::asio::io_context& ioContext, int numThreads = 1);

    void spin();
    void requestStop();

private:
    void connectionThread(int clientID, std::shared_ptr<beast::tcp_stream> clientStream);
    void send_response(tcp::socket& socket, beast::http::status status, std::string body, std::string content_type = "text/html");
    void dropClient(int clientId);
    void handleClients();

private:
    boost::asio::io_context& ioContext;
    std::unique_ptr<tcp::acceptor> tcpAcceptor;
    bool serverInitialized = false;
    bool serverStarted = false;
    bool serverShutdown = false;
    int numThreads = 0;

    std::unique_ptr<RequestRouter> requestRouter;

    std::unique_ptr<std::unique_ptr<ClientProcess>[]> clientProcesses;
    mutable std::mutex clientArrayMutex;
    std::atomic<int> numClientProcesses{0};
    int maxClients = 1024;

    //std::vector<std::unique_ptr<ClientProcess>> clientProcesses;

    std::thread clientHandlerThread;
};