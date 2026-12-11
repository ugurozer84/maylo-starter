import base64
import importlib.util
import io
import json
import pathlib
import unittest
import math

spec = importlib.util.spec_from_file_location(
    "voice_bridge", pathlib.Path(__file__).resolve().parents[1] / "voice-bridge" / "bridge.py"
)
bridge = importlib.util.module_from_spec(spec)
spec.loader.exec_module(bridge)


class FakeSocket:
    def __init__(self, *events):
        self.pending = iter(events)
        self.sent = []

    def send(self, encoded):
        self.sent.append(json.loads(encoded))

    def recv(self, timeout):
        return json.dumps(next(self.pending))


class BridgeTest(unittest.TestCase):
    def test_usb_turn_and_response(self):
        pcm = bytes(bridge.MIN_INPUT)
        wire = b"boot junk\n" + bridge.HEADER.pack(bridge.ASK, 17, len(pcm), 1) + pcm
        self.assertEqual(bridge.read_turn(io.BytesIO(wire)), (17, 1, pcm))
        class Duplex(io.BytesIO):
            def __init__(self, acks):
                super().__init__()
                self.acks = io.BytesIO(acks)

            def read(self, size):
                return self.acks.read(size)

        out = Duplex(bridge.ACK * math.ceil(len(pcm) / bridge.USB_BLOCK))
        bridge.write_reply(out, 17, pcm)
        self.assertEqual(out.getvalue(), bridge.HEADER.pack(bridge.ANSWER, 17, len(pcm), 0) + pcm)
        self.assertEqual(out.acks.read(), b"")
        with self.assertRaisesRegex(bridge.DemoError, "acknowledge"):
            bridge.write_reply(Duplex(b"N"), 17, pcm)

    def test_rejects_oversize_device_frame(self):
        wire = bridge.HEADER.pack(bridge.ASK, 17, bridge.MAX_INPUT + 2, 1)
        with self.assertRaises(bridge.DemoError):
            bridge.read_turn(io.BytesIO(wire))

    def test_voice_turn(self):
        pcm = bytes(bridge.MIN_INPUT)
        ws = FakeSocket(
            {"type":"session.created"},
            {"type":"session.updated"},
            {"type":"response.output_audio.delta", "delta":base64.b64encode(pcm[:200]).decode()},
            {"type":"response.output_audio.delta", "delta":base64.b64encode(pcm[-200:]).decode()},
            {"type":"response.done", "response":{"status":"completed"}},
        )
        self.assertEqual(bridge.handle_turn(ws, 1, pcm), pcm[:400])
        session = ws.sent[0]["session"]
        self.assertIn("Reply in English", session["instructions"])
        self.assertIsNone(session["audio"]["input"]["turn_detection"])
        self.assertEqual(session["audio"]["output"]["format"]["rate"], 24000)
        self.assertEqual(len(base64.b64decode(ws.sent[1]["audio"])), 4800)
        self.assertEqual([e["type"] for e in ws.sent[-2:]], ["input_audio_buffer.commit", "response.create"])

    def test_api_error_does_not_leak_body(self):
        ws = FakeSocket({"type":"error","error":{"message":"secret body"}})
        with self.assertRaisesRegex(bridge.DemoError, "^Realtime rejected"):
            bridge.handle_turn(ws, 0, bytes(bridge.MIN_INPUT))

    def test_rejects_incomplete_reply(self):
        ws = FakeSocket({"type":"session.updated"},
                        {"type":"response.done","response":{"status":"failed"}})
        with self.assertRaises(bridge.DemoError):
            bridge.handle_turn(ws, 0, bytes(bridge.MIN_INPUT))

    def test_rejects_oversized_audio_reply(self):
        pcm = bytes(bridge.MAX_OUTPUT + 2)
        ws = FakeSocket({"type":"session.updated"},
                        {"type":"response.output_audio.delta", "delta":base64.b64encode(pcm).decode()})
        with self.assertRaisesRegex(bridge.DemoError, "too long"):
            bridge.handle_turn(ws, 0, bytes(bridge.MIN_INPUT))


if __name__ == "__main__":
    unittest.main()
