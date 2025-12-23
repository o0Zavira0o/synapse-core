/**
 * @file TcpServer.hpp
 * @brief High-performance non-blocking TCP server using Linux epoll.
 */

#ifndef SYNAPSE_TCP_SERVER_HPP
#define SYNAPSE_TCP_SERVER_HPP

#include <string>
#include <functional>
#include <vector>
#include <thread>
#include <atomic>

namespace Synapse {

    class TcpServer {
    public:
        // Callback function: Defines how to process an incoming message
        using OnMessageCallback = std::function<std::string(const std::string&)>;

        TcpServer(int port, OnMessageCallback callback);
        ~TcpServer();

        // Starts the listening process (Non-blocking start)
        void start();
        
        // Stops the server and cleans up resources
        void stop();

    private:
        // Main loop that handles and dispatches network events
        void event_loop();
        
        // Configures the specified socket to Non-blocking mode
        void set_nonblocking(int socket_fd);

        int server_fd;            // Server socket file descriptor
        int epoll_fd;             // epoll instance file descriptor
        int port;
        
        OnMessageCallback on_message;
        
        std::atomic<bool> running;
        std::thread server_thread;
    };

} // namespace Synapse

#endif // SYNAPSE_TCP_SERVER_HPP