"""ROM-free CI checks: exact import helper, launcher gating and backup exclusions."""
import pathlib,subprocess,tempfile,xml.etree.ElementTree as ET
root=pathlib.Path(__file__).resolve().parents[1]
source=root/'achievements/source/gbrecompiled/output'
android='{http://schemas.android.com/apk/res/android}'
for game,pkg in [('SML_DX','sml_dx'),('SML2_DX','sml2_dx')]:
    app=source/game/'android/app';manifest=ET.parse(app/'src/main/AndroidManifest.xml').getroot()
    activities=manifest.find('application').findall('activity')
    launchers=[a for a in activities if a.find('intent-filter') is not None]
    assert len(launchers)==1 and launchers[0].get(android+'name')=='io.gbrecompiled.mobile.RomImportActivity'
    assert launchers[0].get(android+'exported')=='true'
    game_activity=next(a for a in activities if a.get(android+'name').endswith('.GameActivity'))
    assert game_activity.get(android+'exported')=='false'
    import_activity=(app/'src/main/java/io/gbrecompiled/mobile/RomImportActivity.java').read_text(encoding='utf-8')
    assert 'getIntent().getStringExtra("RL_SESSION")' in import_activity
    assert 'game.putExtra("RL_SESSION", session)' in import_activity
    rules=ET.parse(app/'src/main/res/xml/backup_rules.xml').getroot()
    assert {'accounts/','game.gbc','rom-import.tmp'} <= {e.get('path') for e in rules.findall('exclude')}
with tempfile.TemporaryDirectory(prefix='rom-free-ci-') as name:
    temp=pathlib.Path(name);classes=temp/'classes';classes.mkdir()
    first=temp/'first.bin';second=temp/'second.bin'
    first.write_bytes(bytes((i*73+19)%256 for i in range(131072)))
    second.write_bytes(bytes((i*31+29)%256 for i in range(1048576)))
    helper=source/'SML_DX/android/app/src/main/java/io/gbrecompiled/mobile/RomFiles.java'
    subprocess.run(['javac','-d',str(classes),str(helper),str(root/'android/RomFilesTest.java')],check=True)
    subprocess.run(['java','-cp',str(classes),'io.gbrecompiled.mobile.RomFilesTest',str(temp),str(first),str(second)],check=True)
print('PASS: exported import launcher, private game activity, ROM/token backup exclusions, synthetic import tests.')
