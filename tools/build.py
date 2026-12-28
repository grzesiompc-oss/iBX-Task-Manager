#!/usr/bin/env python3
"""Build the public Release only, using an externally installed Open Watcom."""
import hashlib
import json
import os
from pathlib import Path
import shutil
import struct
import subprocess
import sys
sys.dont_write_bytecode = True
from runtime import verify_runtime, verify_linked_modules
from pe_layout import omit_bss

ROOT = Path(__file__).resolve().parents[1]
SOURCES = ('clocks', 'core', 'cpuguard', 'graphics', 'hardware', 'launch', 'licensing', 'main', 'measure', 'navigation', 'performance', 'presentation', 'restart', 'scheduler', 'settings', 'startup', 'startup_folders', 'startup_own', 'startup_policy', 'startup_text', 'swap', 'swapconfig', 'tasks', 'tray', 'tray_balloon', 'tray_menu')

def build():
    location = os.environ.get('IBXTM_WATCOM') or os.environ.get('WATCOM')
    if not location:
        raise SystemExit('Set IBXTM_WATCOM to your Open Watcom installation; see BUILD.md.')
    if os.environ.get('IBXTM_VARIANT', 'Release') != 'Release':
        raise SystemExit('This source distribution builds Release only.')
    tc = Path(location).expanduser().resolve()
    for name in ('wcc386', 'wrc', 'wlink'):
        if not (tc/'binl64'/name).is_file():
            raise SystemExit('Missing binl64/'+name+' in the selected Open Watcom installation.')
    runtime_reference=verify_runtime(ROOT,tc)
    build = ROOT/'build/release'
    ansi = build/'ansi'
    ansi.mkdir(parents=True, exist_ok=True)
    for p in list(ansi.glob('*.c')) + list(ansi.glob('*.h')):
        p.unlink()
    actual = {p.stem for p in (ROOT/'src').glob('*.c')}
    if actual != set(SOURCES):
        raise SystemExit('Unexpected or missing C sources: '+repr(actual ^ set(SOURCES)))
    for p in sorted((ROOT/'src').iterdir()):
        if p.suffix in ('.c', '.h'):
            (ansi/p.name).write_bytes(p.read_text(encoding='utf-8').encode('cp1250'))
    env = os.environ.copy()
    env.update(WATCOM=str(tc), INCLUDE=f'{tc}/h;{tc}/h/nt',
               NT_INCLUDE=f'{tc}/h;{tc}/h/nt', LIB=f'{tc}/lib386;{tc}/lib386/nt')
    env['PATH'] = str(tc/'binl64')+os.pathsep+env.get('PATH', '')
    log = []
    def run(args):
        result = subprocess.run([str(x) for x in args], cwd=build, env=env,
                                stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
        log.extend(['$ '+' '.join(str(x) for x in args), result.stdout])
        (build/'compile.log').write_text('\n'.join(log), encoding='utf-8')
        if result.returncode:
            raise SystemExit(result.stdout)
    for name in SOURCES:
        run([tc/'binl64/wcc386', '-bt=nt', '-mf', '-3r', '-os', '-s', '-zq', '-zl',
             '-w4', '-we', '-dWINVER=0x0400', '-d_WIN32_WINNT=0x0400',
             '-d_WIN32_IE=0x0400', '-i=ansi', '-fo='+name+'.obj', 'ansi/'+name+'.c'])
    for name in ('IBXTM.ICO', 'IBXTM.RC'):
        shutil.copyfile(ROOT/'assets'/name, build/name)
    def crlf(text):
        return text.replace('\r\n', '\n').replace('\r', '\n').replace('\n', '\r\n')
    intro=(ROOT/'assets/LICINFO.TXT').read_text(encoding='utf-8')
    mit=(ROOT/'LICENSE').read_text(encoding='ascii')
    watcom=(ROOT/'licenses/OPENWATCOM.TXT').read_text(encoding='ascii')
    legal=crlf(intro.rstrip()+'\n\n===== MIT License =====\n\n'+mit+
               '\n===== Sybase Open Watcom Public License version 1.0 =====\n\n'+watcom)
    payload=legal.encode('cp1250')+b'\0'
    if len(payload)>30000 or b'\0' in payload[:-1]:
        raise SystemExit('License resource exceeds the classic edit control budget or contains NUL.')
    (build/'LICDATA.BIN').write_bytes(payload)
    run([tc/'binl64/wrc', '-q', '-r', '-bt=nt', '-fo=IBXTM.res', 'IBXTM.RC'])
    (build/'app.lnk').write_text(
        "system nt_win\noption nodefaultlibs\noption start='_IBXStart@0'\noption quiet\noption map=IBXTM.map\n"
        'option stack=65536\noption heapsize=65536\noption version=0.7\n'
        'name IBXTM.EXE\noption resource=IBXTM.res\n'+
        ''.join('file '+name+'.obj\n' for name in SOURCES)+
        'library comctl32, shell32, comdlg32, advapi32, gdi32, user32, kernel32, clib3r\n', encoding='ascii')
    run([tc/'binl64/wlink', '@app.lnk'])
    verify_linked_modules(build/'IBXTM.map',runtime_reference)
    exe = build/'IBXTM.EXE'
    data = bytearray(exe.read_bytes())
    pe = struct.unpack_from('<I', data, 0x3c)[0]
    struct.pack_into('<I', data, pe+8, 0)
    opt = pe+24
    resource = struct.unpack_from('<I', data, opt+112)[0]
    sections = opt+struct.unpack_from('<H', data, pe+20)[0]
    for i in range(struct.unpack_from('<H', data, pe+6)[0]):
        q = sections+40*i
        va, size, offset = struct.unpack_from('<III', data, q+12)
        if va <= resource < va+size:
            base = offset+resource-va
            seen = set()
            def normalize(relative):
                assert relative not in seen
                seen.add(relative)
                r = base+relative
                assert base <= r and r+16 <= offset+size
                struct.pack_into('<I', data, r+4, 0)
                count = sum(struct.unpack_from('<HH', data, r+12))
                assert r+16+8*count <= offset+size
                for j in range(count):
                    child = struct.unpack_from('<I', data, r+20+j*8)[0]
                    if child & 0x80000000:
                        normalize(child & 0x7fffffff)
            normalize(0)
            break
    else:
        raise SystemExit('Application icon resources are missing.')
    data,layout=omit_bss(bytes(data),(build/'IBXTM.map').read_text())
    (build/'pe-layout.json').write_text(json.dumps(layout,indent=2)+'\n')
    exe.write_bytes(data)
    (ROOT/'dist').mkdir(exist_ok=True)
    (ROOT/'dist/IBXTM.EXE').write_bytes(data)
    result = {'version':'0.7.0', 'variant':'Release', 'filename':'IBXTM.EXE',
              'bytes':len(data), 'sha256':hashlib.sha256(data).hexdigest(),
              'source_encoding':'UTF-8 -> CP1250',
              'source_sha256':{str(p.relative_to(ROOT)):hashlib.sha256(p.read_bytes()).hexdigest()
                               for p in sorted((ROOT/'src').iterdir()) if p.is_file()},
              'tool_sha256':{n:hashlib.sha256((tc/'binl64'/n).read_bytes()).hexdigest()
                             for n in ('wcc386','wrc','wlink')},
              'pe_layout':layout,
              'license_resource_bytes':len(payload),
              'license_resource_sha256':hashlib.sha256(payload).hexdigest()}
    (build/'build.json').write_text(json.dumps(result, indent=2)+'\n')
    print('Release: IBXTM.EXE;',len(data),'bytes; SHA256',result['sha256'])

if __name__ == '__main__':
    if len(sys.argv)>1:
        raise SystemExit('This source package builds Release only; configure IBXTM_WATCOM.')
    build()
