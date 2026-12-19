"""Teacher preparation for D33; no package downloads."""
import subprocess,tempfile,pathlib,json,sys
with tempfile.TemporaryDirectory(prefix='D33-runtime-') as temporary:
 p=pathlib.Path(temporary)
 demo=p/'demo.py';demo.write_text('import sys\nprint("D33_RUNTIME_OK")\nprint(sys.executable)\n')
 runs=[]
 def run(args):
  r=subprocess.run(args,capture_output=True,text=True)
  assert r.returncode==0,(args,r.stdout,r.stderr)
  runs.append({'argv':[str(a) for a in args],'stdout':r.stdout,'stderr':r.stderr,'exit':r.returncode})
 run(['python3','--version'])
 run(['python3',str(demo)])
 run(['python3','-m','venv',str(p/'env')])
 py=p/'env/bin/python'
 run([str(py),str(demo)])
 run([str(py),'-m','pip','--version'])
 assert 'D33_RUNTIME_OK' in runs[1]['stdout'] and str(py) in runs[3]['stdout']
 print(json.dumps({'role':'teacher D33 preflight, not student mastery','runs':runs,'all_passed':True}))
