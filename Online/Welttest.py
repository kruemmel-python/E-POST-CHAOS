"""Regional scoreboard regression, with two independent authoritative ledgers."""
import tempfile
from pathlib import Path
from Saison import Ledger


def check(root):
    west = Ledger(root / "west.dat", "WM")
    east = Ledger(root / "east.dat", "WM")
    players = {west.enroll(b"1" * 32): b"Fritz", west.enroll(b"2" * 32): b"Sandra"}
    a, b = players
    west.finish(players, a)
    east.finish(players, b)
    west.federate([east.path])
    assert west.combined()[a] == ["Fritz", 2, 1, 3]
    assert west.combined()[b] == ["Sandra", 2, 1, 3]
    assert west.packet().startswith(b"O\x02WM\x02")
    east.finish(players, b)
    east.path.touch()
    west.regions[east.path.resolve()] = -1, west.regions[east.path.resolve()][1]
    west.refresh_at = 0
    assert west.combined()[b] == ["Sandra", 3, 2, 6]
    assert west.packet()[5:12] == b"\x06Sandra"
    east.path.write_bytes(b"corrupt")
    west.refresh_at = 0
    assert west.combined()[b][3] == 6
    assert west.data["WM"][b][3] == 0
    for paths in [[west.path], [east.path, east.path], [east.path]]:
        try:
            west.federate(paths)
        except ValueError:
            continue
        raise AssertionError(paths)


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as folder:
        check(Path(folder))
    print("Regional standings OK")
