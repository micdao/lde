import asyncio
import json


async def main() -> None:
    host = "127.0.0.1"
    port = 8765

    reader, writer = await asyncio.open_connection(host, port)

    try:
        print(f"connected to tcp://{host}:{port}")
        print("type a message and press Enter; type 'exit' or 'quit' to stop")

        while True:
            message = await asyncio.to_thread(input, "> ")
            if message.lower() in {"exit", "quit"}:
                print("closing client")
                break
            if not message:
                continue

            #LDEV_START
            # please place breakpoint here and logic to alter messages before sending to server, e.g.:
            #       ping -> ping_ping_ping
            #LDEV_END

            writer.write(f"{message}\n".encode())
            await writer.drain()
            print(f"> {message}")

            response = await reader.readline()
            if not response:
                print("server closed connection")
                break

            parsed = json.loads(response.decode())
            print(f"< {json.dumps(parsed, indent=2)}")
    finally:
        writer.close()
        await writer.wait_closed()


if __name__ == "__main__":
    asyncio.run(main())