"""Run the embedded curl command concurrently against a loopback server."""

import argparse
import http.server
import os
from pathlib import Path
import subprocess
import tempfile
import threading
import time


class Server(http.server.ThreadingHTTPServer):
    request_queue_size = 128


class Handler(http.server.BaseHTTPRequestHandler):
    def do_GET(self):
        if self.path == "/slow":
            self.server.slow.set()
            time.sleep(4)
            return
        if self.path == "/worker1-1":
            self.server.attempts += 1
            if self.server.attempts == 1:
                self.send_response(503)
                self.end_headers()
                return
        self.send_response(200)
        self.end_headers()
        self.wfile.write(self.path[1:].encode())

    def log_message(self, *args):
        pass


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--simulator", help="UDID of a booted iOS simulator")
    args = parser.parse_args()
    root = Path(__file__).resolve().parents[1]
    ios = Path(os.environ.get("IOS_SYSTEM_SOURCE_DIR", root.parent / "ios_system")).resolve()
    if args.simulator:
        sdk, target, arch = "iphonesimulator", "simulator", "ios-arm64-simulator"
        runner = ["xcrun", "simctl", "spawn", args.simulator]
    else:
        sdk, target, arch = "macosx", "macabi", "ios-arm64_x86_64-maccatalyst"
        runner = []
    frameworks = [root / ".build/curl_ios.xcframework" / arch,
                  ios / ".build/ios_system/ios_system.xcframework" / arch]
    flags = [flag for path in frameworks for flag in ("-F", str(path), f"-Wl,-rpath,{path}")]
    with tempfile.TemporaryDirectory() as tmp, Server(("127.0.0.1", 0), Handler) as server:
        executable = Path(tmp) / "sessions"
        subprocess.run([
            "xcrun", "--sdk", sdk, "clang", "-target", f"arm64-apple-ios18.0-{target}",
            Path(__file__).with_name("curl_sessions.c"), *flags,
            "-framework", "curl_ios", "-framework", "ios_system", "-o", executable,
        ], check=True)
        server.slow = threading.Event()
        server.attempts = 0
        threading.Thread(target=server.serve_forever, daemon=True).start()
        try:
            subprocess.run([*runner, executable, f"http://127.0.0.1:{server.server_port}"],
                           check=True, timeout=20)
            if server.attempts != 2 or not server.slow.is_set():
                raise RuntimeError("Expected one delayed retry and one cancelled request")
        finally:
            server.shutdown()


if __name__ == "__main__":
    main()
