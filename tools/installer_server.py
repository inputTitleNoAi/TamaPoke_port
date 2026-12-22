"""Serve only the local installer and its assets on loopback."""
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer
from functools import partial
from pathlib import Path
import subprocess
import sys

class Installer(SimpleHTTPRequestHandler):
    def end_headers(self):
        self.send_header('Cache-Control', 'no-store')
        super().end_headers()

web = Path(__file__).resolve().parents[1] / 'web'
with ThreadingHTTPServer(('127.0.0.1', 0), partial(Installer, directory=str(web))) as server:
    url = f'http://127.0.0.1:{server.server_port}/'
    print(f'TamaPoke in Chrome öffnen: {url}\nZum Beenden Ctrl+C drücken.', flush=True)
    if '--no-browser' not in sys.argv:
        subprocess.run(['open', '-a', 'Google Chrome', url], check=False)
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        pass
