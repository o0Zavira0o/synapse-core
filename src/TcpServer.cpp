#include "TcpServer.hpp"
#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <sys/epoll.h>
#include <algorithm>

#define MAX_EVENTS 1000
#define BUFFER_SIZE 4096

namespace Synapse {

    TcpServer::TcpServer(int port, OnMessageCallback callback) 
        : port(port), on_message(std::move(callback)), running(false) {
        
        // 1. Create Socket
        server_fd = socket(AF_INET, SOCK_STREAM, 0);
        if (server_fd == -1) {
            throw std::runtime_error("Failed to create socket");
        }

        // 2. Bind to Port
        sockaddr_in server_addr{};
        server_addr.sin_family = AF_INET;
        server_addr.sin_addr.s_addr = INADDR_ANY; // Listen on 0.0.0.0
        server_addr.sin_port = htons(port);

        // Allow restarting immediately after crash (SO_REUSEADDR)
        int opt = 1;
        setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

        if (bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
            throw std::runtime_error("Failed to bind to port " + std::to_string(port));
        }

        // 3. Setup Epoll
        epoll_fd = epoll_create1(0);
        if (epoll_fd == -1) {
            throw std::runtime_error("Failed to create epoll instance");
        }
    }

    TcpServer::~TcpServer() {
        stop();
        if (server_fd != -1) close(server_fd);
        if (epoll_fd != -1) close(epoll_fd);
    }

    void TcpServer::set_nonblocking(int socket_fd) {
        int flags = fcntl(socket_fd, F_GETFL, 0);
        fcntl(socket_fd, F_SETFL, flags | O_NONBLOCK);
    }

    void TcpServer::start() {
        if (running) return;

        // Listen
        if (listen(server_fd, SOMAXCONN) == -1) {
            throw std::runtime_error("Failed to listen on socket");
        }

        // Add server socket to epoll to accept new connections
        epoll_event event{};
        event.events = EPOLLIN; // We want to read
        event.data.fd = server_fd;
        if (epoll_ctl(epoll_fd, EPOLL_CTL_ADD, server_fd, &event) == -1) {
            throw std::runtime_error("Failed to add server socket to epoll");
        }

        running = true;
        std::cout << "[NET] TCP Server listening on port " << port << " (Epoll mode)" << std::endl;

        // Run the loop in a separate thread so main logic isn't blocked
        server_thread = std::thread(&TcpServer::event_loop, this);
    }

    void TcpServer::stop() {
        running = false;
        if (server_thread.joinable()) {
            server_thread.join();
        }
    }

    void TcpServer::event_loop() {
        epoll_event events[MAX_EVENTS];

        while (running) {
            // Wait for events (timeout 100ms so we can check 'running' flag)
            int n = epoll_wait(epoll_fd, events, MAX_EVENTS, 100);

            for (int i = 0; i < n; ++i) {
                if (events[i].data.fd == server_fd) {
                    // --- NEW CONNECTION ---
                    sockaddr_in client_addr{};
                    socklen_t client_len = sizeof(client_addr);
                    int client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &client_len);
                    
                    if (client_fd == -1) continue;

                    set_nonblocking(client_fd);
                    
                    epoll_event event{};
                    event.events = EPOLLIN | EPOLLET; // Edge Triggered mode
                    event.data.fd = client_fd;
                    epoll_ctl(epoll_fd, EPOLL_CTL_ADD, client_fd, &event);
                    
                    // std::cout << "[NET] New connection: " << client_fd << std::endl;

                } else {
                    // --- DATA RECEIVED ---
                    int client_fd = events[i].data.fd;
                    char buffer[BUFFER_SIZE];
                    std::memset(buffer, 0, BUFFER_SIZE);

                    ssize_t bytes_read = read(client_fd, buffer, BUFFER_SIZE - 1);

                    if (bytes_read <= 0) {
                        // Disconnected
                        close(client_fd);
                        epoll_ctl(epoll_fd, EPOLL_CTL_DEL, client_fd, nullptr);
                    } else {
                        // Process Data
                        std::string request(buffer);
                        // Remove newlines
                        request.erase(std::remove(request.begin(), request.end(), '\n'), request.end());
                        
                        // Callback to Logic Layer
                        std::string response = on_message(request);
                        
                        // Send Response
                        send(client_fd, response.c_str(), response.size(), 0);
                        send(client_fd, "\n", 1, 0);
                    }
                }
            }
        }
    }

} // namespace Synapse