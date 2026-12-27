import sys,subprocess,struct,hashlib,json,time
from pathlib import Path
from pyocd.core.helpers import ConnectHelper
meta=json.loads(Path('../../../03-code_codex/D28-stm32-build/D28-download-manifest.json').read_text(encoding='utf-8-sig'))
def sha(d):return hashlib.sha256(d).hexdigest()
def session():
 return ConnectHelper.session_with_chosen_probe(unique_id=meta['probe_uid'],blocking=False,options=dict(target_override='cortex_m', connect_mode='attach',frequency=1000000,auto_unlock=False,resume_on_disconnect=False,dap_protocol='swd',no_config=True))
def read(t,address):
 assert t.read32(0xe0042000)==0x16423 and t.read16(0x1fff7a22)==256
 return b''.join(struct.pack('<64I',*t.read_memory_block32(a,64)) for a in range(address,address+16384,256))
def match(t,addr,expected):
 actual=read(t,addr)
 if actual!=expected:
  for i in range(0,16384,4):
   if actual[i:i+4]!=expected[i:i+4]:
    assert all(t.read32(addr+i)==int.from_bytes(expected[i:i+4],'little') for _ in range(5)),hex(addr+i)
def main():
 assert not sys.flags.optimize
 backup=Path('D:/embedded/backups/D41-terminal-checked.bin').read_bytes()
 assert sha(backup)=='8794c3c9c70e77924986b6285149f7dc4966e7eb6d8454d8dfe8c246c0be485a'
 assert sha(Path(meta['pack']).read_bytes())==meta['pack_sha256']
 addr=0x08004000
 original=backup[16384:32768]
 old=Path('D:/embedded/backups/terminal-2.0-sector1.bin')
 if not old.exists():
  with old.open('xb') as f:f.write(original)
 assert old.read_bytes()==original
 new=Path('D:/embedded/backups/thermometer-d41.bin')
 data=new.read_bytes()
 assert sha(data)=='5fe6dc590760b8ec447c3668afe60998877d3506d6ab2832695790192c8b3c39'
 sp,entry=struct.unpack_from('<II',data)
 assert 0<len(data)<=16384 and sp==0x20010000 and entry&1 and addr<=entry<addr+len(data)
 image=data.ljust(16384,b'\xff')
 mode=sys.argv[1]
 assert mode in ('install','restore','verify')
 src,dst,path=(image,original,old) if mode=='restore' else (original,image,new)
 with session() as s:
  t=s.target
  assert t.read32(0xe000ed08)==addr
  match(t,addr,src if mode!='verify' else dst)
  match(t,0x08000000,backup[:16384])
  print('Verified before',t.get_state(),sha(dst if mode=='verify' else src),flush=True)
 if mode=='verify':return
 subprocess.run([sys.executable,'-X','utf8','-m','pyocd','load','--no-config','--pack',meta['pack'],'-u',meta['probe_uid'],'-t',meta['target'],'-f','500000','-M','halt','-O','auto_unlock=false','-O','dap_protocol=swd','-e','sector','--format','bin','-a',hex(addr),str(path.resolve())],timeout=75,check=True)
 with session() as s:
  t=s.target
  match(t,addr,dst)
  match(t,0x8000000,backup[:16384])
  print('Verified after',sha(dst),'boot intact',flush=True)
  if t.get_state().name=='HALTED': t.resume()
  time.sleep(1.5)
  print(t.get_state(),hex(t.read32(0xe000ed08)),hex(t.read32(0x40023800)),hex(t.read32(0x40004408)))
  assert t.get_state().name=='RUNNING' and t.read32(0xe000ed08)==addr
if __name__=='__main__':main()


