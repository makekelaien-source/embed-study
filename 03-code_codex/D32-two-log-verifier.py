"""Teacher-run checks of the student's two-log search block."""
import hashlib
import json
from pathlib import Path
import subprocess
import sys
import tempfile

raw = Path(sys.argv[1]).read_bytes()
source = raw.decode('utf-8')
original_cd = 'cd /home/box/d32-two-logs'
assert source.count(original_cd) == 1
a = 'WARN motor-hot\nOK startup\nWARN motor-slow\n'
b = 'OK fan\nWARN sensor-gap\n'
normal_matches = ('node-a.log:WARN motor-hot\n'
                  'node-a.log:WARN motor-slow\n'
                  'node-b.log:WARN sensor-gap\n')
cases = [
    ('normal', a, b, normal_matches, '3\n', 0, 1),
    ('no_match', 'OK motor\n', 'OK fan\n', '', '0\n', 0, 1),
    ('missing_b', a, None,
     'node-a.log:WARN motor-hot\nnode-a.log:WARN motor-slow\n',
     'last-good\n', 2, 1),
    ('repeat_overwrites', a, b, normal_matches, '3\n', 0, 2),
]
results = []
for name, input_a, input_b, expected_matches, expected_report, expected_exit, repeats in cases:
    with tempfile.TemporaryDirectory(prefix='D32-two-log-test-') as temporary:
        work = Path(temporary)
        (work / 'node-a.log').write_text(input_a)
        if input_b is not None:
            (work / 'node-b.log').write_text(input_b)
        (work / 'report').write_text('last-good\n')
        if repeats == 2:
            (work / 'errors').write_text('old-error\n')
            (work / 'matches').write_text('old-match\n')
        script = source.replace(original_cd, 'cd ' + temporary, 1)
        runs = []
        for _ in range(repeats):
            run = subprocess.run(['bash', '--noprofile', '--norc', '-s'],
                                 input=script.encode(), capture_output=True)
            matches = (work / 'matches').read_text()
            errors = (work / 'errors').read_text()
            report = (work / 'report').read_text()
            preserved = ((work / 'node-a.log').read_text() == input_a and
                         ((work / 'node-b.log').read_text() == input_b
                          if input_b is not None else not (work / 'node-b.log').exists()))
            correct_errors = ('node-b.log' in errors and bool(errors.strip())
                              if input_b is None else errors == '')
            expected_stdout = 'read-error\n' if input_b is None else ''
            passed = (matches == expected_matches and report == expected_report
                      and correct_errors and preserved and run.returncode == expected_exit
                      and run.stdout.decode() == expected_stdout and run.stderr == b'')
            runs.append({'passed': passed, 'matches': matches, 'errors': errors,
                         'report': report, 'exit': run.returncode,
                         'stdout': run.stdout.decode(), 'stderr': run.stderr.decode(),
                         'inputs_preserved': preserved})
        results.append({'name': name, 'passed': all(r['passed'] for r in runs), 'runs': runs})
result = {'role': 'teacher verification, not student-run tests',
          'source_sha256': hashlib.sha256(raw).hexdigest(), 'source': source,
          'scaffold_change': 'Only cd target changed to isolated temporary directory',
          'cases': results, 'all_passed': all(c['passed'] for c in results)}
print(json.dumps(result))
sys.exit(0 if result['all_passed'] else 1)
