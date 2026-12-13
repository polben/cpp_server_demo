#include "client_connection.h"
#include <iostream>


ClientProcess::ClientProcess(std::unique_ptr<boost::beast::tcp_stream> clientStream) {

    
    try {
        this->cRemoteEndpoint = clientStream->socket().remote_endpoint();
    } catch (std::exception& e) {
        std::cerr << "failed to get remote endpoint: " << e.what() << std::endl;
        return;
    }


    this->cStream = std::move(clientStream);

    cInitialized = true;
    cTerminate = false;
}

void ClientProcess::process() {
    
    if (!cInitialized) {
        std::cerr << "[ClientProcess::process] client process not initialized" << std::endl;
        cTerminate = true;
        return;
    }


}