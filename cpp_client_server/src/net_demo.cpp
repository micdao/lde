#include "net.hpp"

#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

namespace {

// Feynman

std::string escape_json(const std::string& value) {
    std::ostringstream escaped;

    for (const char character : value) {
        switch (character) {
        case '\\':
            escaped << "\\\\";
            break;
        case '"':
            escaped << "\\\"";
            break;
        case '\n':
            escaped << "\\n";
            break;
        case '\r':
            escaped << "\\r";
            break;
        case '\t':
            escaped << "\\t";
            break;
        default:
            escaped << character;
            break;
        }
    }

    return escaped.str();
}

std::string utc_timestamp() {
    const auto now = std::chrono::system_clock::now();
    const std::time_t now_time = std::chrono::system_clock::to_time_t(now);

    std::tm utc_time{};
#ifdef _WIN32
    gmtime_s(&utc_time, &now_time);
#else
    gmtime_r(&now_time, &utc_time);
#endif

    std::ostringstream output;
    output << std::put_time(&utc_time, "%Y-%m-%dT%H:%M:%S+00:00");
    return output.str();
}

} // namespace

namespace net_demo {

bool can_create_socket() {
    if (!net_init()) {
        return false;
    }

    const socket_t socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd == INVALID_SOCKET_FD) {
        net_cleanup();
        return false;
    }

    const bool closed = net_close(socket_fd) == 0;
    net_cleanup();
    return closed;
}

std::string build_echo_payload(const std::string& message) {
    std::ostringstream payload;
    payload << "{\"received\":\"" << escape_json(message) << "\",";
    payload << "\"length\":" << message.size() << ",";
    payload << "\"timestamp\":\"" << utc_timestamp() << "\"}";
    return payload.str();
}

} // namespace net_demo