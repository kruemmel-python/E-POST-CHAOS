"""Run directly with Python 3.10+."""
import http.client
import json
import os
from pathlib import Path
import tempfile
import threading
import Vorstand

with tempfile.TemporaryDirectory() as td:
    folder = Path(td)
    view = folder / "Vorstand.txt"
    request = folder / "Auftrag160.txt"
    try:
        Vorstand.server(folder, "0.0.0.0", 0)
    except ValueError:
        pass
    else:
        raise AssertionError("Remote without TLS")
    with Vorstand.server(folder, port=0) as srv:
        threading.Thread(target=srv.serve_forever, daemon=True).start()

        def run(role, command, status):
            client = http.client.HTTPConnection(*srv.server_address, timeout=3)
            client.request("POST", "/act" if command else "/state", json.dumps(command),
                           {"Authorization": "Bearer " + srv.keys.get(role, "invalid")})
            response = client.getresponse()
            assert response.status == status, (response.status, status)
            data = json.loads(response.read())
            client.close()
            return data

        run("-", None, 401)
        run("Personal", None, 503)
        view.write_text("Öffnen\n0|5|Kredit\n2|3|Firma\n9|3|Lohn\n6|1|Nur lesen", encoding="utf-8")
        assert run("Finanzen", None, 200)["summary"] == "Öffnen"
        run("Finanzen", [9, 3, 1], 403)
        run("Personal", [6, 1, 1], 403)
        run("Produktion", [2, 4, -1], 403)
        run("Produktion", [2, 3, False], 400)
        for role, cmd in [("Produktion", [2, 3, -1]), ("Personal", [9, 3, 1]), ("Finanzen", [0, 5, 1])]:
            run(role, cmd, 200)
            run("Personal", [9, 3, -1], 409)
            assert request.read_text().split() == list(map(str, cmd))
            request.unlink()
        os.utime(view, (100, 100))
        run("Personal", [9, 3, 1], 503)
        assert not request.exists()
        srv.shutdown()
        print("Vorstand HTTP OK")
