import asyncio

from client_server.protocol import build_echo_payload


def format_remote_address(remote_address: object) -> str:
    if isinstance(remote_address, tuple) and len(remote_address) >= 2:
        return f"{remote_address[0]}:{remote_address[1]}"
    return str(remote_address)


async def handle_connection(
    reader: asyncio.StreamReader,
    writer: asyncio.StreamWriter,
) -> None:
    remote_address = format_remote_address(writer.get_extra_info("peername"))
    print(f"client connected: {remote_address}")
    disconnect_logged = False

    try:
        while True:
            data = await reader.readline()
            if not data:
                print(f"client disconnected: {remote_address}")
                disconnect_logged = True
                break

            message = data.decode().rstrip("\r\n")
            if not message:
                continue

            response = build_echo_payload(message)
            writer.write(f"{response}\n".encode())
            await writer.drain()
            print(f"echoed: {response}")
    except (BrokenPipeError, ConnectionResetError, asyncio.IncompleteReadError):
        if not disconnect_logged:
            print(f"client disconnected: {remote_address}")
    finally:
        writer.close()
        try:
            await writer.wait_closed()
        except (BrokenPipeError, ConnectionResetError):
            pass


async def main() -> None:
    host = "127.0.0.1"
    port = 8765

    server = await asyncio.start_server(handle_connection, host, port)

    async with server:
        print(f"tcp server listening on tcp://{host}:{port}")
        await asyncio.Future()


if __name__ == "__main__":
    asyncio.run(main())