# BSD deployment

Covers the operating-system reading: FreeBSD/OpenBSD-compatible install.
(The project license remains MIT; if Erik meant a BSD license instead, say
so and LICENSE changes — nothing is silently relicensed.)

```sh
# FreeBSD
pkg install python311 git
git clone https://github.com/SUPRANODE00/D3M13N-CAPSULECRAFT-CONTRA-SPIRAL-UNION
cd D3M13N-CAPSULECRAFT-CONTRA-SPIRAL-UNION
python3.11 -m unittest discover -s tests -v
PYTHONPATH=src python3.11 -m contra_spiral.server --host 127.0.0.1 --port 8765
```

The package is stdlib-only Python ≥3.10, so no compiled dependencies block
BSD. Run under a dedicated unprivileged user; keep the API on localhost or
behind your own authenticated reverse proxy. `external_actions_enabled=false`.
