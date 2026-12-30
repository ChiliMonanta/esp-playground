#!/usr/bin/env python3
"""Receives POST /ping from the ESP-01S and prints the content.

Usage: python3 server.py [port]   (default: 8080)
"""
import json
import sys
from datetime import datetime
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer

MAX_BODY = 4096


class Handler(BaseHTTPRequestHandler):
    timeout = 10

    def do_POST(self):
        if self.path != "/ping":
            return self.reply(404, "unknown path")
        try:
            length = int(self.headers.get("Content-Length", ""))
        except ValueError:
            return self.reply(411, "missing Content-Length")
        if not 0 <= length <= MAX_BODY:
            return self.reply(413, "message too large")
        try:
            data = json.loads(self.rfile.read(length))
        except ValueError:
            return self.reply(400, "invalid JSON")

        now = datetime.now().strftime("%H:%M:%S")
        print(f"{now}  {self.client_address[0]}  {json.dumps(data)}", flush=True)
        self.reply(200, "ok")

    def reply(self, status, text):
        body = text.encode()
        self.send_response(status)
        self.send_header("Content-Type", "text/plain; charset=utf-8")
        self.send_header("Content-Length", str(len(body)))
        self.end_headers()
        self.wfile.write(body)

    def log_message(self, *args):
        pass  # Only valid pings are printed.


if __name__ == "__main__":
    port = int(sys.argv[1]) if len(sys.argv) > 1 else 8080
    print(f"Listening on port {port}, quit with Ctrl+C", flush=True)
    try:
        ThreadingHTTPServer(("", port), Handler).serve_forever()
    except KeyboardInterrupt:
        pass
