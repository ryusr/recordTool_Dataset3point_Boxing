#!/usr/bin/env python3
import base64
import json
import re
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path


ROOT_DIR = Path(__file__).resolve().parent
DATA_DIR = ROOT_DIR / "data_record"
SIGNAL_DIR = ROOT_DIR / "Signal_Data"
HOST = "127.0.0.1"
PORT = 8010
SAFE_NAME = re.compile(r"[^A-Za-z0-9._-]+")


def safe_filename(name):
    cleaned = SAFE_NAME.sub("_", Path(str(name)).name).strip("._")
    if not cleaned:
        raise ValueError("Missing file name")
    if not (cleaned.endswith(".csv") or cleaned.endswith(".json")):
        raise ValueError("Only .csv and .json files are allowed")
    return cleaned


def safe_image_filename(name):
    cleaned = SAFE_NAME.sub("_", Path(str(name)).name).strip("._")
    if not cleaned:
        raise ValueError("Missing image file name")
    if not cleaned.endswith(".png"):
        raise ValueError("Only .png image files are allowed")
    return cleaned


class DatasetHandler(SimpleHTTPRequestHandler):
    def __init__(self, *args, **kwargs):
        super().__init__(*args, directory=str(ROOT_DIR), **kwargs)

    def end_headers(self):
        self.send_header("Cache-Control", "no-store")
        super().end_headers()

    def do_POST(self):
        if self.path == "/api/save-file":
            self.save_text_file()
            return
        if self.path == "/api/save-image":
            self.save_image_file()
            return
        self.send_error(404, "Unknown endpoint")

    def save_text_file(self):
        try:
            length = int(self.headers.get("Content-Length", "0"))
            payload = json.loads(self.rfile.read(length).decode("utf-8"))
            filename = safe_filename(payload.get("name", ""))
            content = str(payload.get("content", ""))

            DATA_DIR.mkdir(parents=True, exist_ok=True)
            target = (DATA_DIR / filename).resolve()
            if DATA_DIR.resolve() not in target.parents:
                raise ValueError("Invalid target path")

            target.write_text(content, encoding="utf-8", newline="")
            self.write_json(
                200,
                {
                    "ok": True,
                    "folder": "data_record",
                    "path": str(target),
                },
            )
        except Exception as error:
            self.write_json(400, {"ok": False, "error": str(error)})

    def save_image_file(self):
        try:
            length = int(self.headers.get("Content-Length", "0"))
            payload = json.loads(self.rfile.read(length).decode("utf-8"))
            filename = safe_image_filename(payload.get("name", ""))
            data_url = str(payload.get("dataUrl", ""))
            prefix = "data:image/png;base64,"
            if not data_url.startswith(prefix):
                raise ValueError("Expected PNG data URL")

            SIGNAL_DIR.mkdir(parents=True, exist_ok=True)
            target = (SIGNAL_DIR / filename).resolve()
            if SIGNAL_DIR.resolve() not in target.parents:
                raise ValueError("Invalid target path")

            target.write_bytes(base64.b64decode(data_url[len(prefix):], validate=True))
            self.write_json(
                200,
                {
                    "ok": True,
                    "folder": "Signal_Data",
                    "path": str(target),
                },
            )
        except Exception as error:
            self.write_json(400, {"ok": False, "error": str(error)})

    def write_json(self, status, payload):
        body = json.dumps(payload).encode("utf-8")
        self.send_response(status)
        self.send_header("Content-Type", "application/json; charset=utf-8")
        self.send_header("Content-Length", str(len(body)))
        self.end_headers()
        self.wfile.write(body)


def main():
    DATA_DIR.mkdir(parents=True, exist_ok=True)
    SIGNAL_DIR.mkdir(parents=True, exist_ok=True)
    server = ThreadingHTTPServer((HOST, PORT), DatasetHandler)
    print(f"Serving http://{HOST}:{PORT}/index.html")
    print(f"Saving records to {DATA_DIR}")
    print(f"Saving signal images to {SIGNAL_DIR}")
    server.serve_forever()


if __name__ == "__main__":
    main()
