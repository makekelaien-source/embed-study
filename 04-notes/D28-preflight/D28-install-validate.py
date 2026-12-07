import hashlib,json,subprocess,zipfile
from pathlib import Path
base=Path('D:/embedded');name='arm-gnu-toolchain-15.2.rel1-mingw-w64-i686-arm-none-eabi'
archive=base/'downloads'/(name+'.zip')
expected='b40db54536d2fdf0ff21f4316b56c1fc4d3b782b792c5b298bcbeaf5eccedb96'
assert hashlib.sha256(archive.read_bytes()).hexdigest()==expected
with zipfile.ZipFile(archive) as z:
 for info in z.infolist():
  dest=(base/name/info.filename).resolve()
  assert dest.is_relative_to((base/name).resolve()),info.filename
 z.extractall(base/name)
print('Archive extracted',flush=True)
candidates=list((base/name).glob('bin/arm-none-eabi-gcc.exe'))
if not candidates:candidates=list(base.glob('*/bin/arm-none-eabi-gcc.exe'))
assert len(candidates)==1,candidates
cc=candidates[0];binpath=cc.parent
work=Path((base/'downloads/D28-arm-validation-dir.txt').read_text(encoding='utf-8'))
results=[]
def run(args,expect=0):
 p=subprocess.run([str(a) for a in args],cwd=work,text=True,encoding='utf-8',errors='replace',capture_output=True)
 results.append({'args':[str(a) for a in args],'exit_code':p.returncode,'stdout':p.stdout,'stderr':p.stderr})
 print('EXIT',p.returncode,p.stdout[:1200],p.stderr[:1200],flush=True)
 assert (p.returncode==0)==(expect==0),results[-1]
 return p
run([cc,'--version'])
run([binpath/'arm-none-eabi-gdb.exe','--version'])
flags=['-mcpu=cortex-m4','-mthumb','-std=c11','-Wall','-Wextra','-Werror','-ffreestanding','-fno-unwind-tables','-fno-asynchronous-unwind-tables','-nostdlib']
run([cc,*flags,'-T','ram64.ld','-Wl,-Map=small.map','small.c','-o','small.elf'])
run([binpath/'arm-none-eabi-readelf.exe','-h','small.elf'])
fail=run([cc,*flags,'-T','ram64.ld','overflow.c','-o','overflow64.elf'],expect=1)
assert 'overflowed' in fail.stderr and 'RAM' in fail.stderr
run([cc,*flags,'-T','ram128.ld','overflow.c','-o','overflow128.elf'])
run([binpath/'arm-none-eabi-size.exe','overflow128.elf'])
receipt={'version':'15.2.rel1','archive_sha256':expected,'binary_dir':str(binpath),'test_dir':str(work),'link_only_not_bootable':True,'checks':results}
(base/'downloads/D28-arm-toolchain-validation.json').write_text(json.dumps(receipt,ensure_ascii=False,indent=2),encoding='utf-8')
print('VALIDATED',binpath,flush=True)
