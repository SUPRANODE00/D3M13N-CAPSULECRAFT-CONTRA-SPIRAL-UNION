"""Local-only API + SQLite history.

GitHub Pages hosts only the static dashboard (browser-side demonstration).
This full API runs locally (or on a separately hosted backend you control):
    python -m contra_spiral.server --port 8765
Binds to 127.0.0.1 by default. No external actions are performed.
"""
from __future__ import annotations
import argparse, json, sqlite3
from http.server import BaseHTTPRequestHandler, HTTPServer
from .engine import SpiralEngine


class History:
    def __init__(self, db_path="contra_spiral_history.db"):
        self.conn = sqlite3.connect(db_path)
        self.conn.execute("""CREATE TABLE IF NOT EXISTS cycles(
            id INTEGER PRIMARY KEY, proposal TEXT, verdict TEXT, score REAL,
            preserved INTEGER, payload TEXT)""")
        self.conn.commit()

    def record(self, result_dict):
        cur = self.conn.execute(
            "INSERT INTO cycles(proposal,verdict,score,preserved,payload) VALUES(?,?,?,?,?)",
            (result_dict["proposal"], result_dict["verdict"], result_dict["score"],
             int(result_dict["preserved"]), json.dumps(result_dict)))
        self.conn.commit()
        return cur.lastrowid

    def list(self, limit=50):
        rows = self.conn.execute(
            "SELECT id,proposal,verdict,score,preserved FROM cycles ORDER BY id DESC LIMIT ?",
            (limit,)).fetchall()
        return [{"id": r[0], "proposal": r[1], "verdict": r[2], "score": r[3],
                 "preserved": bool(r[4])} for r in rows]


def make_handler(engine, history):
    class Handler(BaseHTTPRequestHandler):
        def _send(self, obj, code=200):
            body = json.dumps(obj).encode()
            self.send_response(code)
            self.send_header("Content-Type", "application/json")
            self.send_header("Content-Length", str(len(body)))
            self.end_headers(); self.wfile.write(body)

        def do_GET(self):
            if self.path == "/health":
                self._send({"status": "operational", "state": "SIMULATED",
                            "external_actions_enabled": False})
            elif self.path == "/history":
                self._send({"cycles": history.list()})
            elif self.path == "/ledger":
                self._send(json.loads(engine.distribute()))
            else:
                self._send({"error": "not found"}, 404)

        def do_POST(self):
            if self.path != "/cycle":
                return self._send({"error": "not found"}, 404)
            length = int(self.headers.get("Content-Length", 0))
            try:
                data = json.loads(self.rfile.read(length) or b"{}")
                result = engine.run_cycle(data.get("proposal", ""),
                                          evidence=data.get("evidence", []),
                                          human_approved=bool(data.get("human_approved")))
            except (ValueError, json.JSONDecodeError) as exc:
                return self._send({"error": str(exc)}, 400)
            out = result.to_dict(); out["history_id"] = history.record(out)
            self._send(out)

        def log_message(self, *args):
            pass
    return Handler


def main(argv=None):
    p = argparse.ArgumentParser(prog="contra-spiral-server")
    p.add_argument("--host", default="127.0.0.1")
    p.add_argument("--port", type=int, default=8765)
    p.add_argument("--db", default="contra_spiral_history.db")
    args = p.parse_args(argv)
    server = HTTPServer((args.host, args.port),
                        make_handler(SpiralEngine(), History(args.db)))
    print(f"Contra Spiral Union local API on http://{args.host}:{args.port} "
          f"(SIMULATED agents, external_actions_enabled=false)")
    server.serve_forever()


if __name__ == "__main__":
    main()
