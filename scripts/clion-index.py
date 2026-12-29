"""Generate CLion's project model from Arduino CLI. Run with python3 scripts/clion-index.py."""
from pathlib import Path
import subprocess as sp,json,shlex
root=Path(__file__).resolve().parents[1]
cli='/Applications/Arduino IDE.app/Contents/Resources/app/lib/backend/resources/arduino-cli'
out=[]
for d in sorted((root/'firmware').iterdir()):
 if not (d/(d.name+'.ino')).is_file(): continue
 build=root/'.build/clion'/d.name
 sp.run([cli,'compile','--fqbn','arduino:renesas_uno:unor4wifi','--only-compilation-database','--build-path',str(build),str(d)],check=True,cwd=root)
 db=json.loads((build/'compile_commands.json').read_text())
 cmd=next(e['arguments'] for e in db if e['file'].endswith('.ino.cpp'))
 args=[]; prefix=''
 for a in cmd[:-3]:
  if a.startswith('-iprefix'): prefix=a[8:];continue
  for x in (shlex.split(Path(a[1:]).read_text()) if a.startswith('@') else [a]):
   if x.startswith('-iwithprefixbefore'):x='-I'+prefix+x[len('-iwithprefixbefore'):]
   args.append(x)
 for lib in [Path(prefix)/'libraries',Path.home()/'Documents/Arduino/libraries']:
  for sub in sorted(lib.glob('*/')):
   inc=sub/'src' if (sub/'src').is_dir() else sub
   if inc.is_dir():args.append('-I'+str(inc))
 for src in sorted(d.rglob('*')):
  if src.suffix not in ['.ino','.cpp','.c','.cc']:continue
  opts=args.copy()
  if src.suffix=='.ino':opts+=['-x','c++','-include','Arduino.h']
  if src.suffix=='.c':opts=[x.replace('arm-none-eabi-g++','arm-none-eabi-gcc').replace('gnu++17','gnu11') for x in opts if x not in ('-fno-rtti','-fno-exceptions')]
  out.append(dict(directory=str(d),file=str(src),arguments=opts+[str(src),'-o',str(build/(src.name+'.o'))]))
if not out:raise SystemExit('Brak szkiców')
(root/'compile_commands.json').write_text(json.dumps(out,indent=2)+'\n')
print('CLion:',len(out))
