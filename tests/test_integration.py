"""Exercise the shipped launcher with a user-supplied ROM in isolated folders."""
import argparse, hashlib, json, os, pathlib, shutil, socket, subprocess, time, zipfile

def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--archive',type=pathlib.Path,required=True)
    ap.add_argument('--rom',type=pathlib.Path,required=True)
    ap.add_argument('--work',type=pathlib.Path,required=True)
    ap.add_argument('--schema',type=pathlib.Path,required=True)
    ap.add_argument('--launcher-probe',type=pathlib.Path,help='Optional child-process fixture instead of the real graphical game')
    args=ap.parse_args();base=args.work.resolve()/str(time.time_ns());base.mkdir(parents=True)
    install=base/'install';install.mkdir();raw=args.rom.read_bytes()
    with zipfile.ZipFile(args.archive) as z:
        assert 'recomplauncher.json' in z.namelist() and 'Launch.exe' in z.namelist()
        assert not any(n.lower().endswith(('.gbc','.gb','.sav','.srm','.apk','.msi')) or n.startswith('recompdata/') for n in z.namelist())
        assert all(raw not in z.read(n) for n in z.namelist())
        z.extractall(install)
    import jsonschema
    manifest=json.loads((install/'recomplauncher.json').read_text())
    jsonschema.validate(manifest,json.loads(args.schema.read_text()))
    game='SML2_DX' if 'Land-2' in manifest['repo'] else 'SML_DX'
    if args.launcher_probe:shutil.copy2(args.launcher_probe,install/(game+'.exe'))
    data=install/'recompdata';exe=install/'Launch.exe'
    env=dict(os.environ,RECOMPLAUNCHER='1',RECOMPLAUNCHER_DATA=str(data),SDL_AUDIODRIVER='dummy')
    for key in ['GBRECOMP_ROM_PATH','GBRECOMP_STATE_DIR','GBRECOMP_ASSET_DIR','SML_ASPECT','GBRECOMP_HEADLESS','SDL_VIDEODRIVER']:
        env.pop(key,None)
    def run(*options,code=0,custom_env=None):
        p=subprocess.run([str(exe),*options],cwd=base,env=custom_env or env,capture_output=True,timeout=15)
        assert p.returncode==code,(options,p.returncode,p.stdout,p.stderr)
        return p.stdout.decode('utf-8')
    no_data=dict(env);no_data.pop('RECOMPLAUNCHER_DATA')
    assert 'data-dir' in run('--prepare',code=2,custom_env=no_data)
    wrong=base/'wrong.gbc';wrong.write_bytes(b'wrong input')
    assert 'wrong-input game' in run('--prepare','--game='+str(wrong),code=4)
    original=base/'Your DX ROM ü.gbc';original.write_bytes(raw)
    assert 'progress 1 ROM ready' in run('--prepare','--game='+str(original))
    kept=data/'content/game.gbc';assert kept.read_bytes()==raw
    original.unlink()
    before=kept.stat().st_mtime_ns
    assert 'progress 1 Already built' in run('--prepare')
    assert kept.stat().st_mtime_ns==before
    assert 'wrong-input game' in run('--prepare','--game='+str(wrong),code=4)
    assert kept.read_bytes()==raw
    pending=kept.with_suffix('.gbc.pending');pending.write_bytes(b'interrupted copy')
    assert 'Already built' in run('--prepare') and not pending.exists()
    # Interrupted first setup has no completed ROM and needs a fresh input.
    kept.unlink();pending.write_bytes(b'interrupted copy')
    assert 'wrong-input game' in run('--prepare',code=4) and not pending.exists()
    assert 'ROM ready' in run('--prepare','--game',str(args.rom.resolve()))
    run('--check')
    override=base/'ignored data';run('--check','--data-dir='+str(override));assert not override.exists()
    (data/'runtime_prefs.ini').write_text('window.scale=3\nvideo.fullscreen=0\nvideo.linear_filter=0\nshader.active=sharp\nborder.enabled=0\n')
    (data/'spieloptionen.ini').write_text('aspect=1\n')
    (data/'ui_language.ini').write_text('language=de\n')
    run('--prepare');assert 'video.fullscreen=0' in (data/'runtime_prefs.ini').read_text()
    # Native game protocol verifies a real renderer startup and clean exit.
    def play(arguments,launch_env,state_dir,expected_aspect=1,expected_language=1):
        if args.launcher_probe:
            run(*arguments,custom_env=launch_env)
            details=json.loads((state_dir/'probe.json').read_text(encoding='utf-8'))
            assert pathlib.Path(details['state'])==state_dir
            assert pathlib.Path(details['assets'])==install
            assert details['no_launcher']=='1' and details['strict']=='1'
            assert pathlib.Path(details['cwd'])==(state_dir if 'RECOMPLAUNCHER_DATA' in launch_env else install)
            assert pathlib.Path(details['rom']).read_bytes()==raw
            return {'probe':True}
        with socket.socket() as reserve:reserve.bind(('127.0.0.1',0));port=reserve.getsockname()[1]
        launch_env=dict(launch_env,GBRECOMP_DEBUG_PORT=str(port))
        proc=subprocess.Popen([str(exe),*arguments],cwd=base,env=launch_env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT)
        try:
            deadline=time.monotonic()+25;last=None
            while time.monotonic()<deadline:
                try:
                    with socket.create_connection(('127.0.0.1',port),timeout=.5) as conn:
                        conn.settimeout(3);stream=conn.makefile('rwb',buffering=0)
                        stream.write(b'{"cmd":"features_state","id":1}\n')
                        while True:
                            line=stream.readline()
                            if not line:raise ConnectionResetError('debug socket closed')
                            state=json.loads(line)
                            if state.get('id')==1:break
                        assert state['ok'] and state['width']==160 and state['aspect']==expected_aspect and state['language']==expected_language,state
                        stream.write(b'{"cmd":"quit","id":2}\n');break
                except (OSError,ValueError) as error:last=error;time.sleep(.1)
            else:raise AssertionError(('native startup timeout',last,proc.poll()))
            assert proc.wait(timeout=10)==0
            assert (state_dir/'Game.log').is_file()
            assert (state_dir/(game+'.sav')).stat().st_size in (2048,8192)
            return state
        finally:
            if proc.poll() is None:
                subprocess.run(['taskkill','/PID',str(proc.pid),'/T','/F'],capture_output=True);proc.wait(timeout=5)
    shipped={p.relative_to(install).as_posix():hashlib.sha256(p.read_bytes()).hexdigest() for p in install.rglob('*') if p.is_file() and data not in p.parents}
    launched=play([],env,data)
    after={p.relative_to(install).as_posix():hashlib.sha256(p.read_bytes()).hexdigest() for p in install.rglob('*') if p.is_file() and data not in p.parents}
    assert shipped==after,'game wrote outside recompdata'
    # Baseline: no new arguments, old SML_DATA_DIR isolation, ROM beside program.
    standalone=base/'standalone data';standalone.mkdir()
    shutil.copy2(kept,install/'game.gbc')
    (standalone/'runtime_prefs.ini').write_text('window.scale=3\nvideo.fullscreen=0\nshader.active=sharp\n')
    baseline=dict(env,SML_DATA_DIR=str(standalone));baseline.pop('RECOMPLAUNCHER');baseline.pop('RECOMPLAUNCHER_DATA')
    baseline_state=play([],baseline,standalone,0,0)
    (install/'game.gbc').unlink()
    if args.launcher_probe:
        assert 'Game.log' in run(code=9,custom_env=dict(env,SML_PROBE_EXIT='9'))
        dll=install/'SDL2.dll';dll.rename(install/'SDL2.dll.held')
        try:run('--check',code=6)
        finally:(install/'SDL2.dll.held').rename(dll)
    report={'game':game,'schema':True,'rom_free_archive':True,'wrong_rom_rejected':True,'retained_copy_and_update_reuse':True,
            'cancelled_setup_recovery':True,'existing_settings_preserved':True,'data_env_precedence':True,
            'real_native_start_and_clean_quit':not bool(args.launcher_probe),'child_contract_and_data_working_directory':True,
            'runtime_write_check_uses_fixture':bool(args.launcher_probe),
            'baseline_without_new_args':True,'baseline_uses_fixture':bool(args.launcher_probe),
            'child_exit_code_and_missing_dependency_checked':bool(args.launcher_probe),
            'launcher_settings_applied':None if args.launcher_probe else {'aspect':launched['aspect'],'language':launched['language']},'baseline':baseline_state}
    (base/'test-report.json').write_text(json.dumps(report,indent=2));print(json.dumps(report,indent=2));print(base)

if __name__=='__main__':main()
