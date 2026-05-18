# C++ Client/Server Example

This project is the C++ analogue of the neighboring Python client/server example.

It provides:

- `echo_server`: a TCP server listening on `127.0.0.1:8765`
- `echo_client`: an interactive TCP client that sends one line at a time
- `net_demo`: a small cross-platform socket wrapper plus shared echo payload formatting
- `socket_example`: the original minimal socket creation example

For each message received, the server responds with JSON containing:

- `received`: the original text
- `length`: the number of characters in the message
- `timestamp`: a UTC timestamp

Example response:

```json
{"received":"hello","length":5,"timestamp":"2026-05-15T12:34:56+00:00"}
```

## Build

If `cmake` is already on your `PATH`, from the project root run:

```powershell
cmake -S . -B build
cmake --build build --config Debug
```

On this Windows setup, the verified CMake executable is:

```powershell
& "C:\Program Files\Microsoft Visual Studio\2022\Professional\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe" -S . -B build
& "C:\Program Files\Microsoft Visual Studio\2022\Professional\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe" --build build --config Debug
```

## Run

Start the server in one terminal:

```powershell
.\build\Debug\echo_server.exe
```

Run the client in a second terminal:

```powershell
.\build\Debug\echo_client.exe
```

In VS Code you can also use `Tasks: Run Task` with these tasks:

- `C++: Start echo server`
- `C++: Run echo client`
- `C++: Run echo client 2`

The client opens an interactive prompt.

- Type a message and press Enter to send it.
- Type `exit` or `quit` to close the client.
- Empty lines are ignored.

The server stays running and echoes each received line as JSON.

## Test

Run the unit tests with:

```powershell
ctest --test-dir build --build-config Debug --output-on-failure
```

If `ctest` is not on your `PATH`, use:

```powershell
& "C:\Program Files\Microsoft Visual Studio\2022\Professional\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\ctest.exe" --test-dir build --build-config Debug --output-on-failure
```

## Files

- `src/echo_server.cpp`: TCP echo server
- `src/echo_client.cpp`: interactive TCP client
- `src/net_demo.cpp`: socket helper implementation and JSON payload builder
- `include/net.hpp`: public networking API
- `tests/test_net.cpp`: Catch2 tests for socket creation and payload shape
