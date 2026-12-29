"""Create an entirely synthetic ROM-free CI fixture (never a game build)."""
import hashlib,json,pathlib,subprocess,sys,zipfile
root=pathlib.Path(__file__).resolve().parents[1]
manifest=json.loads((root/'recomplauncher.json').read_text())
game='SML2_DX' if 'Land-2' in manifest['repo'] else 'SML_DX'
base=root/'ci-fixture';base.mkdir(exist_ok=True)
rom=base/'synthetic.gbc';rom.write_bytes(b'RecompLauncher integration test fixture, not a game.\n'*128)
config=(root/'launcher/game_config.h').read_text()
import re
config=re.sub(r'(#define ROM_SHA256(?:_W)? (?:L)?")[0-9a-f]{64}',lambda m:m[1]+hashlib.sha256(rom.read_bytes()).hexdigest(),config)
(base/'game_config.h').write_text(config)
# Copy beside the synthetic config: quoted includes resolve to the test identity.
(base/'launcher.cpp').write_bytes((root/'launcher/launcher.cpp').read_bytes())
subprocess.run(['cl','/nologo','/std:c++17','/EHsc','/MT','/O2',str(base/'launcher.cpp'),'/Fe'+str(base/'Launch.exe'),'/Fo'+str(base/'launcher.obj'),'/link','/SUBSYSTEM:WINDOWS','shell32.lib','comdlg32.lib','bcrypt.lib','user32.lib'],check=True)
subprocess.run(['cl','/nologo','/std:c++17','/EHsc','/MT','/O2',str(root/'tests/launcher_probe.cpp'),'/Fe'+str(base/'probe.exe'),'/Fo'+str(base/'probe.obj')],check=True)
with zipfile.ZipFile(base/'fixture.zip','w') as archive:
    archive.write(base/'Launch.exe','Launch.exe');archive.write(base/'probe.exe',game+'.exe')
    archive.write(root/'recomplauncher.json','recomplauncher.json')
    for dll in ['SDL2.dll','libc++.dll','libunwind.dll','libwinpthread-1.dll','libEGL.dll','libGLESv2.dll','zlib1.dll','libgcc_s_seh-1.dll','libstdc++-6.dll']:
        archive.writestr(dll,b'fixture: not a real DLL')
    for file in ['runtime_prefs.ini','keybinds.ini','spiel.cht']:archive.writestr('defaults/'+file,b'# synthetic CI default\n')
subprocess.run([sys.executable,str(root/'tests/test_integration.py'),'--archive',str(base/'fixture.zip'),'--rom',str(rom),'--work',str(base/'runs'),'--schema',str(base/'schema.json'),'--launcher-probe',str(base/'probe.exe')],check=True)
