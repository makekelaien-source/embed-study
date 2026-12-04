"""Reproducible PC-stage G0 audit. The deliberately faulty final task must pass before sign-off."""
from concurrent.futures import ThreadPoolExecutor
from datetime import datetime, timezone
import hashlib
import json
from pathlib import Path
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]
HERE = Path(__file__).resolve().parent
CODE = ROOT / '03-code_codex'
GCC = 'D:/embedded/mingw64/bin/gcc.exe'
FLAGS = ['-std=c11', '-Wall', '-Wextra', '-Werror', '-pedantic', '-UNDEBUG',
         '-I', str(CODE / 'D22-statistics'), '-I', str(CODE / 'D21-queue-device'),
         '-I', str(CODE / 'D26-caller-integration')]

def rel(name):
    return CODE / name

queue = rel('D21-queue-device/D19-ring-queue.c')
state = rel('D21-queue-device/D20-device-step.c')
stats = rel('D22-statistics/sample-stats.c')
submit = rel('D22-command-pipeline/submit-command.c')
kind = rel('shared-command/d12-command-kind.c')
checked = rel('D26-caller-integration/D25-collect-checked.c')
equal = rel('D26-caller-integration/stats-equal.c')
caller = rel('D26-caller-integration/D26-collect-and-print.c')
line = rel('D26-stream-replay/D24-line-feed.c')
counted = rel('D26-stream-replay/D24-submit-counted.c')
original = HERE / 'D25-teacher-contract-check.c'
adapted = HERE / 'D26-state-and-collect-test.c'
adapted_text = original.read_text(encoding='utf-8').replace(
    '#include "collect-samples.h"', '#include "D25-collect-checked.h"', 1)
if adapted.exists():
    if adapted.read_text(encoding='utf-8') != adapted_text:
        raise RuntimeError('Preserve edited adapted test: ' + str(adapted))
else:
    adapted.write_text(adapted_text, encoding='utf-8', newline='\n')

ok = 'OK valid=2 invalid=1 sum=60 average=30.0\n'
caller_expected = [ok, 'NO_DATA valid=0 invalid=0\n', 'NO_DATA valid=0 invalid=2\n',
                   'INACTIVE\n', 'INACTIVE\n', 'BAD_ARGUMENT\n', 'BAD_ARGUMENT\n',
                   'BAD_ARGUMENT\n', 'BAD_ARGUMENT\n',
                   'OK valid=1 invalid=0 sum=0 average=0.0\n', 'INACTIVE\n', 'INACTIVE\n']
integration = ok + 'BAD_ARGUMENT\nINACTIVE\nNO_DATA valid=0 invalid=0\nD26_END_TO_END=PASS steps=4\n'
JOBS = [
    ('statistics', [rel('D22-statistics/teacher-stats-check.c'), stats],
     [([], None, ['D22_STATS_CHECKS=PASS'])]),
    ('queue-wrap-full-empty', [HERE / 'D25-teacher-wrap-test.c', queue],
     [([], None, ['D25_WRAP_FULL=PASS'])]),
    ('state-and-collection', [adapted, state, checked, stats, equal],
     [([], None, ['STATE_MATRIX=PASS combinations=20', 'COLLECT_CONTRACTS=PASS cases=8'])]),
    ('arguments', [rel('D26-caller-integration/D25-checked-test.c'), checked, stats, equal],
     [([], None, ['CHECKED_COLLECT=PASS cases=16'])]),
    ('framing-final-contract', [rel('D26-stream-replay/D26-test-run-stop.c'), line],
     [([], 'D26_LINE_FEED_CHECKS=PASS RUN_STOP_only groups=6\n', [])]),
    ('submit-invalid-and-full', [rel('D22-command-pipeline/test-submit.c'), submit, kind, queue],
     [([], 'D22_SUBMIT_CHECKS=PASS\n', [])]),
    ('counted-submit', [rel('D26-stream-replay/D24-test-submit-counted.c'), counted, kind, queue],
     [([], 'D24_SUBMIT_COUNTED_CHECKS=PASS original_calls=14 a_calls=5 b_calls=6\n', [])]),
    ('queue-state-integration', [rel('D21-queue-device/test-all.c'),
      rel('D21-queue-device/consume-all.c'), queue, state],
     [([], 'QUEUE_DEVICE_ALL_CHECKS=PASS\n', [])]),
    ('caller-contract', [rel('D26-caller-integration/D26-teacher-driver.c'), caller,
      checked, stats, equal], [( [str(i)], text + ok, []) for i, text in enumerate(caller_expected)]),
    ('end-to-end', [rel('D26-stream-replay/D26-end-to-end-test.c'), line, counted,
      submit, kind, queue, state, checked, caller, stats, equal],
     [([str(i)], integration, []) for i in range(3)]),
    ('final-independent-diagnosis', [HERE / 'D26-advance-one-test.c',
      HERE / 'D26-advance-one.c', queue, state],
     [([], 'ADVANCE_ONE checks=28 failures=0\n', [])])
]

