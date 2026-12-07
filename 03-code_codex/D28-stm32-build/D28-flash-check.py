# Teacher download guard and byte verification; no flash writes here.
from pathlib import Path
import hashlib,json,struct,sys
p=Path(__file__).resolve().parent
m=json.loads((p/'D28-download-manifest.json').read_text(encoding='utf-8'))
firmware=(p/m['firmware']).read_bytes()
assert hashlib.sha256(firmware).hexdigest()==m['firmware_sha256'],'Firmware changed; rebuild/review required'
assert hashlib.sha256(Path(m['backup']).read_bytes()).hexdigest()==m['backup_sha256'],'Original backup missing or changed'
assert hashlib.sha256(Path(m['pack']).read_bytes()).hexdigest()==m['pack_sha256'],'Device pack changed'
assert len(firmware)<=m['flash_bytes']
sp,reset=struct.unpack_from('<II',firmware)
assert 0x20000000 < sp <= 0x20010000 and sp%8==0
assert reset&1 and m['base'] <= (reset&~1) < m['base']+len(firmware)
if sys.argv[1]=='check':
    print('DOWNLOAD_INPUTS_OK')
elif sys.argv[1]=='verify':
    from pyocd.core.helpers import ConnectHelper
    options={'target_override':'cortex_m','connect_mode':'attach','frequency':100000,'auto_unlock':False,'resume_on_disconnect':False,'dap_protocol':'swd','no_config':True}
    with ConnectHelper.session_with_chosen_probe(unique_id=m['probe_uid'],blocking=False,options=options) as s:
        assert s.target.read32(0xE0042000)&0xfff==0x423
        assert s.target.read16(0x1FFF7A22)==256
        actual=bytes(s.target.read_memory_block8(m['base'],len(firmware)))
        assert actual==firmware,'Flash byte comparison failed'
        result={'verified_bytes':len(actual),'flash_sha256':hashlib.sha256(actual).hexdigest(),'core_state':str(s.target.get_state())}
    (p/'build/D28-flash-verification.json').write_text(json.dumps(result,indent=2),encoding='utf-8')
    print('FLASH_BYTES_MATCH',len(actual))
else:
    raise ValueError('Expected check or verify')
