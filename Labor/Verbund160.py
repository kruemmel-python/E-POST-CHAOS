"""Run the actual game modules and three browser seats in an empty test directory."""
import http.client
import json
import os
from pathlib import Path
import subprocess
import sys
import threading
import time

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "Online"))
import Vorstand

folder = Path.cwd()
assert not (folder / "Firma.txt").exists()
with Vorstand.server(folder, port=0) as srv:
    threading.Thread(target=srv.serve_forever, daemon=True).start()
    child = subprocess.Popen([sys.argv[1]], env=dict(os.environ, EPOST_BOARD_HTTP="1"))
    try:
        for role, cmd in [("Finanzen",[0,5,1]), ("Produktion",[3,2,1]), ("Personal",[9,3,1])]:
            deadline = time.monotonic()+15
            while time.monotonic()<deadline and child.poll() is None:
                conn = http.client.HTTPConnection(*srv.server_address, timeout=4)
                conn.request("POST","/act",json.dumps(cmd),{"Authorization":"Bearer "+srv.keys[role]})
                response = conn.getresponse()
                response.read()
                conn.close()
                if response.status==200:
                    break
                assert response.status in (409,503), response.status
                time.sleep(.1)
            else:
                raise RuntimeError(role)
        assert child.wait(timeout=240)==0
        print("Drei Rollen über HTTP und Spielkern geprüft")
    finally:
        if child.poll() is None:
            child.terminate()
            child.wait()
        srv.shutdown()
