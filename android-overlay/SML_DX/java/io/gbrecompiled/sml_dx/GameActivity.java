package io.gbrecompiled.sml_dx;

import android.os.Bundle;
import android.system.Os;
import android.content.*;
import android.content.pm.ActivityInfo;
import android.content.res.Configuration;
import android.hardware.input.InputManager;
import android.view.*;
import android.widget.*;
import android.graphics.Color;
import android.graphics.Canvas;
import android.graphics.Paint;
import android.graphics.RectF;
import android.graphics.Typeface;
import android.graphics.LinearGradient;
import android.graphics.Shader;
import android.graphics.drawable.GradientDrawable;
import android.app.AlertDialog;
import android.provider.Settings;
import org.libsdl.app.SDLActivity;
import io.gbrecompiled.mobile.InputState;
import io.gbrecompiled.mobile.UiStrings;
import io.gbrecompiled.mobile.MobileBridge;
import io.gbrecompiled.mobile.AchievementBridge;
import java.io.*;
import java.util.*;

public final class GameActivity extends SDLActivity implements InputManager.InputDeviceListener {
    private final InputState input=new InputState();
    private FrameLayout overlay,touchControls;
    private LinearLayout bar;
    private Button touchToggle,editDone,menuButton,aspectButton;
    private boolean touchVisible,editing,ready;
    private AlertDialog activeDialog,learningDialog;
    private int learnAction=-1,lastNavigation=0;
    private long nextNavigation=0;
    private String lastInput="Noch keine Eingabe",layoutKey="";
    private TextView inputStatus;
    private InputManager inputManager;
    private final String[] actions={"Rechts","Links","Hoch","Runter","A / Springen","B / Rennen","Select","Start","Schnellvorlauf","Rewind","Menü"};
    private final int[] bits={1,2,4,8,16,32,64,128,256,1<<17,0};
    private final String[] labels={"▶","◀","▲","▼","A","B","Select","Start",">>","↶"};
    private final android.os.Handler handler=new android.os.Handler(android.os.Looper.getMainLooper());
    private final Runnable diagnostics=new Runnable(){public void run(){if(inputStatus!=null){inputStatus.setText(tr(deviceText()+"\n\nLetzte Eingabe: "+lastInput));handler.postDelayed(this,180);}}};
    private boolean german(){return prefs().getString("ui_language","en").equals("de");}
    private String tr(String text){return UiStrings.text(text,german());}
    private SharedPreferences prefs(){return getPreferences(MODE_PRIVATE);}
    @Override protected void onCreate(Bundle state) {
        try {
            File rom=new File(getFilesDir(),"game.gbc");
            // The import launcher verified this private copy before SDL starts.
            if (!rom.isFile()) throw new IOException("Import the matching ROM first.");
            File borderDir=new File(getFilesDir(),"borders");
            if(!borderDir.isDirectory()&&!borderDir.mkdirs())throw new IOException("Could not create frame directory.");
            copyAsset("borders/gameboy-color-frame.png",new File(borderDir,"gameboy-color-frame.png"));
            configurePixelGraphics();configureFeatureControls();
            Os.setenv("SML_UI_DENSITY",Float.toString(getResources().getDisplayMetrics().scaledDensity),true);
            Os.setenv("GBRECOMP_STATE_DIR",getFilesDir().getAbsolutePath(),true);
            Os.setenv("GBRECOMP_ROM_PATH",rom.getAbsolutePath(),true);
            Os.setenv("GBRECOMP_NO_LAUNCHER","1",true);Os.setenv("GBRECOMP_STRICT_STATIC","1",true);
        }catch(Exception e){throw new IllegalStateException("Spieldaten konnten nicht geladen werden",e);}
        super.onCreate(state);AchievementBridge.attach(this);if(state!=null){documentTransfer=state.getBoolean("save_picker",false);transferOperation=state.getInt("save_operation",0);String saveFile=state.getString("save_file");if(saveFile!=null)transferFile=new File(saveFile);}ready=true;if(documentTransfer){pickerWaiting=true;MobileBridge.command(5,1);}MobileBridge.command(6,german()?1:0);
        overlay=new FrameLayout(this);addContentView(overlay,new FrameLayout.LayoutParams(-1,-1));
        touchControls=new FrameLayout(this);overlay.addView(touchControls,new FrameLayout.LayoutParams(-1,-1));
        bar=new LinearLayout(this);bar.setOrientation(LinearLayout.HORIZONTAL);bar.setBackgroundColor(0xff162532);
        overlay.addView(bar,new FrameLayout.LayoutParams(-1,dp(52),Gravity.TOP));
        menuButton=command(bar,"Menü",this::mainMenu);
        aspectButton=command(bar,"Bildformat",()->{MobileBridge.command(1,(MobileBridge.state()&15)==0?1:0);handler.postDelayed(()->{},180);});
        touchVisible=prefs().getBoolean("touch_controls_visible",true);
        touchToggle=command(bar,touchVisible?"Tasten aus":"Tasten ein",()->{touchVisible=!touchVisible;prefs().edit().putBoolean("touch_controls_visible",touchVisible).apply();input.clearTouch();send();buildControls();});
        editDone=command(bar,"Fertig",()->{editing=false;editDone.setVisibility(View.GONE);buildControls();mainMenu();});editDone.setVisibility(View.GONE);
        applyOrientation();
        overlay.addOnLayoutChangeListener((v,l,t,r,b,ol,ot,or,ob)->{if(r-l!=or-ol||b-t!=ob-ot){input.clearTouch();send();buildControls();}});
        inputManager=(InputManager)getSystemService(INPUT_SERVICE);inputManager.registerInputDeviceListener(this,handler);
        overlay.post(this::buildControls);
    }
    private void copyAsset(String name,File dest)throws IOException {try(InputStream in=getAssets().open(name);OutputStream out=new FileOutputStream(dest)){byte[] b=new byte[65536];int n;while((n=in.read(b))!=-1)out.write(b,0,n);}}
  private void configurePixelGraphics() throws IOException {
    File marker = new File(getFilesDir(), "pixelklar-v3");
    if (marker.exists()) return;
    File settings = new File(getFilesDir(), "runtime_prefs.ini");
    StringBuilder content = new StringBuilder();
    if (settings.isFile()) {
      try (BufferedReader reader = new BufferedReader(new FileReader(settings))) {
        String line;
        while ((line = reader.readLine()) != null) {
          String key = line.split("=", 2)[0].trim();
          if (!key.equals("shader.active") && !key.equals("video.linear_filter") &&
              !key.equals("window.scale") && !key.equals("video.fullscreen") &&
              !key.equals("video.widescreen") && !key.equals("border.enabled")) {
            content.append(line).append('\n');
          }
        }
      }
    }
    content.append("window.scale=6\nvideo.fullscreen=1\nvideo.linear_filter=0\nvideo.widescreen=0\nshader.active=sharp\nborder.enabled=1\n");
    try (FileWriter writer = new FileWriter(settings)) { writer.write(content.toString()); }
    if (!marker.createNewFile()) throw new IOException("Grafikeinstellungen konnten nicht gespeichert werden");
  }


