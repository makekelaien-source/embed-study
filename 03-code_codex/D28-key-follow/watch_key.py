"""Display PA0 and PB6 changes while the classroom firmware runs."""
import argparse
import time
from pyocd.core.helpers import ConnectHelper
from key_flash import manifest


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--once", action="store_true")
    args = parser.parse_args()
    options = dict(target_override="cortex_m", connect_mode="attach", frequency=50000,
                   auto_unlock=False, resume_on_disconnect=False, dap_protocol="swd", no_config=True)
    session = ConnectHelper.session_with_chosen_probe(unique_id=manifest["probe_uid"],
                                                     blocking=False, options=options)
    if session is None:
        raise SystemExit("DAP 未连接，请检查 USB。")
    with session:
        t = session.target
        if t.get_state().name != "RUNNING" or t.read32(0x40023830) & 3 != 3:
            raise SystemExit("请确认按键联动固件已运行，GPIOA 和 GPIOB 时钟已开启。")
        print("按住 KEY，再松开。电平变化时显示新行。Ctrl+C 退出。", flush=True)
        start = time.monotonic()
        last = None
        while True:
            key = t.read32(0x40020010) & 1
            pin, output = t.read_memory_block32(0x40020410, 2)
            values = key, (output >> 6) & 1, (pin >> 6) & 1
            if values != last:
                print(f"{time.monotonic()-start:6.2f}s  PA0={key}  PB6(ODR)={values[1]}  PB6(IDR)={values[2]}", flush=True)
                last = values
            if args.once:
                break
            time.sleep(0.1)


if __name__ == "__main__":
    try:
        main()
    except KeyboardInterrupt:
        pass
