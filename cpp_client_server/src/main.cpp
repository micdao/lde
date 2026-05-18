#include "net.hpp"

#include <iostream>

int main() {
    if (!net_init()) {
        std::cerr << "network initialization failed\n";
        return 1;
    }

    const socket_t socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd == INVALID_SOCKET_FD) {
        std::cerr << "socket failed\n";
        net_cleanup();
        return 1;
    }

    std::cout << "Socket created cross-platform!\n";

    net_close(socket_fd);
    net_cleanup();
    return 0;
}