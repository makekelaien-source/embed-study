"""Teacher PC/ARM replay of D28. Run with the repository or restored tree as argv[1]."""
import csv
import hashlib
from itertools import groupby
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(sys.argv[1]).resolve()
CODE = ROOT / "03-code_codex"
BOARD = CODE / "D28-key-follow"
STARTUP = CODE / "D28-stm32-build"
MODE = CODE / "D28-gpio-mode"
PC = "D:/embedded/mingw64/bin/gcc.exe"
ARM = Path("D:/embedded/arm-gnu-toolchain-15.2.rel1-mingw-w64-i686-arm-none-eabi/bin")
STRICT = ["-std=c11", "-Wall", "-Wextra", "-Werror", "-pedantic"]


def run(args, cwd=None):
    result = subprocess.run(args, cwd=cwd, capture_output=True, timeout=30)
    if result.returncode:
        raise RuntimeError((result.stdout + result.stderr).decode(errors="replace"))
    return result.stdout.decode(errors="replace")


def verify_hash(path, expected):
    if hashlib.sha256(path.read_bytes()).hexdigest() != expected:
        raise ValueError(f"Image does not match D28 flash evidence: {path.name}")


def pc_checks(work):
    exe = work / "checks.exe"
    run([PC, *STRICT, MODE / "D28-test-mode.c", MODE / "D28-gpio-set-mode-chat-v4.c", "-o", exe])
    if run([exe]).strip() != "GPIO_MODE_CHECKS=PASS cases=550":
        raise ValueError("Unexpected mode test count")
    shutil.copy(BOARD / "key_loop.c", work)
    (work / "key_io.h").write_text("""#include <stdint.h>
uint32_t sample(void);
extern volatile uint32_t command;
#define GPIOA_IDR sample()
#define GPIOB_BSRR command
int gpio_input_level(uint32_t, unsigned int);
void run_key_loop(void);
""", encoding="ascii")
    (work / "test.c").write_text("""#include "key_io.h"
#include <stdlib.h>
int key_released(int *, int);
volatile uint32_t command;
uint32_t sample(void) {
    static unsigned i;
    const uint32_t inputs[] = {41,40,41};
    const uint32_t expected[] = {4194304,64,4194304};
    if (i && command != expected[i-1]) exit(1);
    if (i == 3) exit(0);
    command = 0;
    return inputs[i++];
}
int main(void) {
    const unsigned input[][2] = {{1,0},{0,0},{40,5},{40,4},{40,16}};
    const int level[] = {1,0,1,0,-1};
    const int keys[] = {0,0,1,1,0,1};
    const int events[] = {0,0,1,0,0,1};
    int previous = 1;
    for (unsigned i=0;i<5;++i)
        if (gpio_input_level(input[i][0],input[i][1]) != level[i]) return 2;
    for (unsigned i=0;i<6;++i)
        if (key_released(&previous, keys[i]) != events[i] || previous != keys[i]) return 3;
    run_key_loop();
    return 4;
}
""", encoding="ascii")
    run([PC, *STRICT, work / "test.c", work / "key_loop.c", CODE / "D28-key-release.c",
         CODE / "D28-gpio-input-level.c", "-o", exe])
    run([exe])


def firmware_checks(work):
    original = work / "original"
    original.mkdir()
    for name in ["main.c", "system_minimal.c", "startup_stm32f401xc.s", "stm32f401cc.ld", "build.cmd"]:
        shutil.copy(STARTUP / name, original)
    run(["cmd.exe", "/d", "/c", "build.cmd"], cwd=original)
    verify_hash(original / "build/D28-firmware.bin",
                "52c74253c8f96e6a782bfea8d11a024ca2910668dd0b52e3c4d873a08c9f120f")
    elf = work / "follow.elf"
    image = work / "follow.bin"
    run([ARM / "arm-none-eabi-gcc.exe", "-mcpu=cortex-m4", "-mthumb", *STRICT, "-ffreestanding",
         "-g3", "-O0", "-nostdlib", "-T", STARTUP / "stm32f401cc.ld", STARTUP / "startup_stm32f401xc.s",
         STARTUP / "system_minimal.c", BOARD / "board.c", BOARD / "key_loop.c",
         CODE / "D28-gpio-input-level.c", "-o", elf])
    run([ARM / "arm-none-eabi-objcopy.exe", "-O", "binary", elf, image])
    verify_hash(image, "85a64c173141e1c83ada09a63e42917b2402734df5f1a62264a584e7ab6d7ee4")


def trace_check():
    with (BOARD / "D28-key-retry-204330.csv").open(newline="") as stream:
        rows = csv.DictReader(stream)
        states = (tuple(int(row[k]) for k in ("PA0", "PB6_ODR", "PB6_IDR")) for row in rows)
        transitions = [state for state, _ in groupby(states)]
    if transitions != [(1,0,0),(0,1,1),(1,0,0),(0,1,1),(1,0,0)]:
        raise ValueError("Hardware capture differs from recorded two-cycle observation")


with tempfile.TemporaryDirectory() as directory:
    pc_checks(Path(directory))
    firmware_checks(Path(directory))
    trace_check()
print("D28_CLOSE_CHECKS_OK")
