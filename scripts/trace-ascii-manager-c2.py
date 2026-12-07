from pathlib import Path
import argparse, hashlib, os, pty, re, select, subprocess, sys, time, tomllib
ROOT = Path.cwd()
sys.path.insert(0, str(ROOT / 'scripts'))
from ltcg_link import tool_environment, link_command, windows_path, compile_source, remove_files, validate_link_entry
from linked_image import linked_functions, PEImage
import capstone
unit = tomllib.loads((ROOT / 'config/match-units.toml').read_text())['units']['draw-ascii-overlay']
parser = argparse.ArgumentParser(description='Trace VC9 C2 register allocation for the final linked DrawAsciiManager.')
parser.add_argument('--source', default=unit['source'], help='primary C++ translation unit (default: match-unit source)')
parser.add_argument('--tag', default='current', help='short output/build tag [A-Za-z0-9_-]+')
args = parser.parse_args()
if not re.fullmatch(r'[A-Za-z0-9_-]{1,48}', args.tag):
    raise SystemExit('--tag must contain only letters, digits, underscore or hyphen (max 48 chars)')
source = Path(args.source)
if not source.is_absolute(): source = ROOT / source
source = source.resolve()
family = ROOT / unit['output_dir']
outdir = ROOT / '.analysis/th11-c2-trace'
builddir = ROOT / ('build/probe-ltcg/AsciiManagerC2Trace-' + args.tag)
builddir.mkdir(parents=True, exist_ok=True)
source_object = builddir / 'source.ltcg.obj'
compile_source(source, source_object, list(unit['profile']))
objects = [source_object]
for index, support in enumerate(unit['support_sources']):
    kind = 'normal' if support in unit.get('normal_support_sources', []) else 'ltcg'
    objects.append(family / f'support-{index:02d}-{Path(support).stem}.{kind}.obj')
assert all(path.is_file() for path in objects), [str(path) for path in objects if not path.is_file()]
linker, env = tool_environment()
backend = linker.with_name('c2.dll')
backend_hash = hashlib.sha256(backend.read_bytes()).hexdigest()
assert backend_hash == '215c21b66b7769e65fff3ca6a9af498c5a896695abdf69e2412f3c2cacd73c5b', backend_hash
image = builddir / 'source.exe'
map_path = builddir / 'source.map'
pdb = builddir / 'source.pdb'
anchor_object = family / 'link-anchors.obj'
aliases = family / 'link-aliases.rsp'
remove_files([image, map_path, pdb, image.with_suffix('.exp'), image.with_suffix('.lib')])
command = link_command(linker, env, objects, unit['entry'], image, map_path, pdb,
                       anchor_object if anchor_object.is_file() else None,
                       aliases if aliases.is_file() else None)
debugger = [command[0], command[1], 'winedbg.exe', '--gdb', '--no-start',
            windows_path(linker, env), *command[3:]]
master, terminal = pty.openpty()
try:
    with subprocess.Popen(debugger, stdin=terminal, stdout=terminal, stderr=terminal, env=env) as wine:
        os.close(terminal)
        try:
            announcement = b''
            endpoint = None
            deadline = time.monotonic() + 45
            while time.monotonic() < deadline and wine.poll() is None:
                if not select.select([master], [], [], 0.5)[0]: continue
                try: announcement += os.read(master, 4096)
                except OSError: break
                endpoint = re.search(rb'target remote localhost:(\d+)', announcement)
                if endpoint: break
            (outdir / ('ascii-manager-' + args.tag + '-debugger.log')).write_bytes(announcement)
            if not endpoint: raise RuntimeError('No local GDB endpoint announced')
            trace = outdir / ('ascii-manager-' + args.tag + '-regcost.jsonl')
            template = (ROOT / 'scripts/gdb/ascii-manager-c2-regcost.gdb.template').read_text()
            gdb_script = outdir / ('ascii-manager-' + args.tag + '-regcost.gdb.py')
            gdb_script.write_text(template.replace('@PORT@', endpoint[1].decode()).replace('@TRACE@', str(trace)))
            with (outdir / ('ascii-manager-' + args.tag + '-gdb.log')).open('w') as log:
                result = subprocess.run(['gdb', '-q', '-batch', '-x', str(gdb_script)],
                                        stdout=log, stderr=subprocess.STDOUT, timeout=360)
            try: wine.wait(timeout=120)
            except subprocess.TimeoutExpired:
                wine.terminate(); wine.wait(timeout=10)
        finally:
            if wine.poll() is None: wine.terminate()
    print('SOURCE', source.relative_to(ROOT) if source.is_relative_to(ROOT) else source)
    print('SOURCE_SHA256', hashlib.sha256(source.read_bytes()).hexdigest())
    print('C2_SHA256', backend_hash)
    print('CAPSTONE_VERSION', capstone.__version__)
    print('GDB_EXIT', result.returncode, 'WINE_EXIT', wine.returncode)
    print('LINK_FILES', [(p.name, p.stat().st_size) for p in (image,map_path,pdb) if p.exists()])
    if not all(p.is_file() for p in (image,map_path,pdb)):
        raise RuntimeError('link did not complete with PE, MAP and PDB outputs')
    entry = validate_link_entry(image,map_path,pdb,unit['entry'],objects)
    print('ENTRY_VALIDATION', entry)
    funcs = linked_functions(image,map_path,pdb)['functions']
    selected = [f for f in funcs if 'DrawAsciiManager' in str(f.get('symbol',''))]
    if len(selected) != 1: raise RuntimeError(f'expected one DrawAsciiManager PDB contribution, found {selected}')
    f = selected[0]
    address = int(str(f['address']),0); size = int(f['size'])
    pe = PEImage(image); blob = pe.read_address(address,size)
    md = capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
    decoded = list(md.disasm(blob,address))
    disasm_path = outdir / ('DrawAsciiManager-' + args.tag + '-disasm.txt')
    disasm_path.write_text('\n'.join(f'{i.address:08X}: {i.mnemonic:<8} {i.op_str}' for i in decoded)+'\n')
    print('DRAW_ASCII_MANAGER', {k:f.get(k) for k in ('symbol','address','size','object','pdb_object')})
    print('DECODED_INSTRUCTIONS', len(decoded), 'DISASM', str(disasm_path.relative_to(ROOT)))
    print('PROLOGUE')
    print('\n'.join(f'{i.address:08X}: {i.mnemonic:<8} {i.op_str}' for i in decoded[:35]))
    print('ALLOCATOR_PASS_MARKERS')
    s=trace.read_text(errors='replace').replace('\\\\n','\n').replace('\\n','\n') if trace.exists() else ''
    for line in s.splitlines():
        if line.startswith(('TARGET','COLOR_RETURN','TRACE')) or (line.startswith('CHOOSE_ENTRY') and any(x in line for x in ('_record$','_input$','_vm$','_manager$'))): print(line[:3000])
    print('GDB_LOG_TAIL')
    print((outdir / ('ascii-manager-' + args.tag + '-gdb.log')).read_text(errors='replace')[-3000:])
finally:
    try: os.close(master)
    except OSError: pass
