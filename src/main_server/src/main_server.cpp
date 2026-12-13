#include "main_server.h"
#include "client_connection.h"
#include "file_reader.h"
#include "request_router.h"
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

    } catch (std::exception& startupException) {
        std::cout << "error when binding tcp acceptor: " << startupException.what() << std::endl;
    }

};

void MainServer::requestStop() {
    std::cout << "[MainServer::requestStop] terminating server..." << std::endl;
    serverShutdown = true;
}

/*
void MainServer::dropClient(int clientId) {
    std::lock_guard lock(clientMapMutex);

    auto it = clientMap.find(clientId);

    if (it == clientMap.end()) {
        std::cerr << "dropping non existing client-id" << std::endl;
        return;
    }

    try {

        // Explicitly close connection
        it->second->socket().shutdown(
            boost::asio::ip::tcp::socket::shutdown_both
        );

        it->second->socket().close();
    } catch(std::exception& e) {
        std::cout << "failed to gracefully close the client stream [" << clientId << "]: " << e.what();
    }

    clientMap.erase(clientId);
}
*/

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
                std::unique_lock lock(clientVectorMutex);

                auto stream = std::make_unique<beast::tcp_stream>(
                    std::move(connection)
                );

                std::cout << "[MainServer::spin] connecting: " << stream->socket().remote_endpoint() << std::endl;

                clientProcesses.push_back(
                    std::make_unique<ClientProcess>(std::move(stream))
                );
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

        for(const auto& clientProcess : clientProcesses) {

        }


        if(!workPerformed) {
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
    }

    std::cout << "[MainServer::handleClients] exiting client handler thread" << std::endl;

}

/*
void MainServer::connectionThread(int clientID, std::shared_ptr<beast::tcp_stream> clientStream) {

    boost::asio::ip::tcp::endpoint remoteEndpoint;
    
    try {

        try {
            remoteEndpoint = clientStream->socket().remote_endpoint();
        } catch (std::exception& e) {
            std::cerr << "failed to get remote endpoint: " << e.what() << std::endl;
            return;
        }

        beast::flat_buffer buffer;
        beast::http::request<beast::http::string_body> httpRequest;
        beast::error_code streamError;

        while(serverUp) {

            beast::http::read(*clientStream, buffer, httpRequest, streamError);

            if(streamError == boost::beast::http::error::end_of_stream){
                std::cerr << "client forcefully closed connection: " << streamError.message() << std::endl;
                break;
            }

            if(streamError){
                std::cerr << "http read error: " << streamError.message() << std::endl;
                break;
            }

            beast::http::response<beast::http::string_body> response = requestRouter->route(httpRequest);

            if(!serverUp){
                response.keep_alive(false);
            }

            beast::http::write(*clientStream, response);

            if (!httpRequest.keep_alive()) {
                break;
            }
        }

    } catch (const std::exception& e) {
        std::cout << "error occured in connection thread: " << e.what();
    }

    std::cout << "terminating connection: " << remoteEndpoint << std::endl;

    dropClient(clientID);
}

*/