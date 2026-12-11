"""Teacher-only verification. Student source is not edited."""
import hashlib
import json
from pathlib import Path
import subprocess
import sys
import tempfile

source_path = Path(sys.argv[1])
verify_exit = len(sys.argv) > 2 and sys.argv[2] == 'exit'
raw = source_path.read_bytes()
source = raw.decode('utf-8')
original_cd = 'cd /home/box/d32-reports'
assert source.count(original_cd) == 1
results = []
cases = [
    ('matches', 'DEBUG\nOK\nDEBUG\n', False, '2\n'),
    ('no_matches', 'WARN\nOK\nWARN\n1\n', False, '0\n'),
    ('missing_input', None, False, 'last-good\n'),
    ('count_output_error', 'WARN\nOK\nWARN\n1\n', True, 'last-good\n'),
]
for name, events, bad_draft, expected in cases:
    with tempfile.TemporaryDirectory(prefix='D32-publish-') as temporary:
        work = Path(temporary)
        if events is not None:
            (work / 'events').write_text(events)
        (work / 'report').write_text('last-good\n')
        if bad_draft:
            (work / 'draft').mkdir()
        script = source.replace(original_cd, 'cd ' + temporary, 1)
        run = subprocess.run(['bash', '--noprofile', '--norc', '-s'],
                             input=script.encode('utf-8'), capture_output=True)
        actual = (work / 'report').read_text()
        input_preserved = ((work / 'events').read_text() == events
                           if events is not None else not (work / 'events').exists())
        expected_exit = {'matches': 0, 'no_matches': 0,
                         'missing_input': 2, 'count_output_error': 3}[name]
        expected_stdout = {'matches': '', 'no_matches': '',
                           'missing_input': 'read-error\n',
                           'count_output_error': 'count-error\n'}[name]
        content_passed = actual == expected and input_preserved
        exit_passed = run.returncode == expected_exit
        diagnostic_passed = run.stdout.decode() == expected_stdout
        passed = content_passed and (not verify_exit or (exit_passed and diagnostic_passed))
        results.append({'name': name, 'expected_report': expected,
                        'actual_report': actual, 'input_preserved': input_preserved,
                        'content_passed': content_passed,
                        'expected_exit': expected_exit, 'exit_passed': exit_passed,
                        'expected_stdout': expected_stdout,
                        'diagnostic_passed': diagnostic_passed,
                        'passed': passed, 'script_exit': run.returncode,
                        'stdout': run.stdout.decode(), 'stderr': run.stderr.decode(),
                        'scaffold_change': 'Only cd target replaced with isolated directory'})
print(json.dumps({'role': 'teacher execution of student source',
                  'source_sha256': hashlib.sha256(raw).hexdigest(),
                  'source': source, 'cases': results,
                  'all_passed': all(case['passed'] for case in results)}))
sys.exit(0 if all(case['passed'] for case in results) else 1)