  private void configureFeatureControls() throws IOException {
    File dir = new File(getFilesDir(), "cheats/SML_DX");
    if (!dir.exists() && !dir.mkdirs()) throw new IOException("Cheat-Verzeichnis nicht verfuegbar");
    try (InputStream input=getAssets().open("cheats/SML_DX/spiel.cht"); OutputStream output=new FileOutputStream(new File(dir,"spiel.cht"))) {
      byte[] bytes=new byte[4096]; int count;
      while((count=input.read(bytes))!=-1) output.write(bytes,0,count);
    }
    File marker=new File(getFilesDir(),"funktionen-v3");
    if(marker.exists()) return;
    File settings=new File(getFilesDir(),"runtime_prefs.ini");
    StringBuilder content=new StringBuilder();
    if(settings.isFile()) try(BufferedReader reader=new BufferedReader(new FileReader(settings))) {
      String line; while((line=reader.readLine())!=null) {
        String key=line.split("=",2)[0].trim();
        if(!key.startsWith("controller.rewind.") && !key.startsWith("controller.toggle_max_speed.") &&
           !key.startsWith("controller.fast_forward.") && !key.startsWith("keyboard.rewind.") &&
           !key.startsWith("keyboard.fast_forward.") && !key.startsWith("keyboard.toggle_menu.")) content.append(line).append('\n');
      }
    }
    content.append("controller.rewind.0=axis:4:+\ncontroller.rewind.1=none\ncontroller.toggle_max_speed.0=none\ncontroller.toggle_max_speed.1=none\ncontroller.fast_forward.0=axis:5:+\ncontroller.fast_forward.1=none\nkeyboard.rewind.0=key:21\nkeyboard.rewind.1=none\nkeyboard.fast_forward.0=key:43\nkeyboard.fast_forward.1=none\nkeyboard.toggle_menu.0=key:67\nkeyboard.toggle_menu.1=none\n");
    try(FileWriter writer=new FileWriter(settings)){writer.write(content.toString());}
    marker.createNewFile();
  }

