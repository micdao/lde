import json
from datetime import UTC, datetime


def build_echo_payload(message: str) -> str:
    payload = {
        "received": message,
        "length": len(message),
        "timestamp": datetime.now(UTC).isoformat(),
    }
    return json.dumps(payload)