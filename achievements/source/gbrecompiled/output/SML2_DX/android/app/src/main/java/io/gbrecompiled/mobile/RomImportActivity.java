package io.gbrecompiled.mobile;

import android.app.Activity;
import android.content.Intent;
import android.net.Uri;
import android.os.Bundle;
import android.graphics.Color;
import android.view.Gravity;
import android.widget.*;
import java.io.*;
import java.util.concurrent.*;

/** Lightweight launcher: SDL and the guest start only after an exact ROM check. */
public final class RomImportActivity extends Activity {
    private static final int PICK_ROM = 704;
    private final ExecutorService worker = Executors.newSingleThreadExecutor();
    private TextView status;
    private Button select;
    private boolean part2, german, busy;
    private String sha;
    private long size;
    private String tr(String en, String de) { return german ? de : en; }
    @Override public void onCreate(Bundle state) {
        super.onCreate(state);
        part2 = getPackageName().equals("io.gbrecompiled.sml2_dx");
        german = getResources().getConfiguration().getLocales().get(0).getLanguage().equals("de");
        sha = part2 ? "1dd604a91b9ee99ef381cc795da3ae28c72d04ba9de78b355df829e56ce49c46" : "cc71de49e45c331c4a2aeb70ccc5bcb4dfb182b7ba4ec584290bf045ab8bf258";
        size = part2 ? 1048576 : 131072;
        int pad = (int)(24 * getResources().getDisplayMetrics().density);
        ScrollView scroll = new ScrollView(this); scroll.setFillViewport(true);
        LinearLayout box = new LinearLayout(this); box.setOrientation(LinearLayout.VERTICAL);
        box.setPadding(pad,pad,pad,pad); box.setGravity(Gravity.CENTER_VERTICAL); box.setBackgroundColor(0xff162532);
        scroll.addView(box); setContentView(scroll);
        TextView title = new TextView(this); title.setText(part2 ? "Super Mario Land 2 DX" : "Super Mario Land DX"); title.setTextSize(28); title.setTextColor(Color.WHITE); box.addView(title);
        TextView help = new TextView(this); help.setTextSize(19); help.setTextColor(Color.WHITE);
        help.setText(tr("This app contains no ROM. Select your own uncompressed .gbc file. Required: ", "Diese App enthält keine ROM. Wähle deine eigene entpackte .gbc-Datei. Benötigt: ") + (part2 ? "Super Mario Land 2 DX v1.81 (USA)" : "Super Mario Land DX v1.0") + "\n\nSHA-256:\n" + sha);
        help.setTextIsSelectable(true); box.addView(help);
        status = new TextView(this); status.setTextSize(19); status.setTextColor(Color.WHITE); status.setPadding(0,pad,0,pad); box.addView(status);
        select = new Button(this); select.setTextSize(20); select.setMinHeight(pad*3); select.setText(tr("Select ROM", "ROM auswählen")); box.addView(select);
        select.setOnClickListener(v -> pick());
        if (state != null && state.getBoolean("picker")) {
            status.setText(tr("Select a ROM, or cancel to return here.", "Wähle eine ROM oder brich ab, um zurückzukehren."));
        } else checkExisting();
    }
    @Override protected void onSaveInstanceState(Bundle state) { super.onSaveInstanceState(state); state.putBoolean("picker", !busy && !select.isEnabled()); }
    private File rom() { return new File(getFilesDir(), "game.gbc"); }
    private void checkExisting() {
        busy=true; select.setEnabled(false); status.setText(tr("Checking local ROM…", "Lokale ROM wird geprüft…"));
        worker.execute(() -> { boolean valid=RomFiles.valid(rom(),size,sha); runOnUiThread(() -> {
            if(isFinishing() || isDestroyed())return; busy=false;
            if(valid)startGame(); else {select.setEnabled(true);status.setText(tr("Choose the matching DX ROM to start. Your selection is verified and copied into private app storage.","Wähle die passende DX-ROM zum Starten. Die Datei wird geprüft und in den privaten App-Speicher kopiert."));}
        }); });
    }
    private void pick() {
        Intent pick = new Intent(Intent.ACTION_OPEN_DOCUMENT); pick.setType("*/*"); pick.addCategory(Intent.CATEGORY_OPENABLE);
        try { select.setEnabled(false); startActivityForResult(pick,PICK_ROM); }
        catch (RuntimeException e) { select.setEnabled(true); status.setText(tr("No document picker is available.","Keine Dateiauswahl verfügbar.")); }
    }
    @Override protected void onActivityResult(int request,int result,Intent data) {
        super.onActivityResult(request,result,data); if(request!=PICK_ROM)return;
        if(result!=RESULT_OK || data==null || data.getData()==null){select.setEnabled(true);status.setText(tr("Import cancelled. Select a ROM when ready.","Import abgebrochen. Du kannst erneut eine ROM auswählen."));return;}
        Uri uri=data.getData(); busy=true;select.setEnabled(false);status.setText(tr("Importing and verifying…","ROM wird importiert und geprüft…"));
        worker.execute(() -> {
            String error=null;
            try(InputStream in=getContentResolver().openInputStream(uri)) {
                if(in==null)throw new IOException("Cannot open selection");
                RomFiles.importTo(in,rom(),size,sha);
            } catch(Exception e) { error=tr("Import failed. Select the exact DX version shown above; ZIP files and other ROM versions are not supported. Existing saves were kept.","Import fehlgeschlagen. Wähle genau die oben genannte DX-Version; ZIP-Dateien und andere ROM-Versionen werden nicht unterstützt. Vorhandene Spielstände bleiben erhalten."); }
            final String message=error;runOnUiThread(() -> {if(isFinishing()||isDestroyed())return;busy=false;if(message==null)startGame();else{select.setEnabled(true);status.setText(message);}});
        });
    }
    private void startGame() {
        Intent game = new Intent();
        game.setClassName(this,getPackageName()+".GameActivity");
        // Forward the RecompLauncher session through ROM setup to SDL.
        String session = getIntent().getStringExtra("RL_SESSION");
        if (session != null && !session.isEmpty()) game.putExtra("RL_SESSION", session);
        startActivity(game);finish();
    }
    @Override protected void onDestroy() { worker.shutdown(); super.onDestroy(); }
}