def execute(args, timeout=30):
    p = subprocess.run(list(map(str, args)), cwd=ROOT, capture_output=True,
                       text=True, encoding='utf-8', errors='replace', timeout=timeout)
    return {'command': list(map(str, args)), 'exit': p.returncode,
            'stdout': p.stdout, 'stderr': p.stderr}

def job(spec):
    name, sources, runs = spec
    record = {'name': name, 'builds': [], 'runs': [], 'passed': False}
    with tempfile.TemporaryDirectory(prefix='g0-' + name + '-') as tmp:
        tmp = Path(tmp)
        inputs = list(sources)
        if name == 'counted-submit':
            obj = tmp / 'submit-base.o'
            b = execute([GCC, *FLAGS, '-Dsubmit_command=D24_base_submit_command',
                         '-c', submit, '-o', obj])
            record['builds'].append(b)
            if b['exit'] != 0:
                return record
            inputs.append(obj)
        exe = tmp / 'check.exe'
        b = execute([GCC, *FLAGS, *inputs, '-o', exe])
        record['builds'].append(b)
        if b['exit'] != 0:
            return record
        for args, exact, tokens in runs:
            p = execute([exe, *args], 5)
            p['expected_stdout'] = exact
            p['required_tokens'] = tokens
            p['passed'] = (p['exit'] == 0 and not p['stderr'] and
                           (exact is None or p['stdout'] == exact) and
                           all(token in p['stdout'] for token in tokens))
            record['runs'].append(p)
        record['passed'] = all(x['passed'] for x in record['runs'])
    return record

def main():
    paths = {p for _, sources, _ in JOBS for p in sources}
    paths.update([submit, original, Path(__file__)])
    for dirname in ['D21-queue-device', 'D22-statistics', 'D22-command-pipeline',
                    'shared-command', 'D26-caller-integration', 'D26-stream-replay', 'D26-g0-final']:
        paths.update((CODE / dirname).glob('*.h'))
    before = {p.relative_to(ROOT).as_posix(): hashlib.sha256(p.read_bytes()).hexdigest()
              for p in sorted(paths)}
    with ThreadPoolExecutor(max_workers=3) as pool:
        records = list(pool.map(job, JOBS))
    unchanged = all(hashlib.sha256((ROOT / p).read_bytes()).hexdigest() == h
                    for p, h in before.items())
    data = {'executor': 'teacher', 'scope': 'G0 current PC-stage functional audit; no board/timeout/checksum claim',
            'timestamp': datetime.now(timezone.utc).isoformat(), 'sha256': before,
            'inputs_unchanged': unchanged, 'jobs': records,
            'passed': unchanged and all(x['passed'] for x in records)}
    stamp = datetime.now(timezone.utc).strftime('%Y%m%dT%H%M%S%fZ')
    output = HERE / ('D26-g0-functional-' + stamp + '.json')
    output.write_text(json.dumps(data, ensure_ascii=False, indent=2) + '\n', encoding='utf-8')
    (HERE / 'D26-g0-functional-latest.json').write_text(
        json.dumps({'receipt': output.name, 'passed': data['passed']}, indent=2) + '\n', encoding='utf-8')
    print(json.dumps({'passed': data['passed'], 'receipt': str(output),
                      'jobs': [{'name': x['name'], 'passed': x['passed'],
                                'build_exits': [b['exit'] for b in x['builds']],
                                'run_exits': [p['exit'] for p in x['runs']]} for x in records]}))
    return 0 if data['passed'] else 1

if __name__ == '__main__':
    raise SystemExit(main())
