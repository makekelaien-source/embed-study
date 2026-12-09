"""Teacher offline recovery verification; no board connection or new student code."""
from pathlib import Path
import base64
import json
import subprocess
import sys
import tempfile

root = Path(sys.argv[1]).resolve()
source = root / '03-code_codex'
gcc = 'D:/embedded/mingw64/bin/gcc.exe'
with tempfile.TemporaryDirectory(prefix='D30-restored-check-') as temp:
    for name, inputs in [
        ('periodic', ['D30-periodic-take.c', 'D30-periodic-test.c']),
        ('wrap', ['D30-periodic-take.c', 'D30-periodic-wrap-test.c']),
        ('app', ['D30-periodic-take.c', 'D30-pwm-app-step.c', 'D30-pwm-app-test.c']),
        ('width', ['D30-pulse-channel-width.c', 'D30-pulse-channel-width-test.c'])
    ]:
        exe = Path(temp) / (name + '.exe')
        command = [gcc, '-std=c11', '-Wall', '-Wextra', '-Werror', '-pedantic', '-O2',
                   *[str(source / f) for f in inputs], '-o', str(exe)]
        subprocess.run(command, check=True, capture_output=True, timeout=20)
        subprocess.run([str(exe)], check=True, capture_output=True, timeout=5)
    phase_test = Path(temp) / 'phase.c'
    phase_test.write_text('#include "D30-pulse-channel.h"\nint main(void) { return pulse_phase_next(PULSE_FIRST) == PULSE_SECOND && pulse_phase_next(PULSE_SECOND) == PULSE_FIRST ? 0 : 1; }\n', encoding='utf-8')
    exe = Path(temp) / 'phase.exe'
    subprocess.run([gcc, '-std=c11', '-Wall', '-Wextra', '-Werror', '-pedantic', '-I', str(source),
                    str(source / 'D30-pulse-phase-next.c'), str(phase_test), '-o', str(exe)],
                   check=True, capture_output=True, timeout=20)
    subprocess.run([str(exe)], check=True, capture_output=True, timeout=5)
for encoded in (source / 'D30-timer-board').rglob('*.base64.txt'):
    assert base64.b64decode(encoded.read_text().strip(), validate=True)
watch = json.loads((source / 'D30-timer-board/watch.json').read_text())
assert len(watch['checks']) == 14 and all(watch['checks'].values())
assert (root / '04-notes/D31-linux-files-permissions-and-streams.md').is_file()
assert json.loads((root / '04-notes/D31-linux-preflight.json').read_text(encoding='utf-8'))['exit'] == 0
print('D30_CLOSE_CHECKS_OK')
