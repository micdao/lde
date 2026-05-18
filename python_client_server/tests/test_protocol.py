import json

from client_server import build_echo_payload


def test_build_echo_payload_returns_expected_shape() -> None:
    payload = json.loads(build_echo_payload("hello"))

    assert payload["received"] == "hello"
    assert payload["length"] == 5
    assert payload["timestamp"].endswith("+00:00")