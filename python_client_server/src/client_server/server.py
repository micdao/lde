import asyncio

from client_server.protocol import build_echo_payload


async def handle_connection(
    reader: asyncio.StreamReader,
    writer: asyncio.StreamWriter,
) -> None:
    remote_address = writer.get_extra_info("peername")
    print(f"client connected: {remote_address}")

    try:
        while True:
            data = await reader.readline()
            if not data:
                break

            message = data.decode().rstrip("\r\n")
            if not message:
                continue

            response = build_echo_payload(message)
            writer.write(f"{response}\n".encode())
            await writer.drain()
            print(f"echoed: {response}")
    finally:
        writer.close()
        await writer.wait_closed()


async def main() -> None:
    host = "127.0.0.1"
    port = 8765

    server = await asyncio.start_server(handle_connection, host, port)

    async with server:
        print(f"tcp server listening on tcp://{host}:{port}")
        await asyncio.Future()


if __name__ == "__main__":
    asyncio.run(main())