#!/usr/bin/env python3
import http.server, socketserver, mimetypes, sys, os

os.chdir(sys.argv[1])
port = int(sys.argv[2]) if len(sys.argv) > 2 else 8765
host = sys.argv[3] if len(sys.argv) > 3 else "127.0.0.1"
cert = sys.argv[4] if len(sys.argv) > 4 else None
key = sys.argv[5] if len(sys.argv) > 5 else None

class H(http.server.SimpleHTTPRequestHandler):
    extensions_map = {
        **http.server.SimpleHTTPRequestHandler.extensions_map,
        ".wasm": "application/wasm",
        ".js": "text/javascript",
        ".mjs": "text/javascript",
        ".html": "text/html",
    }
    def end_headers(self):
        self.send_header("Cache-Control", "no-store")
        self.send_header("Cross-Origin-Opener-Policy", "same-origin")
        self.send_header("Cross-Origin-Embedder-Policy", "require-corp")
        super().end_headers()

socketserver.TCPServer.allow_reuse_address = True
with socketserver.ThreadingTCPServer((host, port), H) as httpd:
    if cert and key:
        import ssl
        context = ssl.SSLContext(ssl.PROTOCOL_TLS_SERVER)
        context.load_cert_chain(certfile=cert, keyfile=key)
        httpd.socket = context.wrap_socket(httpd.socket, server_side=True)
    print("serving", os.getcwd(), "on", host, "port", port, "https" if cert else "http", flush=True)
    httpd.serve_forever()