    // SDL's fixed initial window size must not lock the Android orientation.
    @Override public void setOrientationBis(int w,int h,boolean resize,String hint){applyOrientation();}
    private void applyOrientation(){int mode=prefs().getInt("orientation",0);setRequestedOrientation(mode==1?ActivityInfo.SCREEN_ORIENTATION_SENSOR_PORTRAIT:mode==2?ActivityInfo.SCREEN_ORIENTATION_SENSOR_LANDSCAPE:ActivityInfo.SCREEN_ORIENTATION_FULL_SENSOR);}
    @Override public void onConfigurationChanged(Configuration c){super.onConfigurationChanged(c);if(ready){releaseAll();if(editing){editing=false;MobileBridge.command(5,0);editDone.setVisibility(View.GONE);}overlay.post(this::buildControls);}}
    private int dp(float v){return Math.round(v*getResources().getDisplayMetrics().density);}
    private boolean portrait(){return getResources().getConfiguration().orientation==Configuration.ORIENTATION_PORTRAIT;}
    private void send(){if(ready)MobileBridge.command(0,input.mask());}
    private void releaseAll(){input.clear();send();}
    private void updateTouchVisibility(){touchControls.setVisibility(touchVisible||editing?View.VISIBLE:View.GONE);touchToggle.setText(tr(touchVisible?"Tasten aus":"Tasten ein"));}
    private void buildControls(){
        if(overlay==null||overlay.getWidth()==0||overlay.getHeight()==0)return;
        if(activeDialog!=null)activeDialog.getWindow().setLayout(Math.min(overlay.getWidth()-dp(16),dp(600)),-2);
        layoutKey=portrait()?"portrait":"landscape";
        // Portrait reserves a comfortable control deck below the game instead of covering it.
        mLayout.setPadding(0,dp(52),0,portrait()&&(touchVisible||editing)?dp(220):0);
        touchControls.removeAllViews();
        float size=prefs().getInt(layoutKey+"_size",56),opacity=prefs().getInt(layoutKey+"_opacity",65)/100f;
        float w=overlay.getWidth(),h=overlay.getHeight(),sz=dp(size);
        float[][] defaults={{.27f,.81f},{.05f,.81f},{.16f,.69f},{.16f,.93f},{.88f,.76f},{.75f,.88f},{.42f,.94f},{.58f,.94f},{.61f,.74f},{.42f,.74f}};
        for(int i=0;i<10;i++){
            final int action=i;Button button=new Button(this);button.setText(tr(labels[i]));button.setTextSize(i<6?22:12);button.setAllCaps(false);button.setFocusable(false);button.setPadding(0,0,0,0);
            GradientDrawable background=new GradientDrawable();background.setColor(i==4?0xffdc414d:i==5?0xff278eae:0xff263e53);background.setCornerRadius(dp(16));background.setStroke(dp(2),0xff8ab1c8);button.setBackground(background);button.setTextColor(Color.WHITE);button.setAlpha(editing?1:opacity);
            float[][] deck={{.29f,.60f},{.045f,.60f},{.17f,.28f},{.17f,.90f},{.88f,.35f},{.73f,.65f},{.43f,.90f},{.61f,.90f},{.61f,.28f},{.43f,.28f}};
            float defaultX=portrait()?deck[i][0]:defaults[i][0];
            float defaultY=portrait()?(h-dp(220)+dp(220)*deck[i][1])/h:defaults[i][1];
            float nx=prefs().getFloat(layoutKey+"_x"+i,defaultX),ny=prefs().getFloat(layoutKey+"_y"+i,defaultY);
            FrameLayout.LayoutParams lp=new FrameLayout.LayoutParams((int)sz,(int)sz);touchControls.addView(button,lp);
            button.setX(Math.max(0,Math.min(w-sz,nx*w-sz/2)));button.setY(Math.max(dp(54),Math.min(h-sz,ny*h-sz/2)));
            final float[] drag=new float[4];
            button.setOnTouchListener((v,event)->{
                int eventAction=event.getActionMasked();
                if(editing){
                    if(eventAction==MotionEvent.ACTION_DOWN){drag[0]=event.getRawX();drag[1]=event.getRawY();drag[2]=v.getX();drag[3]=v.getY();}
                    if(eventAction==MotionEvent.ACTION_MOVE){v.setX(Math.max(0,Math.min(w-sz,drag[2]+event.getRawX()-drag[0])));v.setY(Math.max(dp(54),Math.min(h-sz,drag[3]+event.getRawY()-drag[1])));}
                    if(eventAction==MotionEvent.ACTION_UP||eventAction==MotionEvent.ACTION_CANCEL)prefs().edit().putFloat(layoutKey+"_x"+action,(v.getX()+sz/2)/w).putFloat(layoutKey+"_y"+action,(v.getY()+sz/2)/h).apply();
                }else{
                    if(eventAction==MotionEvent.ACTION_DOWN){input.touch(action,bits[action],true);v.setAlpha(1);send();}
                    if(eventAction==MotionEvent.ACTION_UP||eventAction==MotionEvent.ACTION_CANCEL){input.touch(action,bits[action],false);v.setAlpha(opacity);send();}
                }return true;
            });
        }updateTouchVisibility();
    }
    private Button command(LinearLayout parent,String text,Runnable action){Button b=new Button(this);b.setText(tr(text));b.setTextSize(15);b.setAllCaps(false);b.setFocusable(parent!=bar);b.setPadding(dp(4),0,dp(4),0);b.setOnClickListener(v->action.run());parent.addView(b,new LinearLayout.LayoutParams(0,-1,1));return b;}
    private LinearLayout page(){LinearLayout p=new LinearLayout(this);p.setOrientation(LinearLayout.VERTICAL);p.setPadding(dp(12),dp(4),dp(12),dp(4));return p;}
    private void tile(LinearLayout p,String a,Runnable aa,String b,Runnable bb){LinearLayout row=new LinearLayout(this);p.addView(row,new LinearLayout.LayoutParams(-1,dp(48)));command(row,a,aa);command(row,b,bb);}
    private void show(String title,View content){
        MobileBridge.command(5,1);releaseAll();
        if(activeDialog!=null){activeDialog.setOnDismissListener(null);activeDialog.dismiss();}
        inputStatus=null;handler.removeCallbacks(diagnostics);
        activeDialog=new AlertDialog(this){
            @Override public boolean dispatchGenericMotionEvent(MotionEvent event){return handlePadMotion(event)||super.dispatchGenericMotionEvent(event);}
        };
        activeDialog.setTitle(tr(title));activeDialog.setView(content);activeDialog.setButton(AlertDialog.BUTTON_POSITIVE,tr("Weiterspielen"),(d,w)->{});
        activeDialog.setOnDismissListener(d->{activeDialog=null;learnAction=-1;inputStatus=null;handler.removeCallbacks(diagnostics);releaseAll();MobileBridge.command(5,0);});
        activeDialog.show();activeDialog.getWindow().setLayout(Math.min(overlay.getWidth()-dp(16),dp(600)),-2);
        // Dialogs have their own Window: retain controller remapping/testing here too.
        activeDialog.setOnKeyListener((d,key,event)->handlePadKey(event));
    }
    private static final int SAVE_DOCUMENT=7301;
    private boolean documentTransfer;
    private boolean pickerWaiting;
    private int transferOperation;
    private File transferFile;
    private void saveMenu(){
        LinearLayout p=page();
        tile(p,"Export checkpoint",()->pickSave(1),"Import checkpoint",()->confirmImport(2));
        tile(p,"Export .sav",()->pickSave(3),"Import .sav / .srm",()->confirmImport(4));
        TextView help=new TextView(this);help.setTextSize(15);
        help.setText(tr("Checkpoints: same game, platform and compatible build.")+"\n"+tr("Imports create an automatic backup. .sav import restarts the game."));p.addView(help);
        tile(p,"Export latest backup",this::exportBackup,"Back",this::mainMenu);show("Save games",p);
    }
    private void confirmImport(int op){
        new AlertDialog.Builder(this).setTitle(tr("Import save"))
            .setMessage(tr("Import replaces current progress. An automatic backup is created first. Continue?"))
            .setNegativeButton(tr("Cancel"),null).setPositiveButton(tr("Import"),(d,w)->pickSave(op)).show();
    }
    private void pickSave(int op){
        if(documentTransfer)return;
        documentTransfer=true;pickerWaiting=true;transferOperation=op;releaseAll();MobileBridge.command(5,1);
        if(activeDialog!=null){activeDialog.setOnDismissListener(null);activeDialog.dismiss();activeDialog=null;}
        Intent intent=new Intent(op==2||op==4?Intent.ACTION_OPEN_DOCUMENT:Intent.ACTION_CREATE_DOCUMENT);
        intent.addCategory(Intent.CATEGORY_OPENABLE);intent.setType(op==2||op==4?"*/*":"application/octet-stream");
        if(op!=2&&op!=4)intent.putExtra(Intent.EXTRA_TITLE,"SML_DX"+(op==3?".sav":op==5?"-backup.smlsave":".smlsave"));
        try{startActivityForResult(intent,SAVE_DOCUMENT);}catch(Exception e){finishTransfer("Cannot open the system file picker.");}
    }
    private void exportBackup(){
        File[] files=new File(getFilesDir(),"Save Backups").listFiles((dir,name)->name.endsWith(".smlsave"));
        if(files==null||files.length==0){Toast.makeText(this,tr("No import backup exists yet."),Toast.LENGTH_LONG).show();return;}
        Arrays.sort(files,(a,b)->Long.compare(b.lastModified(),a.lastModified()));transferFile=files[0];pickSave(5);
    }
    @Override protected void onSaveInstanceState(Bundle state){super.onSaveInstanceState(state);state.putBoolean("save_picker",documentTransfer&&pickerWaiting);state.putInt("save_operation",transferOperation);if(transferFile!=null)state.putString("save_file",transferFile.getAbsolutePath());}
    @Override protected void onActivityResult(int request,int result,Intent data){
        if(request!=SAVE_DOCUMENT){super.onActivityResult(request,result,data);return;}
        if(!documentTransfer)return;
        pickerWaiting=false;
        if(result!=RESULT_OK||data==null||data.getData()==null){finishTransfer(null);return;}
        android.net.Uri uri=data.getData();
        if(transferOperation==5){copyExport(uri,transferFile);return;}
        transferFile=new File(getCacheDir(),"save-transfer-"+System.nanoTime()+".tmp");
        if(transferOperation==2||transferOperation==4){
            new Thread(()->{
                try(InputStream in=getContentResolver().openInputStream(uri);OutputStream out=new FileOutputStream(transferFile)){
                    boundedCopy(in,out);handler.post(()->requestNativeSave(uri));
                }catch(Exception e){handler.post(()->finishTransfer("Cannot read or write this file."));}
            },"SaveImport").start();
        }else requestNativeSave(uri);
    }
    private static void boundedCopy(InputStream in,OutputStream out)throws IOException{
        if(in==null||out==null)throw new IOException("No stream");byte[] bytes=new byte[32768];long total=0;int n;
        while((n=in.read(bytes))!=-1){total+=n;if(total>64L*1024*1024)throw new IOException("Save too large");out.write(bytes,0,n);}if(total==0)throw new IOException("Empty save");
    }
    private void requestNativeSave(android.net.Uri uri){
        MobileBridge.command(5,1);
        int accepted=MobileBridge.requestSave(transferOperation,transferFile.getAbsolutePath());
        if(accepted!=1){finishTransfer("Save transfer is busy. Please try again.");return;}
        handler.postDelayed(new Runnable(){public void run(){
            int result=MobileBridge.saveResult();if(result==0){handler.postDelayed(this,50);return;}
            if(result==1&&(transferOperation==1||transferOperation==3)){copyExport(uri,transferFile);return;}
            finishTransfer(result==1?(transferOperation==4?"Imported. Restarting game.":"Save transfer completed."):
                result==-6?"This .sav/.srm file is empty. No saved progress was found. Current progress is unchanged.":result==-3?"Backup failed. Nothing was imported.":result==-1?"Incompatible or damaged save. Current progress is unchanged.":"Cannot read or write this file.");
        }},50);
    }
    private void copyExport(android.net.Uri uri,File source){
        new Thread(()->{
            try(InputStream in=new FileInputStream(source);OutputStream out=getContentResolver().openOutputStream(uri,"wt")){
                boundedCopy(in,out);handler.post(()->finishTransfer("Save transfer completed."));
            }catch(Exception e){handler.post(()->finishTransfer("Cannot read or write this file."));}
        },"SaveExport").start();
    }
    private void finishTransfer(String message){
        if(transferFile!=null&&transferFile.getParentFile().equals(getCacheDir()))transferFile.delete();
        transferFile=null;documentTransfer=false;pickerWaiting=false;transferOperation=0;
        if(message!=null)Toast.makeText(this,tr(message),Toast.LENGTH_LONG).show();saveMenu();
    }

