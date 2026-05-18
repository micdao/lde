#include <catch2/catch_test_macros.hpp>

#include "net.hpp"

#include <string>

TEST_CASE("socket can be created with the cross-platform wrapper", "[net]") {
    REQUIRE(net_demo::can_create_socket());
}

TEST_CASE("echo payload matches the python example shape", "[net]") {
    const std::string payload = net_demo::build_echo_payload("hello");

    REQUIRE(payload.find("\"received\":\"hello\"") != std::string::npos);
    REQUIRE(payload.find("\"length\":5") != std::string::npos);
    REQUIRE(payload.find("+00:00\"}") != std::string::npos);
}