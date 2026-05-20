#include "net.hpp"

#include <array>
#include <iostream>
#include <string>

class FooBar {
public:
    FooBar() = default;
    ~FooBar() = default;

    FooBar(const FooBar& other) = default;
    FooBar& operator=(const FooBar& other) = default;

    FooBar(FooBar&& other) noexcept = default;
    FooBar& operator=(FooBar&& other) noexcept = default;
};

namespace {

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

bool receive_line(socket_t socket_fd, std::string& line) {
    std::array<char, 1024> buffer{};
    line.clear();

    while (true) {
        const int received = recv(socket_fd, buffer.data(), static_cast<int>(buffer.size()), 0);
        if (received <= 0) {
            return false;
        }

        for (int index = 0; index < received; ++index) {
            const char current = buffer[static_cast<size_t>(index)];
            if (current == '\n') {
                return true;
            }

            if (current != '\r') {
                line.push_back(current);
            }
        }
    }
}

} // namespace

int main() {
    if (!net_init()) {
        std::cerr << "network initialization failed\n";
        return 1;
    }

    const socket_t client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (client_socket == INVALID_SOCKET_FD) {
        std::cerr << "socket failed\n";
        net_cleanup();
        return 1;
    }

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(kPort);
    inet_pton(AF_INET, kHost, &address.sin_addr);

    if (connect(client_socket, reinterpret_cast<const sockaddr*>(&address), sizeof(address)) != 0) {
        std::cerr << "connect failed\n";
        net_close(client_socket);
        net_cleanup();
        return 1;
    }

    std::cout << "connected to tcp://" << kHost << ':' << kPort << "\n";
    std::cout << "type a message and press Enter; type 'exit' or 'quit' to stop\n";

    std::string message;
    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, message)) {
            break;
        }

        if (message == "exit" || message == "quit") {
            std::cout << "closing client\n";
            break;
        }

        if (message.empty()) {
            continue;
        }

        if (!send_all(client_socket, message + "\n")) {
            std::cerr << "send failed\n";
            break;
        }

        std::cout << "> " << message << "\n";

        std::string response;
        if (!receive_line(client_socket, response)) {
            std::cerr << "receive failed\n";
            break;
        }

        std::cout << "< " << response << "\n";
    }

    net_close(client_socket);
    net_cleanup();
    return 0;
}