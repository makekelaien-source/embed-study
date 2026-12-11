"""Teacher close checks, also works on an offline restored source tree."""
from pathlib import Path
import subprocess,sys,json
root=Path(sys.argv[1]).resolve()
def linux(p):
 s=str(p).replace(chr(92),'/')
 return '/mnt/'+s[0].lower()+s[2:] if len(s)>1 and s[1]==':' else s
for checker,script,extra in [('D32-publish-verifier.py','D32-report-publish.sh',['exit']),('D32-two-log-verifier.py','D32-two-log-report.sh',[])]:
 args=['wsl','-d','Ubuntu-24.04','-u','box','--','python3',linux(root/'03-code_codex'/checker),linux(root/'03-code_codex'/script)]+extra
 r=subprocess.run(args,capture_output=True,timeout=30)
 if r.returncode:raise RuntimeError(r.stderr.hex()+' stdout='+r.stdout.decode(errors='replace'))
 data=json.loads(r.stdout)
 assert data['all_passed']
print('D32_CLOSE_CHECKS_OK')
