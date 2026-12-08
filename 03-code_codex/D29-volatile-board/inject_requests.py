"""Teacher-controlled real EXTI0 software requests; no SRAM count writes, no halt."""
import argparse
import json
import time
from pathlib import Path
import board_demo as board


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--variant", required=True, choices=["plain", "volatile"])
    args = parser.parse_args()
    image = board.image_for(args.variant)
    symbols = board.MANIFEST["variants"][args.variant]["symbols"]
    samples = []
    checks = []
    start = time.monotonic()
    with board.session() as s:
        t = s.target
        board.check_target(t)
        if bytes(t.read_memory_block8(board.BASE, len(image))) != image:
            raise RuntimeError("Target image mismatch")
        if t.get_state().name != "RUNNING" or t.read32(symbols["demo_ready"]) != 1:
            raise RuntimeError("Target is not in its running demo loop")
        if t.read32(0x40020010) & 1 != 1:
            raise RuntimeError("Release KEY before controlled request test")
        if t.read32(0x40013c00) & 1 != 1 or t.read32(0xe000e100) & 64 != 64:
            raise RuntimeError("EXTI0/NVIC is not enabled")

        def sample(pulse):
            data = dict(pulse=pulse, host_seconds=round(time.monotonic()-start, 3),
                        state=t.get_state().name, PA0=t.read32(0x40020010) & 1,
                        irq_count=t.read32(symbols["irq_count"]),
                        seen_count=t.read32(symbols["seen_count"]),
                        loop_count=t.read32(symbols["loop_count"]),
                        ready=t.read32(symbols["demo_ready"]),
                        PR0=t.read32(0x40013c14) & 1)
            samples.append(data)
            print(json.dumps(data), flush=True)
            return data

        before = sample(0)
        baseline_seen = before["seen_count"]
        for pulse in range(1, 4):
            t.write32(0x40013c10, 1)
            t.read32(0x40013c10)  # Complete the debug write before settling.
            time.sleep(0.2)
            after = sample(pulse)
            expected_seen = after["irq_count"] if args.variant == "volatile" else baseline_seen
            result = dict(pulse=pulse,
                          exactly_one_irq=(after["irq_count"]-before["irq_count"]) % (1<<32) == 1,
                          expected_main_read=after["seen_count"] == expected_seen,
                          main_loop_progress=after["loop_count"] != before["loop_count"],
                          running=after["state"] == "RUNNING" and after["ready"] == 1,
                          request_acknowledged=after["PR0"] == 0,
                          key_remained_released=after["PA0"] == 1)
            checks.append(result)
            before = after
        final_state = t.get_state().name
    passed = all(all(v for k,v in c.items() if k != "pulse") for c in checks)
    result = dict(time=board.stamp(), variant=args.variant, trigger="three EXTI_SWIER0 software requests on real MCU",
                  debugger_halted=False, SRAM_counter_written_by_debugger=False,
                  samples=samples, checks=checks, passed=passed, final_state=final_state)
    board.save_json(board.EVIDENCE / (args.variant + "-software-irq.json"), result)
    print("CONTROLLED_REAL_IRQ_TEST", "PASS" if passed else "FAIL", args.variant, final_state, flush=True)
    if not passed:
        raise SystemExit(1)


if __name__ == "__main__":
    main()
