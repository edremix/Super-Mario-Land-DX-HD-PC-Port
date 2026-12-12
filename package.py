"""Build and package this game's ROM-free Windows portable distribution."""
import argparse, hashlib, json, pathlib, re, shutil, subprocess, tempfile, zipfile

def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--payload',type=pathlib.Path,required=True,help='Existing ROM-free game payload folder')
    parser.add_argument('--compiler-bin',type=pathlib.Path,required=True,help='LLVM-MinGW bin folder')
    parser.add_argument('--output',type=pathlib.Path,required=True)
    parser.add_argument('--version',default='2.4.0')
    args=parser.parse_args();root=pathlib.Path(__file__).resolve().parent
    manifest=json.loads((root/'recomplauncher.json').read_text())
    config=(root/'launcher/game_config.h').read_text()
    game=re.search(r'#define GAME_ID L"([A-Z0-9_]+)"',config)[1]
    if not re.fullmatch(r'\d+\.\d+\.\d+',args.version):parser.error('Version must be major.minor.patch')
    required=[game+'.exe','Game.ico','SDL2.dll','libc++.dll','libunwind.dll','libwinpthread-1.dll',
              'libEGL.dll','libGLESv2.dll','zlib1.dll','libgcc_s_seh-1.dll','libstdc++-6.dll',
              'defaults/runtime_prefs.ini','defaults/keybinds.ini','defaults/spiel.cht']
    for name in required:
        if not (args.payload/name).is_file():parser.error('Missing payload file: '+name)
    for path in args.payload.rglob('*'):
        if path.is_symlink():parser.error('Links are not accepted in payloads: '+str(path))
        writable_root=path.parent==args.payload and path.name.lower() in {'imgui.ini','runtime_prefs.ini','keybinds.ini','spieloptionen.ini','ui_language.ini','game.log'}
        if writable_root or path.name.lower()=='recompdata' or re.search(r'\.state\d*$',path.name,re.I) or path.suffix.lower() in {'.gb','.gbc','.srm','.sav','.rtc','.smlsave','.apk','.msi','.zip'} or (path.suffix.lower()=='.exe' and path.name not in {game+'.exe','Launch.exe'}):
            parser.error('Payload contains game data, an installer/archive or an unexpected program: '+str(path))
    args.output.mkdir(parents=True,exist_ok=True)
    with tempfile.TemporaryDirectory(prefix='portable-build-',dir=args.output) as scratch:
        stage=pathlib.Path(scratch)/'payload';shutil.copytree(args.payload,stage)
        # Installed defaults only; never ship writable player data.
        for name in ['recomplauncher.json','RECOMPLAUNCHER.md','RECOMPLAUNCHER-REPORT.md','ACHIEVEMENTS.md','ROM-CHECKSUMS.md','CHANGELOG.md']:
            shutil.copy2(root/name,stage/name)
        notices=root/'docs/Licenses'
        if not notices.is_dir():parser.error('Keep docs/Licenses from the public repository beside this script')
        shutil.copytree(notices,stage/'Documentation/Licenses',dirs_exist_ok=True)
        (stage/'Release.txt').write_text(manifest['name']+'\nRelease '+args.version+' — Windows x64 portable; ROM not included.\n',encoding='utf-8')
        rc=pathlib.Path(scratch)/'launcher.rc'
        version=args.version.replace('.',',')+',0'
        # The resource compiler accepts slash-separated paths and quoted icon names.
        rc.write_text(f'1 ICON "{(stage/"Game.ico").as_posix()}"\n1 VERSIONINFO\n FILEVERSION {version}\n PRODUCTVERSION {version}\n FILEOS 0x40004L\n FILETYPE 1\nBEGIN\n BLOCK "StringFileInfo"\n BEGIN\n  BLOCK "040904b0"\n  BEGIN\n   VALUE "FileVersion", "{args.version}\\0"\n   VALUE "ProductName", "{manifest["name"]}\\0"\n   VALUE "OriginalFilename", "Launch.exe\\0"\n  END\n END\n BLOCK "VarFileInfo"\n BEGIN\n  VALUE "Translation", 0x409, 1200\n END\nEND\n',encoding='utf-8')
        obj=pathlib.Path(scratch)/'launcher-res.o'
        subprocess.run([str(args.compiler_bin/'windres.exe'),str(rc),'-O','coff','-o',str(obj)],check=True)
        subprocess.run([str(args.compiler_bin/'clang++.exe'),'-std=c++17','-O2','-static','-municode','-mwindows',
                        '-I'+str(root/'launcher'),str(root/'launcher/launcher.cpp'),str(obj),'-lshell32','-lbcrypt','-o',str(stage/'Launch.exe')],check=True)
        archive=args.output/(manifest['repo'].split('/')[1]+'-'+args.version+'-Windows-x64-Portable.zip')
        with zipfile.ZipFile(archive,'w',zipfile.ZIP_DEFLATED,compresslevel=9) as output:
            for path in sorted(stage.rglob('*')):
                if path.is_file():output.write(path,path.relative_to(stage).as_posix())
        digest=hashlib.sha256(archive.read_bytes()).hexdigest()
        archive.with_suffix('.zip.sha256').write_text(digest+'  '+archive.name+'\n',encoding='ascii')
        print(archive)

if __name__=='__main__':main()
