# Python TCP Client/Server Example

This project is the Python analogue of the neighboring C++ client/server example.

It provides:

- `client_server.server`: a TCP server listening on `127.0.0.1:8765`
- `client_server.client`: an interactive TCP client that sends one line at a time
- `client_server.protocol`: shared echo payload formatting

For each message received, the server responds with JSON containing:

- `received`: the original text
- `length`: the number of characters in the message
- `timestamp`: a UTC timestamp

Example response:

```json
{"received":"hello","length":5,"timestamp":"2026-05-15T12:34:56+00:00"}
```


## Setup

```powershell
python -m venv build/.venv
.\build\.venv\Scripts\Activate.ps1
pip install -r requirements.txt
```

`requirements.txt` installs the project in editable mode and adds `pytest` for the example test.

## Run

Start the server in one terminal:

```powershell
python -m client_server.server
```

Run the client in a second terminal:

```powershell
python -m client_server.client
```

The client opens an interactive prompt. Type a message and press Enter to send it. Type `exit` or `quit` to close the client.

The server stays running, echoes each received line as JSON, logs clients as `ip:port`, and reports both normal client exits and abrupt disconnects.

In VS Code you can also use `Tasks: Run Task` with these tasks:

- `Python: Setup environment`
- `Python: Start TCP server`
- `Python: Run TCP client`
- `Python: Run TCP client 2`

Those tasks run in the integrated terminal and use the project-local virtual environment at `build/.venv`.

## Test

```powershell
pytest
```

The server echoes each message back as JSON with the original text, its length, and a UTC timestamp over a plain TCP connection.