    private void achievementMenu(){
        if(activeDialog!=null){activeDialog.setOnDismissListener(null);activeDialog.dismiss();activeDialog=null;}
        releaseAll();MobileBridge.command(5,1);
        AchievementBridge.open(this,()->{MobileBridge.command(5,0);mainMenu();});
    }
    private void mainMenu(){if(editing||documentTransfer)return;LinearLayout p=page();tile(p,"Cheats",this::cheatMenu,"Bild & Lage",this::displayMenu);tile(p,"Touch-Steuerung",this::touchMenu,"Gamepad",this::gamepadMenu);boolean fast=(MobileBridge.state()&1024)!=0;tile(p,fast?"Tempo: 4× → 1×":"Tempo: 1× → 4×",()->{MobileBridge.command(3,fast?100:400);activeDialog.dismiss();},"1 Sekunde zurück",()->MobileBridge.command(4,1));LinearLayout saveRow=new LinearLayout(this);p.addView(saveRow,new LinearLayout.LayoutParams(-1,dp(48)));command(saveRow,"Save games",this::saveMenu);command(saveRow,"Achievements",this::achievementMenu);show("Spielmenü",p);}
    private void cheatMenu(){LinearLayout p=page();int mask=(MobileBridge.state()>>4)&31;String[] names=false?new String[]{"999 Münzen","Zeit einfrieren"}:new String[]{"99 Leben","Zeit einfrieren","99 Münzen"};final int[] selected={mask};for(int i=0;i<names.length;i++){final int index=i;Switch toggle=new Switch(this);toggle.setText(tr(names[i]));toggle.setTextSize(18);toggle.setMinHeight(dp(52));toggle.setChecked((mask&(1<<i))!=0);toggle.setOnCheckedChangeListener((v,on)->{selected[0]=on?selected[0]|(1<<index):selected[0]&~(1<<index);MobileBridge.command(2,selected[0]);});p.addView(toggle);}show("Cheats",p);}
    private void displayMenu(){LinearLayout p=page();tile(p,"Original",()->MobileBridge.command(1,0),german()?"4:3 ohne Rahmen":"4:3 without frame",()->MobileBridge.command(1,1));tile(p,"Hochformat",()->{prefs().edit().putInt("orientation",1).apply();applyOrientation();},"Querformat",()->{prefs().edit().putInt("orientation",2).apply();applyOrientation();});tile(p,"Automatisch drehen",()->{prefs().edit().putInt("orientation",0).apply();applyOrientation();},"Language / Sprache",this::languageMenu);show("Bild & Lage",p);}
    private void languageMenu(){LinearLayout p=page();tile(p,"English",()->setLanguage(false),"Deutsch",()->setLanguage(true));show("Language / Sprache",p);}
    private void setLanguage(boolean de){prefs().edit().putString("ui_language",de?"de":"en").apply();MobileBridge.command(6,de?1:0);lastInput=tr("Noch keine Eingabe");menuButton.setText(tr("Menü"));aspectButton.setText(tr("Bildformat"));touchToggle.setText(tr(touchVisible?"Tasten aus":"Tasten ein"));editDone.setText(tr("Fertig"));buildControls();languageMenu();}
    private void slider(LinearLayout p,String label,String key,int min,int max,int fallback){TextView text=new TextView(this);int value=prefs().getInt(key,fallback);text.setText(tr(label)+": "+value);text.setTextSize(16);p.addView(text);SeekBar seek=new SeekBar(this);seek.setMax(max-min);seek.setProgress(value-min);seek.setMinimumHeight(dp(44));p.addView(seek);seek.setOnSeekBarChangeListener(new SeekBar.OnSeekBarChangeListener(){public void onStartTrackingTouch(SeekBar s){}public void onStopTrackingTouch(SeekBar s){buildControls();}public void onProgressChanged(SeekBar s,int progress,boolean user){if(user){prefs().edit().putInt(key,progress+min).apply();text.setText(tr(label)+": "+(progress+min));}}});}
    private void touchMenu(){LinearLayout p=page();slider(p,"Tastengröße",layoutKey+"_size",44,84,56);slider(p,"Deckkraft (%)",layoutKey+"_opacity",25,100,65);tile(p,"Tasten verschieben",()->{activeDialog.dismiss();editing=true;MobileBridge.command(5,1);editDone.setVisibility(View.VISIBLE);releaseAll();buildControls();Toast.makeText(this,tr("Tasten ziehen, dann oben Fertig tippen"),Toast.LENGTH_LONG).show();},"Layout zurücksetzen",()->{SharedPreferences.Editor e=prefs().edit();for(int i=0;i<10;i++){e.remove(layoutKey+"_x"+i);e.remove(layoutKey+"_y"+i);}e.remove(layoutKey+"_size");e.remove(layoutKey+"_opacity");e.apply();buildControls();touchMenu();});show(portrait()?"Touch: Hochformat":"Touch: Querformat",p);}
    private String deviceText(){StringBuilder text=new StringBuilder();for(int id:InputDevice.getDeviceIds()){InputDevice d=InputDevice.getDevice(id);if(d!=null&&isPad(d.getSources()))text.append(d.getName()).append("\n");}return text.length()==0?"Kein Android-Gamepad erkannt":"Erkannt:\n"+text;}
    private void gamepadMenu(){LinearLayout p=page();tile(p,"Eingaben testen",this::testMenu,"Tasten belegen",this::mappingMenu);tile(p,"A / B tauschen",()->{boolean swap=!prefs().getBoolean("swap_ab",false);prefs().edit().putBoolean("swap_ab",swap).apply();Toast.makeText(this,tr(swap?"A/B getauscht":"Standard-A/B"),Toast.LENGTH_SHORT).show();},"Bluetooth",()->{startActivity(new Intent(Settings.ACTION_BLUETOOTH_SETTINGS));});TextView help=new TextView(this);help.setText(tr("GameSir G8+: Android-Modus / GameSir-G8+ verwenden. G-Touch ist für Bildschirm-Mapping. LT = zurück, RT = schnell."));help.setTextSize(15);p.addView(help);show("Gamepad",p);}
    private void testMenu(){LinearLayout p=page();inputStatus=new TextView(this);TextView status=inputStatus;status.setTextSize(17);status.setMinHeight(dp(110));p.addView(status);tile(p,"Zurück",this::gamepadMenu,"Belegung zurücksetzen",()->{SharedPreferences.Editor e=prefs().edit();for(String key:prefs().getAll().keySet())if(key.startsWith("pad_key_"))e.remove(key);e.putBoolean("swap_ab",false).apply();Toast.makeText(this,tr("Gamepad-Belegung zurückgesetzt"),Toast.LENGTH_SHORT).show();});show("Controller-Test",p);inputStatus=status;handler.post(diagnostics);}
    private void mappingMenu(){mappingPage(0);}
    private void mappingPage(int page){LinearLayout p=page();for(int row=0;row<3;row++){final int a=page*6+row*2,b=a+1;tile(p,actions[a],()->learn(a),b<actions.length?actions[b]:"Zurück",b<actions.length?()->learn(b):this::gamepadMenu);}show(page==0?"Belegung: Richtung & A/B":"Belegung: Start & Extras",p);activeDialog.getButton(AlertDialog.BUTTON_POSITIVE).setText(tr(page==0?"Weitere Tasten →":"← Richtung & A/B"));activeDialog.getButton(AlertDialog.BUTTON_POSITIVE).setOnClickListener(v->mappingPage(1-page));}
    private void learn(int action){learnAction=action;learningDialog=new AlertDialog.Builder(this).setTitle(tr(actions[action])).setMessage(tr("Jetzt die gewünschte Controller-Taste drücken.")).setNegativeButton(tr("Abbrechen"),(d,w)->learnAction=-1).create();learningDialog.setOnKeyListener((d,key,event)->handlePadKey(event));learningDialog.show();learningDialog.setOnDismissListener(d->{learnAction=-1;learningDialog=null;});}
    private static boolean isPad(int source){return (source&InputDevice.SOURCE_GAMEPAD)==InputDevice.SOURCE_GAMEPAD||(source&InputDevice.SOURCE_JOYSTICK)==InputDevice.SOURCE_JOYSTICK;}
    private boolean padEvent(KeyEvent e){InputDevice device=e.getDevice();return isPad(e.getSource())||(device!=null&&isPad(device.getSources()))||KeyEvent.isGamepadButton(e.getKeyCode());}
    private int actionFor(int key){int stored=prefs().getInt("pad_key_"+key,-1);if(stored>=0&&stored<actions.length)return stored;switch(key){case KeyEvent.KEYCODE_DPAD_RIGHT:return 0;case KeyEvent.KEYCODE_DPAD_LEFT:return 1;case KeyEvent.KEYCODE_DPAD_UP:return 2;case KeyEvent.KEYCODE_DPAD_DOWN:return 3;case KeyEvent.KEYCODE_BUTTON_A:case KeyEvent.KEYCODE_BUTTON_X:return prefs().getBoolean("swap_ab",false)?5:4;case KeyEvent.KEYCODE_BUTTON_B:case KeyEvent.KEYCODE_BUTTON_Y:return prefs().getBoolean("swap_ab",false)?4:5;case KeyEvent.KEYCODE_BUTTON_SELECT:case KeyEvent.KEYCODE_BACK:return 6;case KeyEvent.KEYCODE_BUTTON_START:return 7;case KeyEvent.KEYCODE_BUTTON_R2:case KeyEvent.KEYCODE_BUTTON_R1:return 8;case KeyEvent.KEYCODE_BUTTON_L2:case KeyEvent.KEYCODE_BUTTON_L1:return 9;case KeyEvent.KEYCODE_BUTTON_THUMBL:case KeyEvent.KEYCODE_BUTTON_THUMBR:case KeyEvent.KEYCODE_BUTTON_MODE:case KeyEvent.KEYCODE_MENU:return 10;default:return -1;}}
    private boolean handlePadKey(KeyEvent e){
        if(!ready||!padEvent(e))return false;
        boolean down=e.getAction()==KeyEvent.ACTION_DOWN;int key=e.getKeyCode();lastInput=KeyEvent.keyCodeToString(key)+(down?" ↓":" ↑");
        if(learnAction>=0){if(down&&e.getRepeatCount()==0){prefs().edit().putInt("pad_key_"+key,learnAction).apply();learnAction=-1;releaseAll();if(learningDialog!=null)learningDialog.dismiss();Toast.makeText(this,tr("Taste gespeichert"),Toast.LENGTH_SHORT).show();}return true;}
        int action=actionFor(key);
        if(action==10){if(down&&e.getRepeatCount()==0){if(activeDialog!=null)activeDialog.dismiss();else mainMenu();}return true;}
        if(activeDialog!=null){
            if(inputStatus!=null)return true;
            if(key==KeyEvent.KEYCODE_BUTTON_A){activeDialog.dispatchKeyEvent(new KeyEvent(e.getAction(),KeyEvent.KEYCODE_DPAD_CENTER));return true;}
            if(key==KeyEvent.KEYCODE_BUTTON_B){if(down&&e.getRepeatCount()==0)activeDialog.dismiss();return true;}
            if(key>=KeyEvent.KEYCODE_DPAD_UP&&key<=KeyEvent.KEYCODE_DPAD_RIGHT)return false;
            return true;
        }
        if(editing)return true;
        if(action>=0){input.button(e.getDeviceId(),key,bits[action],down);send();}
        return true; // Avoid duplicate routing through SDL's mapping-dependent path.
    }
    @Override public boolean dispatchKeyEvent(KeyEvent event){if(handlePadKey(event))return true;if(ready&&event.getKeyCode()==KeyEvent.KEYCODE_F10){if(event.getAction()==KeyEvent.ACTION_DOWN&&event.getRepeatCount()==0)mainMenu();return true;}return super.dispatchKeyEvent(event);}
    private float axis(MotionEvent e,int a){return e.getAxisValue(a);}
    private boolean handlePadMotion(MotionEvent e){InputDevice device=e.getDevice();if(!ready||(!isPad(e.getSource())&&(device==null||!isPad(device.getSources()))))return false;if(e.getActionMasked()!=MotionEvent.ACTION_MOVE)return true;float deadzone=.2f;if(device!=null){InputDevice.MotionRange range=device.getMotionRange(MotionEvent.AXIS_X,e.getSource());if(range!=null)deadzone=Math.max(deadzone,range.getFlat());}int mask=InputState.analog(axis(e,MotionEvent.AXIS_X),axis(e,MotionEvent.AXIS_Y),axis(e,MotionEvent.AXIS_HAT_X),axis(e,MotionEvent.AXIS_HAT_Y),Math.max(axis(e,MotionEvent.AXIS_LTRIGGER),axis(e,MotionEvent.AXIS_BRAKE)),Math.max(axis(e,MotionEvent.AXIS_RTRIGGER),axis(e,MotionEvent.AXIS_GAS)),deadzone);lastInput=String.format(java.util.Locale.ROOT,"Stick %.2f / %.2f · LT %.2f · RT %.2f",axis(e,MotionEvent.AXIS_X),axis(e,MotionEvent.AXIS_Y),axis(e,MotionEvent.AXIS_LTRIGGER),axis(e,MotionEvent.AXIS_RTRIGGER));if(activeDialog!=null&&inputStatus==null&&learnAction<0){
            int navigation=mask&15;long now=android.os.SystemClock.uptimeMillis();
            if(navigation!=0&&(navigation!=lastNavigation||now>=nextNavigation)){
                int key=(navigation&4)!=0?KeyEvent.KEYCODE_DPAD_UP:(navigation&8)!=0?KeyEvent.KEYCODE_DPAD_DOWN:(navigation&2)!=0?KeyEvent.KEYCODE_DPAD_LEFT:KeyEvent.KEYCODE_DPAD_RIGHT;
                activeDialog.dispatchKeyEvent(new KeyEvent(KeyEvent.ACTION_DOWN,key));activeDialog.dispatchKeyEvent(new KeyEvent(KeyEvent.ACTION_UP,key));nextNavigation=now+220;
            }lastNavigation=navigation;
        }
        input.axes(e.getDeviceId(),activeDialog==null&&!editing?mask:0);send();return true;}
    @Override public boolean dispatchGenericMotionEvent(MotionEvent e){return handlePadMotion(e)||super.dispatchGenericMotionEvent(e);}
    @Override public void onBackPressed(){if(documentTransfer)return;if(activeDialog!=null)activeDialog.dismiss();else mainMenu();}
    @Override public void onWindowFocusChanged(boolean focused){super.onWindowFocusChanged(focused);if(ready&&!focused)releaseAll();}
    @Override protected void onPause(){if(ready&&!documentTransfer){releaseAll();MobileBridge.command(5,0);if(editing){editing=false;editDone.setVisibility(View.GONE);}if(activeDialog!=null)activeDialog.dismiss();}super.onPause();}
    @Override protected void onDestroy(){if(inputManager!=null)inputManager.unregisterInputDeviceListener(this);handler.removeCallbacksAndMessages(null);super.onDestroy();}
    @Override public void onInputDeviceAdded(int id){}
    @Override public void onInputDeviceChanged(int id){input.remove(id);send();}
    @Override public void onInputDeviceRemoved(int id){input.remove(id);send();}
}

