#pragma once

#include <string>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>

using socket_t = SOCKET;
constexpr socket_t INVALID_SOCKET_FD = INVALID_SOCKET;

inline bool net_init() {
    WSADATA wsa_data;
    return WSAStartup(MAKEWORD(2, 2), &wsa_data) == 0;
}

inline void net_cleanup() {
    WSACleanup();
}

inline int net_close(socket_t socket_fd) {
    return closesocket(socket_fd);
}
#else
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>

using socket_t = int;
constexpr socket_t INVALID_SOCKET_FD = -1;

inline bool net_init() {
    return true;
}

inline void net_cleanup() {
}

inline int net_close(socket_t socket_fd) {
    return close(socket_fd);
}
#endif

namespace net_demo {

bool can_create_socket();
std::string build_echo_payload(const std::string& message);

} // namespace net_demo