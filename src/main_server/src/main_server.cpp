#include "main_server.h"

#include <asio/error_code.hpp>
#include <asio/io_context.hpp>
#include <asio/ip/address.hpp>
#include <asio/ip/tcp.hpp>
#include <asio/read_until.hpp>
#include <asio/write.hpp>
#include <boost/asio/error.hpp>
#include <boost/asio/ip/tcp.hpp>
#include <boost/beast/core/error.hpp>
#include <boost/beast/core/flat_buffer.hpp>
#include <boost/beast/core/tcp_stream.hpp>
#include <boost/beast/http/error.hpp>
#include <boost/beast/http/impl/read.hpp>
#include <boost/beast/http/impl/write.hpp>
#include <boost/beast/http/message_fwd.hpp>
#include <boost/beast/http/status.hpp>
#include <boost/beast/http/string_body_fwd.hpp>
#include <boost/system/detail/error_code.hpp>
#include <boost/system/system_error.hpp>
#include <chrono>
#include <exception>
#include <iostream>
#include <memory>
#include <thread>
#include <boost/beast.hpp>

#include "client_connection.h"
#include "request_router.h"




MainServer::MainServer(boost::asio::io_context& ioContext, int numThreads) : ioContext(ioContext)
{
    this->requestRouter = std::make_unique<RequestRouter>();

    serverInitialized = false;

    tcpAcceptor = std::make_unique<boost::asio::ip::tcp::acceptor>(
        ioContext
    );


    tcpAcceptor->open(tcp::v4());

    try{
        tcpAcceptor->bind({
            boost::asio::ip::make_address("127.0.0.1"),
            8080
        });
        tcpAcceptor->listen();

        serverInitialized = true;
        this->numThreads = numThreads;
        this->clientProcesses = std::make_unique<std::unique_ptr<ClientProcess>[]>(maxClients);
        this->numClientProcesses.store(0);


    } catch (std::exception& startupException) {
        std::cout << "error when binding tcp acceptor: " << startupException.what() << std::endl;
    }

    return;
};

void MainServer::spin()
{
    if (!serverInitialized) {
        std::cerr << "[MainServer::spin] server not initialized" << std::endl;
        return; 
    }


    if (serverStarted) {
        std::cerr << "[MainServer::spin] server already started" << std::endl;
        return; 
    }

    clientHandlerThread = std::thread(&MainServer::handleClients, this);

    std::cout << "[MainServer::spin] waiting for incoming connections..." << std::endl;

    while (!serverShutdown)
    {
        try
        {
            boost::asio::ip::tcp::socket connection = tcpAcceptor->accept();

            {

                auto stream = std::make_unique<beast::tcp_stream>(
                    std::move(connection)
                );

                std::cout << "[MainServer::spin] connecting: " << stream->socket().remote_endpoint() << std::endl;

                const int index = numClientProcesses.load(std::memory_order_relaxed);

                if (index >= maxClients) {
                    std::cerr << "maximum number of clients reached" << std::endl;
                    continue;
                }

                clientProcesses[index] =
                    std::make_unique<ClientProcess>(std::move(stream));

                // Publish the newly initialized element.
                numClientProcesses.fetch_add(1, std::memory_order_release);

            }
        }
        catch (const boost::system::system_error& e)
        {
            if(e.code() == boost::asio::error::interrupted){
                std::cout << "[MainServer::spin] server shutdown requested, not accepting new connections" << std::endl;
            } else {
                std::cerr << "[MainServer::spin] connection exception: " << e.what() << std::endl;
            }

            break;
        }
    }

    bool gracefulExit = true;

    if(clientHandlerThread.joinable()) {
        clientHandlerThread.join();
    } else {
        std::cerr << "[MainServer::stop] unable to join the client handler thread" << std::endl;
        gracefulExit = false;
    }

    // Interrupt the accept operation.
    try {
        tcpAcceptor->close();
    } catch (boost::system::error_code& closeError) {
        std::cerr << "failed to close acceptor gracefully" << std::endl;
        gracefulExit = false;
    }

    if (gracefulExit) {
        std::cout << "[MainServer::spin] exiting cleanly" << std::endl;
    } else {
        std::cout << "[MainServer::spin] exiting with error" << std::endl;
    }
}

void MainServer::handleClients() {

    if (numThreads <= 0) {
        std::cerr << "[MainServer::handleClients] threads to work with is nonpositive" << std::endl;
        return;
    }

    while (!serverShutdown) {
        bool workPerformed = false;

        int numProcesses = numClientProcesses.load();

        for(int i = 0; i < numProcesses; i++) {
            clientProcesses[i]->process();
        }

        if(!workPerformed) {
            std::this_thread::sleep_for(std::chrono::milliseconds(1000));
            std::cout << "no client work performed, clients: " << numProcesses << std::endl;
        }
    }

    std::cout << "[MainServer::handleClients] exiting client handler thread" << std::endl;

}

void MainServer::requestStop() {
    std::cout << "[MainServer::requestStop] terminating server..." << std::endl;
    serverShutdown = true;
}