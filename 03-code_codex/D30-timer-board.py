"""Teacher runner. Actions are explicit; never auto-unlock or mass erase."""
import argparse
from datetime import datetime, timezone, timedelta
import hashlib
import json
from pathlib import Path
import struct
import subprocess
import sys
import time

ROOT = Path(__file__).resolve().parent
OUT = ROOT / 'D30-timer-board'
OLD = ROOT / 'D29-volatile-board'
PRIOR = json.loads((OLD / 'build-manifest.json').read_text())
BASE = 0x08000000
SIZE = 16384
CC = Path(PRIOR['variants']['volatile']['command'][0])

def sha(raw):
    return hashlib.sha256(raw).hexdigest()

def save(name, obj):
    OUT.mkdir(exist_ok=True)
    (OUT / name).write_text(json.dumps(obj, indent=2) + '\n', encoding='utf-8')

def run(cmd, timeout=30):
    r = subprocess.run([str(x) for x in cmd], capture_output=True, text=True, timeout=timeout)
    if r.returncode:
        save('command-failure-' + datetime.now().strftime('%H%M%S') + '.json',
             {'command': [str(x) for x in cmd], 'exit': r.returncode, 'stdout': r.stdout, 'stderr': r.stderr})
        raise RuntimeError(r.stderr or r.stdout)
    return r

def build():
    OUT.mkdir(exist_ok=True)
    for entry in PRIOR['restored_support']:
        f = OLD / 'support' / Path(entry['source']).name
        if sha(f.read_bytes()) != entry['sha256']:
            raise RuntimeError('Prior support hash changed: ' + str(f))
    if sha(Path(PRIOR['pack']).read_bytes()) != PRIOR['pack_sha256']:
        raise RuntimeError('Pack hash changed')
    core = ROOT / 'D30-periodic-take.c'
    if sha(core.read_bytes()) != '4d17904dbee0ea71ed5de8cf0e2396ca05904df6134505b9d830c6059557995b':
        raise RuntimeError('Student core changed; review before rebuilding')
    elf = OUT / 'firmware.elf'
    binary = OUT / 'firmware.bin'
    support = OLD / 'support'
    sources = [support / 'startup_stm32f401xc.s', support / 'system_minimal.c',
               ROOT / 'D30-timer-board-main.c', core]
    cmd = [CC, '-std=c11', '-Wall', '-Wextra', '-Werror', '-pedantic', '-mcpu=cortex-m4',
           '-mthumb', '-O2', '-g3', '-ffreestanding', '-ffunction-sections', '-fdata-sections',
           '-nostdlib', '-Wl,--gc-sections', '-Wl,-Map=' + str(OUT / 'firmware.map'),
           '-T', support / 'stm32f401cc.ld', *sources, '-o', elf]
    r = run(cmd)
    run([CC.with_name('arm-none-eabi-objcopy.exe'), '-O', 'binary', elf, binary])
    nm = run([CC.with_name('arm-none-eabi-nm.exe'), '-n', elf]).stdout
    symbols = {p[2]: int(p[0], 16) for line in nm.splitlines() if len(p := line.split()) == 3}
    image = binary.read_bytes()
    sp, reset = struct.unpack_from('<II', image)
    assert len(image) < SIZE and sp == 0x20010000 and reset & 1
    assert BASE <= (reset & ~1) < BASE + len(image)
    assert struct.unpack_from('<I', image, 15 * 4)[0] == symbols['SysTick_Handler'] | 1
    manifest = {'built_at': datetime.now(timezone(timedelta(hours=8))).isoformat(),
                'command': [str(x) for x in cmd], 'build_exit': r.returncode,
                'source_hashes': {str(p): sha(p.read_bytes()) for p in [*sources, ROOT / 'D30-periodic-types.h']},
                'binary_sha256': sha(image), 'binary_bytes': len(image),
                'symbols': {k: symbols[k] for k in ['milliseconds', 'demo_ready', 'clock_error', 'loop_count', 'observation', 'observation_hold_request', 'observation_hold_ack', 'SysTick_Handler', 'periodic_take']},
                'probe_uid': PRIOR['probe_uid'], 'pack_sha256': PRIOR['pack_sha256'],
                'scope': 'internal TIM3 channels; GPIO routing not configured; no external waveform proof'}
    save('manifest.json', manifest)
    print('BUILD_AND_VECTOR_GUARDS_OK', len(image), manifest['symbols'])

