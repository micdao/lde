#include "net.hpp"

#include <array>
#include <cstring>
#include <iostream>
#include <string>
#include <thread>

namespace {

// Feinman

constexpr unsigned short kPort = 8765;
constexpr const char* kHost = "127.0.0.1";

bool send_all(socket_t socket_fd, const std::string& payload) {
    size_t total_sent = 0;

    while (total_sent < payload.size()) {
        const int sent = send(
            socket_fd,
            payload.data() + total_sent,
            static_cast<int>(payload.size() - total_sent),
            0);
        if (sent <= 0) {
            return false;
        }

        total_sent += static_cast<size_t>(sent);
    }

    return true;
}

void serve_client(socket_t client_socket) {
    std::array<char, 1024> buffer{};
    std::string pending;

    while (true) {
        const int received = recv(client_socket, buffer.data(), static_cast<int>(buffer.size()), 0);
        if (received <= 0) {
            std::cout << "client disconnected\n";
            return;
        }

        pending.append(buffer.data(), static_cast<size_t>(received));

        size_t newline_position = pending.find('\n');
        while (newline_position != std::string::npos) {
            std::string message = pending.substr(0, newline_position);
            if (!message.empty() && message.back() == '\r') {
                message.pop_back();
            }

            pending.erase(0, newline_position + 1);

            if (!message.empty()) {
                const std::string response = net_demo::build_echo_payload(message) + "\n";
                if (!send_all(client_socket, response)) {
                    return;
                }

                std::cout << "echoed: " << response;
            }

            newline_position = pending.find('\n');
        }
    }
}

} // namespace

int main() {
    if (!net_init()) {
        std::cerr << "network initialization failed\n";
        return 1;
    }

    const socket_t server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == INVALID_SOCKET_FD) {
        std::cerr << "socket failed\n";
        net_cleanup();
        return 1;
    }

    int reuse_address = 1;
    setsockopt(
        server_socket,
        SOL_SOCKET,
        SO_REUSEADDR,
        reinterpret_cast<const char*>(&reuse_address),
        sizeof(reuse_address));

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(kPort);
    inet_pton(AF_INET, kHost, &address.sin_addr);

    if (bind(server_socket, reinterpret_cast<const sockaddr*>(&address), sizeof(address)) != 0) {
        std::cerr << "bind failed\n";
        net_close(server_socket);
        net_cleanup();
        return 1;
    }

    if (listen(server_socket, 5) != 0) {
        std::cerr << "listen failed\n";
        net_close(server_socket);
        net_cleanup();
        return 1;
    }

    std::cout << "echo server listening on tcp://" << kHost << ':' << kPort << "\n";

    while (true) {
        sockaddr_in client_address{};
        socklen_t client_length = sizeof(client_address);
        const socket_t client_socket = accept(
            server_socket,
            reinterpret_cast<sockaddr*>(&client_address),
            &client_length);

        if (client_socket == INVALID_SOCKET_FD) {
            std::cerr << "accept failed\n";
            break;
        }

        char client_ip[INET_ADDRSTRLEN]{};
        inet_ntop(AF_INET, &client_address.sin_addr, client_ip, sizeof(client_ip));
        std::cout << "client connected: " << client_ip << ':' << ntohs(client_address.sin_port) << "\n";

        std::thread([client_socket]() {
            serve_client(client_socket);
            net_close(client_socket);
        }).detach();
    }

    net_close(server_socket);
    net_cleanup();
    return 0;
}