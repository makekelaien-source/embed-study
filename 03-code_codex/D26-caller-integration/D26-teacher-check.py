"""Teacher builds and checks the student's caller; never supplies its body."""
import hashlib
import json
from pathlib import Path
import subprocess
import sys
import tempfile
from datetime import datetime, timezone

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent.parent
GCC = 'D:/embedded/mingw64/bin/gcc.exe'
FLAGS = ['-std=c11', '-Wall', '-Wextra', '-Werror', '-pedantic',
         '-I', str(ROOT / '03-code_codex/D22-statistics')]
SOURCES = [HERE / 'D26-collect-and-print.c', HERE / 'D26-teacher-driver.c',
           HERE / 'D25-collect-checked.c', HERE / 'stats-equal.c',
           ROOT / '03-code_codex/D22-statistics/sample-stats.c']
OK = 'OK valid=2 invalid=1 sum=60 average=30.0\n'
EXPECTED = [OK, 'NO_DATA valid=0 invalid=0\n', 'NO_DATA valid=0 invalid=2\n',
            'INACTIVE\n', 'INACTIVE\n', 'BAD_ARGUMENT\n', 'BAD_ARGUMENT\n',
            'BAD_ARGUMENT\n', 'BAD_ARGUMENT\n',
            'OK valid=1 invalid=0 sum=0 average=0.0\n', 'INACTIVE\n', 'INACTIVE\n']

def main():
    preflight = '--preflight' in sys.argv
    receipt = {'executor': 'teacher', 'timestamp': datetime.now(timezone.utc).isoformat(),
               'scope': 'harness compile only' if preflight else 'student caller integration',
               'sha256': {str(p.relative_to(ROOT)): hashlib.sha256(p.read_bytes()).hexdigest()
                          for p in SOURCES + [HERE / 'D26-caller.h',
                                               HERE / 'D25-collect-checked.h',
                                               HERE / 'stats-equal.h', Path(__file__),
                                               ROOT / '03-code_codex/D22-statistics/sample-stats.h',
                                               ROOT / '03-code_codex/D21-queue-device/D20-device-state.h']}}
    with tempfile.TemporaryDirectory(prefix='d26-caller-') as tmp:
        binary = Path(tmp) / ('harness.o' if preflight else 'caller.exe')
        inputs = ['-c', str(HERE / 'D26-teacher-driver.c')] if preflight else list(map(str, SOURCES))
        command = [GCC, *FLAGS, *inputs, '-o', str(binary)]
        build = subprocess.run(command, capture_output=True, text=True, timeout=30)
        receipt.update(command=command, build_exit=build.returncode,
                       build_stdout=build.stdout, build_stderr=build.stderr, cases=[])
        passed = build.returncode == 0
        if passed and not preflight:
            for i, expected in enumerate(EXPECTED):
                run = subprocess.run([str(binary), str(i)], capture_output=True, text=True, timeout=5)
                case_ok = run.returncode == 0 and run.stdout == expected + OK and not run.stderr
                receipt['cases'].append({'case': i, 'exit': run.returncode, 'stdout': run.stdout,
                                         'stderr': run.stderr, 'expected_stdout': expected + OK,
                                         'passed': case_ok})
                passed = passed and case_ok
    receipt['passed'] = passed
    stamp = datetime.now(timezone.utc).strftime('%Y%m%dT%H%M%S%fZ')
    output = HERE / f'D26-{"harness" if preflight else "caller"}-{stamp}.json'
    output.write_text(json.dumps(receipt, ensure_ascii=False, indent=2) + '\n', encoding='utf-8')
    print(json.dumps({'passed': passed, 'scope': receipt['scope'],
                      'tested_cases': len(receipt['cases']), 'receipt': str(output)}))
    return 0 if passed else 1

if __name__ == '__main__':
    raise SystemExit(main())