def session():
    from pyocd.core.helpers import ConnectHelper
    return ConnectHelper.session_with_chosen_probe(unique_id=PRIOR['probe_uid'], blocking=False,
        options=dict(target_override='cortex_m', connect_mode='attach', frequency=10000,
                     auto_unlock=False, resume_on_disconnect=False, dap_protocol='swd', no_config=True))

def identity(t):
    dev, kb = t.read32(0xe0042000), t.read16(0x1fff7a22)
    if dev & 0xfff != 0x423 or kb != 256:
        raise RuntimeError('Target identity mismatch; no write allowed')
    return {'device_id': hex(dev), 'flash_kb': kb}

def sector(t):
    return bytes(t.read_memory_block8(BASE, SIZE))

def backup():
    if (OUT / 'backup.json').exists():
        raise RuntimeError('Preserve existing backup receipt')
    with session() as s:
        t = s.target
        info = identity(t)
        info['state_before'] = t.get_state().name
        first, second = sector(t), sector(t)
        assert first == second
        info['state_after'] = t.get_state().name
    path = Path('D:/embedded/backups') / ('D30-sector0-' + datetime.now().strftime('%Y%m%d-%H%M%S') + '.bin')
    with path.open('xb') as f:
        f.write(first)
    info.update(backup_path=str(path), backup_sha256=sha(first), saved_bytes=SIZE, flash_written=False)
    save('backup.json', info)
    print('BACKUP_TWO_READS_MATCH', info)

def flash(restore=False):
    m = json.loads((OUT / 'manifest.json').read_text())
    b = json.loads((OUT / 'backup.json').read_text())
    backup_image = Path(b['backup_path']).read_bytes()
    assert len(backup_image) == SIZE and sha(backup_image) == b['backup_sha256']
    assert sha(Path(PRIOR['pack']).read_bytes()) == PRIOR['pack_sha256']
    path = Path(b['backup_path']) if restore else OUT / 'firmware.bin'
    image = path.read_bytes()
    if not restore:
        assert sha(image) == m['binary_sha256']
        for source, digest in m['source_hashes'].items():
            assert sha(Path(source).read_bytes()) == digest
    with session() as s:
        identity(s.target)
        current = sector(s.target)
        current_receipt = OUT / 'flash.json'
        expected_sha = json.loads(current_receipt.read_text())['sha256'] if current_receipt.exists() else b['backup_sha256']
        assert sha(current) == expected_sha, 'Current flash changed; stop before programming'
    cmd = [sys.executable, '-X', 'utf8', '-m', 'pyocd', 'load', '--no-config', '--pack', PRIOR['pack'],
           '-u', PRIOR['probe_uid'], '-t', PRIOR['target'], '-f', '10000', '-M', 'halt',
           '-O', 'auto_unlock=false', '-O', 'dap_protocol=swd', '-e', 'sector',
           '--format', 'bin', '-a', hex(BASE), str(path)]
    result = run(cmd, timeout=55)
    with session() as s:
        identity(s.target)
        actual = sector(s.target)
        assert actual == image.ljust(SIZE, b'\xff')
        s.target.reset_and_halt()
        s.target.resume()
        time.sleep(0.2)
        state = s.target.get_state().name
        assert state == 'RUNNING'
        if not restore:
            assert s.target.read32(m['symbols']['demo_ready']) == 1
            assert s.target.read32(m['symbols']['clock_error']) == 0
        info = {'state': state, 'full_sector_readback_match': True, 'sha256': sha(actual),
                'restore': restore, 'command': cmd, 'exit': result.returncode, 'stdout': result.stdout, 'stderr': result.stderr}
    save('restore.json' if restore else 'flash.json', info)
    print('FULL_SECTOR_MATCH_AND_RUNNING', info)

