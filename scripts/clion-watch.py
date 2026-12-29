"""CLion startup task. Mirror sketch additions/removals in the UNO R4 database."""
import json, time, os, fcntl, sys
from pathlib import Path
root = Path(__file__).resolve().parents[1]
firmware = root / 'firmware'
db = root / 'compile_commands.json'
build = root / '.build' / 'clion'
build.mkdir(exist_ok=True, parents=True)
lock = (build / 'index.lock').open('a')
try:
    fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
except BlockingIOError:
    sys.exit('Arduino Index already active')
log = build / 'watch.log'

def report(msg):
    print(msg, flush=True)
    log.write_text(time.ctime()+' '+str(os.getpid())+' '+msg+'\n')

def update(files):
    rows = json.loads(db.read_text())
    known = {Path(r['file']): r for r in rows}
    model = next((r for f,r in known.items() if f.suffix=='.ino'), None)
    if model is not None:
        (build/'template.json').write_text(json.dumps(model))
    else:
        model = json.loads((build/'template.json').read_text())
    base = model['arguments'][:-3]
    assert base[-4:] == ['-x','c++','-include','Arduino.h']
    result = [r for f,r in known.items() if not f.is_relative_to(firmware) or f in files]
    for f in sorted(files-known.keys()):
        args = base.copy()
        if f.suffix != '.ino':
            args = args[:-4]
        if f.suffix == '.c':
            args = [s.replace('arm-none-eabi-g++','arm-none-eabi-gcc').replace('gnu++17','gnu11') for s in args if s not in ('-fno-rtti','-fno-exceptions')]
        args += [str(f),'-o',str(build/f.relative_to(firmware).parent/(f.name+'.o'))]
        result.append(dict(directory=str(f.parent),file=str(f),arguments=args))
    if result != rows:
        tmp = db.with_suffix('.json.tmp')
        tmp.write_text(json.dumps(result,indent=2)+'\n')
        tmp.replace(db)
    report('Arduino Index: '+str(len(result))+' sources')

previous = None
while firmware.is_dir():
    try:
        files = {f for f in firmware.rglob('*') if f.suffix in ('.ino','.cpp','.cc','.c') and f.is_file() and not f.is_symlink()}
        fingerprint = (files, db.stat().st_mtime_ns)
        if previous != fingerprint:
            update(files)
            previous = (files,db.stat().st_mtime_ns)
        time.sleep(2)
    except (OSError,ValueError,KeyError,AssertionError) as err:
        report('Check scripts/clion-index.py: '+str(err))
        time.sleep(15)
