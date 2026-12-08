"""Teacher offline close/restore checks; no target connection."""
from pathlib import Path
import hashlib
import json
import subprocess
import sys
import tempfile

root=Path(sys.argv[1]).resolve()
cc=r"D:/embedded/mingw64/bin/gcc.exe"
key=root/"03-code_codex/D29-key-debounce"
with tempfile.TemporaryDirectory(prefix="D29-close-") as td:
    for test in ["D29-test-key-stable.c","D29-test-late-change.c","D29-test-candidate-state.c","D29-test-mode.c"]:
        sources=[key/"D29-key-stable.c",key/test]
        if test=="D29-test-mode.c":sources += [key/"D29-key-mode.c",key/"D29-key-released.c"]
        exe=Path(td)/(test+".exe")
        subprocess.run([cc,"-std=c11","-Wall","-Wextra","-Werror","-pedantic","-I",str(key),*[str(x) for x in sources],"-o",str(exe)],capture_output=True,check=True)
        subprocess.run([str(exe)],capture_output=True,check=True)
    exe=Path(td)/"D30.exe"
    subprocess.run([cc,"-std=c11","-Wall","-Wextra","-Werror","-pedantic","-O2",str(root/"04-notes/D30-tick-difference-demo.c"),"-o",str(exe)],capture_output=True,check=True)
    subprocess.run([str(exe)],capture_output=True,check=True)
board=root/"03-code_codex/D29-volatile-board"
m=json.loads((board/"build-manifest.json").read_text())
for name,entry in m["variants"].items():
    assert hashlib.sha256((board/name/"main.c").read_bytes()).hexdigest()==entry["source_sha256"]
    assert hashlib.sha256((board/name/"firmware.bin").read_bytes()).hexdigest()==entry["binary_sha256"]
for name in ["plain-software-irq.json","volatile-software-irq.json","physical-watch-reconnect.json"]:
    assert json.loads((board/"evidence"/name).read_text())["passed"]
print("D29_CLOSE_CHECKS_OK")
