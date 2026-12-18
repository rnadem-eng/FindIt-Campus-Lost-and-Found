"""Run from the project root after compiling findit."""
import subprocess
import tempfile
from pathlib import Path

with tempfile.TemporaryDirectory() as folder:
    db = Path(folder) / "test.db"

    def run(commands, expected_code=0):
        p = subprocess.run(["./findit", db], input=commands, text=True,
                           capture_output=True, timeout=5)
        assert p.returncode == expected_code, p.stderr
        return p.stdout + p.stderr

    def check(label, actual, expected):
        assert actual == expected, (label, actual, expected)
        print("PASS", label, "=>", actual)

    check("empty search", "0 report(s)" in run("search"), True)
    bad = run("lost bag | blue | Gym | 2026-02-29\nmatch 90\nsearch")
    check("invalid date and missing ID", ("Invalid calendar" in bad, "Unknown report" in bad,
          "0 report(s)" in bad), (True, True, True))
    commands = Path("demo/input.txt").read_text().split("match 1")[0]
    run(commands + "lost wallet | black | Library | 2026-12-08\n")

    def ranking():
        return [(int(s.split("points")[1].split()[0][1:]),
                 int(s.split("points")[0].split()[-1]))
                for s in run("match 1").splitlines() if " points " in s]

    expected = [(3,100),(2,80),(4,80)]
    check("rank, exclude same side and backpack", ranking(), expected)
    check("ties after reload", ranking(), expected)
    old = db.read_bytes()
    check("reject different category", "Invalid return pair" in run("return 1 5"), True)
    check("no change on failure", db.read_bytes() == old, True)
    check("return pair", "Returned #1 and #3" in run("return 1 3"), True)
    out = run("match 1\nmatch 3\nhistory\nsearch wallet")
    check("reopen, history and active wallet search",
          (out.count("Already returned"), "2 report(s)" in out, "3 report(s)" in out),
          (2,True,True))
    check("no matching category", "No candidates" in run("match 5"), True)
    run("found wallet | red | Gym | 2026-12-09")
    out = run("match 6")
    check("category alone earns 40", "40 points  #7" in out, True)
    db.write_text("bad row")
    run("search", 1)
    check("corrupt data preserved", db.read_text(), "bad row")
