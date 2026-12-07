"""D28 teacher helper: preflight by default, flash only with --flash."""
import argparse
import hashlib
import json
from pathlib import Path
import struct
import subprocess
import sys

from pyocd.core.helpers import ConnectHelper

project = Path(__file__).resolve().parent
previous = project.parent / "D28-stm32-build"
manifest = json.loads((previous / "D28-download-manifest.json").read_text("utf-8"))
image = project / "build/D28-key-follow.bin"
base = manifest["base"]


def checked_bytes(path, expected_hash):
    data = path.read_bytes()
    if hashlib.sha256(data).hexdigest() != expected_hash:
        raise ValueError(f"File changed: {path}")
    return data


def observe(length):
    options = dict(target_override="cortex_m", connect_mode="attach", frequency=100000,
                   auto_unlock=False, resume_on_disconnect=False, dap_protocol="swd", no_config=True)
    session = ConnectHelper.session_with_chosen_probe(unique_id=manifest["probe_uid"],
                                                     blocking=False, options=options)
    if session is None:
        raise RuntimeError("DAP missing")
    with session:
        target = session.target
        if target.read32(0xe0042000) & 0xfff != 0x423 or target.read16(0x1fff7a22) != 256:
            raise RuntimeError("Unexpected target")
        return bytes(target.read_memory_block8(base, length)), target.get_state().name


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--flash", action="store_true")
    args = parser.parse_args()
    new = checked_bytes(image, "85a64c173141e1c83ada09a63e42917b2402734df5f1a62264a584e7ab6d7ee4")
    old = checked_bytes(previous / manifest["firmware"], manifest["firmware_sha256"])
    checked_bytes(Path(manifest["backup"]), manifest["backup_sha256"])
    checked_bytes(Path(manifest["pack"]), manifest["pack_sha256"])
    sp, reset = struct.unpack_from("<II", new)
    if sp != 0x20010000 or not reset & 1 or not base <= (reset & ~1) < base + len(new):
        raise ValueError("Unexpected vectors")
    sector, state = observe(16384)
    if sector == new.ljust(16384, b"\xff"):
        print("KEY_FLASH_BYTES_MATCH", len(new), state)
        return
    if sector != old.ljust(16384, b"\xff"):
        raise RuntimeError("First sector differs from saved classroom image")
    print("KEY_PREFLIGHT_OK", flush=True)
    if args.flash:
        subprocess.run([sys.executable, "-X", "utf8", "-m", "pyocd", "load", "--no-config",
                        "--pack", manifest["pack"], "-u", manifest["probe_uid"], "-t", manifest["target"],
                        "-f", "100000", "-M", "halt", "-O", "auto_unlock=false", "-O", "dap_protocol=swd",
                        "-e", "sector", "--format", "bin", "-a", hex(base), str(image)], check=True)
        actual, state = observe(len(new))
        if actual != new:
            raise RuntimeError("Flash readback mismatch")
        print("KEY_FLASH_BYTES_MATCH", len(new), state)


if __name__ == "__main__":
    main()
