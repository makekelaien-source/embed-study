from collections import Counter
from hashlib import sha256
import json
from pathlib import Path


def verify():
    folder = Path(__file__).resolve().parent
    receipt = json.loads((folder / 'copy-receipt.json').read_text(encoding='utf-8'))
    for item in receipt['files']:
        data = (folder / item['local']).read_bytes()
        if len(data) != item['bytes'] or sha256(data).hexdigest() != item['sha256']:
            raise ValueError(f"Original bytes differ for {item['local']}")
    counts = Counter((folder / 'events.txt').read_text(encoding='ascii').splitlines())
    expected = ''.join(f'{counts[k]:7d} {k}\n' for k in sorted(counts)).encode('ascii')
    if (folder / 'report.txt').read_bytes() != expected or sum(counts.values()) != 6 or len(counts) != 3:
        raise ValueError('Report does not match the six input lines and three distinct messages')
    print('D31_LINUX_EVIDENCE_OK')


if __name__ == '__main__':
    verify()
