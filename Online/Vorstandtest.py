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
        view.write_text("Test\n20|10|Kredit\n21|0|Leitung\n22|1|Lizenz\n24|0|Sport\n11|0|Rat\n3|0|Auto", encoding="utf-8")
        for role, page, row in [("Geschäftsführung", 20, 10), ("Finanzen", 22, 1),
                                ("IT", 21, 0), ("Forschung", 21, 0), ("Sport", 24, 0),
                                ("Betriebsrat", 11, 0), ("Logistik", 3, 0)]:
            run(role, [page, row, 1], 200)
            run(role, [page, row, 1], 409)
            request.unlink()
        run("Sport", [20,10,1],403)
        run("IT", [11,0,1],403)
        run("Produktion", [21,0,1],403)
        assert len((folder/"Beschluesse.jsonl").read_text().splitlines()) == 10
        (folder/"Kennzahlen170.txt").write_text("1 1400 50 80 500 1")
        assert Vorstand.offline(srv,"Sport",True) == "Erste Anmeldung"
        (folder/"Kennzahlen170.txt").write_text("2 20 100 74 700 2")
        assert "60 Firmenminuten" in Vorstand.offline(srv,"Sport",True)
        assert "-6" in Vorstand.offline(srv,"Sport",False)
        table = {20:11, 21:9, 22:26, 23:6, 24:2}
        view.write_text("Test\n"+"".join(f"{page}|{idx}|Zeile\n" for page, count in table.items() for idx in range(count)))
        for role, pages in Vorstand.ROLES.items():
            state = run(role, None, 200)
            assert len(state["rows"]) == sum(table.values()) and state["pages"] == pages
            for page, count in table.items():
                run(role, [page,count,1],403)
                if page == 21:
                    run(role,[21,8,1],403)
                if page in pages:
                    run(role, [page,7 if page == 21 else count-1,1],200)
                    request.unlink()
                else:
                    run(role, [page,count-1,1],403)
        os.utime(view, (100, 100))
        run("Personal", [9, 3, 1], 503)
        assert not request.exists()
        srv.shutdown()
        print("Vorstand HTTP OK")
