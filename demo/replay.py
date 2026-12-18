"""Capture a local terminal session on macOS or Linux."""
import os, pty, subprocess, tempfile
from pathlib import Path

with tempfile.TemporaryDirectory() as folder:
    for name in ("input", "reopen"):
        master, slave = pty.openpty()
        p = subprocess.Popen(["./findit", folder + "/desk.db"], stdin=slave,
                             stdout=slave, stderr=slave)
        def prompt():
            output = b""
            while not output.endswith(b"> "):
                output += os.read(master, 4096)
            print(output.decode().replace("\r",""), end="")
        print("$ ./findit desk.db")
        for command in Path("demo/" + name + ".txt").read_text().splitlines():
            prompt()
            os.write(master, (command + "\n").encode())
        assert p.wait(timeout=4) == 0
        print(os.read(master,4096).decode().strip())
        os.close(slave)
        os.close(master)