def watch():
    m = json.loads((OUT / 'manifest.json').read_text())
    image = (OUT / 'firmware.bin').read_bytes()
    samples = []
    with session() as s:
        t = s.target
        info = identity(t)
        assert sector(t) == image.ljust(SIZE, b'\xff')
        regs = {name: t.read32(a) for name, a in {
            'RCC_CR': 0x40023800, 'RCC_CFGR': 0x40023808, 'RCC_DCKCFGR': 0x4002388c,
            'TIM3_CR1': 0x40000400, 'TIM3_CCMR1': 0x40000418, 'TIM3_CCER': 0x40000420,
            'TIM3_PSC': 0x40000428, 'TIM3_ARR': 0x4000042c, 'GPIOA_MODER': 0x40020000,
            'CFSR': 0xe000ed28, 'SYST_RVR': 0xe000e014}.items()}
        for i in range(8):
            row = None
            request = m['symbols']['observation_hold_request']
            ack = m['symbols']['observation_hold_ack']
            t.write32(request, 1)
            t.flush()
            try:
                deadline = time.monotonic() + 2.0
                while t.read32(ack) != 1:
                    if time.monotonic() >= deadline:
                        raise RuntimeError('Snapshot hold acknowledgment timed out')
                first = t.read32(m['symbols']['observation'])
                data = list(t.read_memory_block32(m['symbols']['observation'], 10))
                last = t.read32(m['symbols']['observation'])
                if first == data[0] == last and not first & 1:
                    row = data
            finally:
                t.write32(request, 0)
                t.flush()
            if row is None:
                raise RuntimeError('Unable to obtain coherent observation')
            samples.append({'host_monotonic': time.monotonic(), 'values': row})
            save('watch-in-progress.json', {'registers': regs, 'samples': samples})
            print('SAMPLE', row, flush=True)
            time.sleep(0.6)
        info.update(registers=regs, samples=samples, final_state=t.get_state().name)
    checks = {
        'prescaler': regs['TIM3_PSC'] == 15, 'arr': regs['TIM3_ARR'] == 19999,
        'mode_preload': regs['TIM3_CCMR1'] & 0xffff == 0x6868,
        'channels': regs['TIM3_CCER'] & 0x33 == 0x11,
        'counter_and_arr_preload': regs['TIM3_CR1'] & 0x81 == 0x81,
        'systick_reload': regs['SYST_RVR'] == 15999,
        'fault_free': regs['CFSR'] == 0,
        'no_gpio_routing': regs['GPIOA_MODER'] >> 12 & 15 == 0,
        'running': info['final_state'] == 'RUNNING',
        'time_progress': samples[-1]['values'][1] > samples[0]['values'][1],
        'both_tasks_progress': all(samples[-1]['values'][k] > samples[0]['values'][k] for k in [2, 3]),
        'main_loop_progress': samples[-1]['values'][8] != samples[0]['values'][8],
        'scheduled_times': all(row['values'][4] == row['values'][2] * 500 and row['values'][5] == row['values'][3] * 750 for row in samples),
        'ccr_from_student_dispatch': all(row['values'][6] == (1500 if row['values'][2] & 1 else 1000) and row['values'][7] == (1250 if row['values'][3] & 1 else 1750) for row in samples)
    }
    info['checks'] = checks
    info['scope'] = 'internal configuration and student dispatch only; no pin waveform, accuracy, servo, or hardware rollover proof'
    save('watch.json', info)
    print('CHECKS', checks)
    assert all(checks.values()), 'One or more checks failed; preserve evidence'

if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('action', choices=['build', 'backup', 'flash', 'watch', 'restore'])
    action = parser.parse_args().action
    try:
        {'build': build, 'backup': backup, 'flash': flash, 'watch': watch,
         'restore': lambda: flash(True)}[action]()
    except Exception as error:
        save('failure-' + action + '-' + datetime.now().strftime('%H%M%S') + '.json',
             {'action': action, 'error': repr(error)})
        raise
