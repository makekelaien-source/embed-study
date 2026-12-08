"""D29 teacher helper. Preflight is offline; hardware actions require the physical gate."""

import argparse

from datetime import datetime, timezone, timedelta

import hashlib

import json

from pathlib import Path

import struct

import subprocess

import sys

import time

from pyocd.core.helpers import ConnectHelper



PROJECT = Path(__file__).resolve().parent

MANIFEST = json.loads((PROJECT / "build-manifest.json").read_text())

BASE = 0x08000000

SECTOR_BYTES = 16384

EVIDENCE = PROJECT / "evidence"





def stamp():

    return datetime.now(timezone(timedelta(hours=8))).isoformat(timespec="seconds")





def digest(raw):

    return hashlib.sha256(raw).hexdigest()





def save_json(path, data):

    path.parent.mkdir(parents=True, exist_ok=True)

    path.write_text(json.dumps(data, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")





def image_for(variant):

    entry = MANIFEST["variants"][variant]

    image = Path(entry["binary_path"]).read_bytes()

    if digest(image) != entry["binary_sha256"]:

        raise RuntimeError("Firmware hash changed")

    if digest((PROJECT / variant / "main.c").read_bytes()) != entry["source_sha256"]:

        raise RuntimeError("Source changed after build")

    if len(image) > SECTOR_BYTES:

        raise RuntimeError("Demo must stay in sector 0")

    sp, reset = struct.unpack_from("<II", image)

    irq_vector = struct.unpack_from("<I", image, (16 + 6) * 4)[0]

    if sp != 0x20010000 or not reset & 1 or not BASE <= (reset & ~1) < BASE + len(image):

        raise RuntimeError("Invalid reset vectors")

    if irq_vector != entry["symbols"]["EXTI0_IRQHandler"] | 1:

        raise RuntimeError("EXTI0 vector mismatch")

    if digest(Path(MANIFEST["pack"]).read_bytes()) != MANIFEST["pack_sha256"]:

        raise RuntimeError("Device pack changed")

    for address in entry["symbols"].values():

        if address < BASE and not 0x20000000 <= address <= 0x2000fffc:

            raise RuntimeError("Unexpected observation symbol")

    return image





def session():

    options = dict(target_override="cortex_m", connect_mode="attach", frequency=10000,

                   auto_unlock=False, resume_on_disconnect=False,

                   dap_protocol="swd", no_config=True)

    s = ConnectHelper.session_with_chosen_probe(unique_id=MANIFEST["probe_uid"], blocking=False,

                                               options=options)

    if s is None:

        raise RuntimeError("Selected DAP is not connected")

    return s





def check_target(target):

    device_id = target.read32(0xe0042000)

    flash_kb = target.read16(0x1fff7a22)

    if device_id & 0xfff != 0x423 or flash_kb != 256:

        raise RuntimeError("Unexpected target identity; stop without flashing")

    return device_id, flash_kb





def read_sector(target):

    return bytes(target.read_memory_block8(BASE, SECTOR_BYTES))





def read_receipt():

    return json.loads((EVIDENCE / "current-state.json").read_text())





def backup():

    if (EVIDENCE / "current-state.json").exists():

        raise RuntimeError("Existing state receipt: preserve it; do not overwrite backup")

    with session() as s:

        t = s.target

        device_id, flash_kb = check_target(t)

        state_before = t.get_state().name

        first = read_sector(t)

        second = read_sector(t)

        if first != second:

            raise RuntimeError("Two backup reads disagree")

        state_after = t.get_state().name

    path = Path("D:/embedded/backups") / ("D29-sector0-" + datetime.now().strftime("%Y%m%d-%H%M%S") + ".bin")

    with path.open("xb") as stream:

        stream.write(first)

    data = dict(created_at=stamp(), backup_path=str(path), backup_sha256=digest(first),

                current_sector_sha256=digest(first), state_before=state_before,

                state_after=state_after, device_id=hex(device_id), flash_kb=flash_kb,

                flash_written=False, saved_bytes=SECTOR_BYTES,

                restore_scope="first 16 KiB only; only sector 0 will be erased by demo")

    save_json(EVIDENCE / "backup.json", data)

    save_json(EVIDENCE / "current-state.json", data)

    print("BACKUP_TWO_READS_MATCH", SECTOR_BYTES, data["backup_sha256"], state_after, flush=True)





def flash(variant):

    image = image_for(variant)

    receipt = read_receipt()

    backup_data = Path(receipt["backup_path"]).read_bytes()

    if digest(backup_data) != receipt["backup_sha256"] or len(backup_data) != SECTOR_BYTES:

        raise RuntimeError("Recovery image hash mismatch")

    with session() as s:

        check_target(s.target)

        current = read_sector(s.target)

        if digest(current) != receipt["current_sector_sha256"]:

            raise RuntimeError("Target image changed since receipt; stop without flashing")

    command = [sys.executable, "-X", "utf8", "-m", "pyocd", "load", "--no-config",

               "--pack", MANIFEST["pack"], "-u", MANIFEST["probe_uid"], "-t", MANIFEST["target"],

               "-f", "50000", "-M", "halt", "-O", "auto_unlock=false", "-O", "dap_protocol=swd",

               "-e", "sector", "--format", "bin", "-a", hex(BASE), MANIFEST["variants"][variant]["binary_path"]]

    result = subprocess.run(command, text=True, capture_output=True, timeout=90)

    print(result.stdout, end="", flush=True)

    if result.returncode:

        save_json(EVIDENCE / (variant + "-flash-failure.json"), dict(time=stamp(), exit=result.returncode,

                  stdout=result.stdout, stderr=result.stderr, recovery=receipt["backup_path"]))

        raise RuntimeError("Flash command failed: " + result.stderr)

    with session() as s:

        check_target(s.target)

        actual = read_sector(s.target)

        if actual != image.ljust(SECTOR_BYTES, b"\xff"):

            raise RuntimeError("Sector readback mismatch; recovery backup preserved")

        s.target.reset_and_halt()
        s.target.resume()

        time.sleep(0.1)

        state = s.target.get_state().name

        ready = s.target.read32(MANIFEST["variants"][variant]["symbols"]["demo_ready"])

        if state != "RUNNING" or ready != 1:

            raise RuntimeError("Firmware has not reached its running observation loop")

    receipt.update(current_sector_sha256=digest(actual), variant=variant, flashed_at=stamp(),

                   running_state=state, demo_ready=ready, flash_written=True)

    save_json(EVIDENCE / (variant + "-flash.json"), receipt)

    save_json(EVIDENCE / "current-state.json", receipt)

    print("FLASH_SECTOR_BYTES_MATCH", SECTOR_BYTES, "VARIANT", variant, state, "READY", ready, flush=True)





def watch(variant, seconds):

    image = image_for(variant)

    fields = MANIFEST["variants"][variant]["symbols"]

    path = EVIDENCE / (variant + "-watch-" + datetime.now().strftime("%Y%m%d-%H%M%S") + ".csv")

    EVIDENCE.mkdir(exist_ok=True)

    with session() as s, path.open("x", encoding="utf-8", newline="") as output:

        t = s.target

        check_target(t)

        if bytes(t.read_memory_block8(BASE, len(image))) != image:

            raise RuntimeError("Running image does not match selected variant")

        if t.get_state().name != "RUNNING":

            raise RuntimeError("Target is not running")

        header = "host_seconds,PA0,irq_count,seen_count,loop_count,ready"

        print(header, flush=True)

        output.write(header + "\n")

        start = time.monotonic()

        last = None

        last_print = -1.0

        while time.monotonic() - start < seconds:

            elapsed = time.monotonic() - start

            values = {name: t.read32(fields[name]) for name in ["irq_count", "seen_count", "loop_count", "demo_ready"]}

            pin = t.read32(0x40020010) & 1

            row = f'{elapsed:.3f},{pin},{values["irq_count"]},{values["seen_count"]},{values["loop_count"]},{values["demo_ready"]}'

            output.write(row + "\n")

            output.flush()

            key = (pin, values["irq_count"], values["seen_count"], values["demo_ready"])

            if key != last or elapsed - last_print >= 1.0:

                print(row, flush=True)

                last = key

                last_print = elapsed

            time.sleep(0.15)

        state = t.get_state().name

    print("OBSERVATION_SAVED", str(path), "FINAL_STATE", state, flush=True)





def restore():

    receipt = read_receipt()

    path = Path(receipt["backup_path"])

    image = path.read_bytes()

    if len(image) != SECTOR_BYTES or digest(image) != receipt["backup_sha256"]:

        raise RuntimeError("Recovery backup hash mismatch")

    if digest(Path(MANIFEST["pack"]).read_bytes()) != MANIFEST["pack_sha256"]:

        raise RuntimeError("Device pack changed")

    with session() as s:

        check_target(s.target)

    command = [sys.executable, "-X", "utf8", "-m", "pyocd", "load", "--no-config",

               "--pack", MANIFEST["pack"], "-u", MANIFEST["probe_uid"], "-t", MANIFEST["target"],

               "-f", "50000", "-M", "halt", "-O", "auto_unlock=false", "-O", "dap_protocol=swd",

               "-e", "sector", "--format", "bin", "-a", hex(BASE), str(path)]

    result = subprocess.run(command, text=True, capture_output=True, timeout=90)

    print(result.stdout, end="", flush=True)

    if result.returncode:

        raise RuntimeError("Recovery command failed: " + result.stderr)

    with session() as s:

        check_target(s.target)

        if read_sector(s.target) != image:

            raise RuntimeError("Recovery readback mismatch")

        s.target.reset_and_halt()
        s.target.resume()

        time.sleep(0.1)

        state = s.target.get_state().name

    receipt.update(current_sector_sha256=digest(image), variant="original_restored",

                   restored_at=stamp(), running_state=state)

    save_json(EVIDENCE / "restore.json", receipt)

    save_json(EVIDENCE / "current-state.json", receipt)

    print("ORIGINAL_SECTOR_RESTORED", SECTOR_BYTES, state, flush=True)





def main():

    parser = argparse.ArgumentParser(description=__doc__)

    parser.add_argument("action", choices=["preflight", "backup", "flash", "watch", "restore"])

    parser.add_argument("--variant", choices=["plain", "volatile"], default="plain")

    parser.add_argument("--seconds", type=float, default=30)

    args = parser.parse_args()

    if args.action == "preflight":

        for name in ["plain", "volatile"]:

            image_for(name)

            print("OFFLINE_PREFLIGHT_OK", name, flush=True)

    elif args.action == "backup":

        backup()

    elif args.action == "flash":

        flash(args.variant)

    elif args.action == "restore":

        restore()

    else:

        if not 0 < args.seconds <= 60:

            raise RuntimeError("Observation interval must be 1-60 seconds")

        watch(args.variant, args.seconds)





if __name__ == "__main__":

    main()

