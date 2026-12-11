"""Local USB bridge for Maylo's push-to-talk Realtime sketch."""
import argparse
import base64
import binascii
import json
import os
import re
import struct
import sys
import time

RATE = 24000
MIN_INPUT = RATE * 2 // 5
MAX_INPUT = RATE * 2 * 8
MAX_OUTPUT = RATE * 2 * 24
HEADER = struct.Struct("<4sIIB")
ASK, ANSWER = b"MLQ1", b"MLA1"
USB_BLOCK = 2048
ACK = b"\x06"
DEFAULT_MODEL = "gpt-realtime-2.1"


class DemoError(Exception):
    pass


def read_exact(port, size, timeout=4):
    data = bytearray()
    deadline = time.monotonic() + timeout
    while len(data) < size and time.monotonic() < deadline:
        data.extend(port.read(size - len(data)))
    if len(data) != size:
        raise DemoError("Incomplete USB frame")
    return bytes(data)


def read_turn(port):
    """Find the request magic, then consume one bounded little-endian PCM frame."""
    window = bytearray()
    while True:
        byte = port.read(1)
        if not byte:
            window.clear()
            continue
        window.extend(byte)
        if len(window) > 4:
            del window[0]
        if window == ASK:
            break
    tag, ident, size, lang = HEADER.unpack(ASK + read_exact(port, HEADER.size - 4))
    if size % 2 or not MIN_INPUT <= size <= MAX_INPUT or lang not in (0, 1):
        raise DemoError("Invalid USB request")
    return ident, lang, read_exact(port, size)


def write_reply(port, ident, pcm):
    if len(pcm) % 2 or len(pcm) > MAX_OUTPUT:
        raise DemoError("Invalid output size")
    header = HEADER.pack(ANSWER, ident, len(pcm), 0)
    if port.write(header) != len(header):
        raise DemoError("Incomplete USB reply header")
    for offset in range(0, len(pcm), USB_BLOCK):
        part = pcm[offset:offset + USB_BLOCK]
        if port.write(part) != len(part) or read_exact(port, 1, timeout=2) != ACK:
            raise DemoError("Device did not acknowledge USB audio")


def send(ws, kind, **fields):
    ws.send(json.dumps({"type": kind, **fields}))


def recv(ws, deadline):
    remaining = deadline - time.monotonic()
    if remaining <= 0:
        raise TimeoutError
    obj = json.loads(ws.recv(timeout=remaining))
    if obj.get("type") == "error":
        # Never echo server error bodies, user audio or credentials.
        raise DemoError("Realtime rejected the request; check model access and billing")
    return obj


def handle_turn(ws, lang, pcm, seconds=32):
    """Run one Realtime speech-to-speech turn using an already authenticated socket."""
    audio_format = {"type": "audio/pcm", "rate": RATE}
    language = "English" if lang else "Turkish"
    deadline = time.monotonic() + seconds
    send(
        ws, "session.update", session={
            "type": "realtime", "output_modalities": ["audio"],
            "instructions": (
                f"You are Maylo, a small desktop robot. Reply in {language}. "
                "Use one or two short sentences. No external tools or actions."
            ),
            "audio": {
                "input": {"format": audio_format, "turn_detection": None},
                "output": {"format": audio_format, "voice": "marin"}
            }
        }
    )
    while recv(ws, deadline).get("type") != "session.updated":
        pass
    for offset in range(0, len(pcm), 4800):
        encoded = base64.b64encode(pcm[offset:offset + 4800]).decode("ascii")
        send(ws, "input_audio_buffer.append", audio=encoded)
    send(ws, "input_audio_buffer.commit")
    send(ws, "response.create")
    reply = bytearray()
    while True:
        event = recv(ws, deadline)
        kind = event.get("type")
        if kind == "response.output_audio.delta":
            delta = base64.b64decode(event["delta"], validate=True)
            if len(reply) + len(delta) > MAX_OUTPUT:
                raise DemoError("Reply too long for the device")
            reply.extend(delta)
        elif kind == "response.done":
            if event.get("response", {}).get("status") != "completed" or not reply or len(reply) % 2:
                raise DemoError("Realtime did not return complete PCM audio")
            return bytes(reply)


def online_turn(connect, key, model, lang, pcm):
    url = "wss://api.openai.com/v1/realtime?model=" + model
    with connect(url, additional_headers={"Authorization": "Bearer " + key},
                 open_timeout=5, close_timeout=1, max_size=1_048_576) as ws:
        return handle_turn(ws, lang, pcm)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--port", required=True, help="CoreS3 USB serial port")
    parser.add_argument("--model", default=DEFAULT_MODEL)
    args = parser.parse_args()
    key = os.getenv("OPENAI_API_KEY", "").strip()
    if not key or "\r" in key or "\n" in key:
        parser.error("Set OPENAI_API_KEY locally before starting")
    if not re.fullmatch(r"gpt-realtime[A-Za-z0-9.-]*", args.model):
        parser.error("Choose a gpt-realtime model")
    try:
        import serial
        from websockets.exceptions import WebSocketException
        from websockets.sync.client import connect
    except ImportError:
        parser.error("Install voice-bridge/requirements.txt")
    try:
        with serial.Serial(args.port, 921600, timeout=0.15, write_timeout=4) as port:
            print("Maylo bridge ready. Tap Talk on the robot. Ctrl-C to leave.", flush=True)
            while True:
                try:
                    ident, lang, pcm = read_turn(port)
                except DemoError as exc:
                    print(str(exc), file=sys.stderr, flush=True)
                    continue
                try:
                    output = online_turn(connect, key, args.model, lang, pcm)
                except (DemoError, TimeoutError, OSError, WebSocketException, ValueError, KeyError, binascii.Error):
                    print("Voice turn did not complete. Check the connection, API access and model.",
                          file=sys.stderr, flush=True)
                    output = b""
                write_reply(port, ident, output)
                if output:
                    print("One voice turn completed.", flush=True)
    except KeyboardInterrupt:
        return 0
    except (OSError, DemoError):
        print("USB disconnected or unavailable. Reconnect and restart the bridge.", file=sys.stderr)
        return 1


if __name__ == "__main__":
    raise SystemExit(main())
