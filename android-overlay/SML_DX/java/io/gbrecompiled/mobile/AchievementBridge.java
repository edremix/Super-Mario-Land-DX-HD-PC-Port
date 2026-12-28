package io.gbrecompiled.mobile;

import android.app.Activity;
import android.app.AlertDialog;
import android.os.Handler;
import android.os.Looper;
import android.text.InputType;
import android.widget.*;
import java.lang.ref.WeakReference;
import java.net.URL;
import javax.net.ssl.HttpsURLConnection;
import java.nio.charset.StandardCharsets;
import java.io.*;
import java.util.concurrent.Executors;

/** Async HTTPS adapter and touch-friendly achievement settings. No passwords in preferences. */
public final class AchievementBridge {
    private static WeakReference<Activity> activity=new WeakReference<>(null);
    private static final Handler ui=new Handler(Looper.getMainLooper());
    private static final java.util.concurrent.ExecutorService http=Executors.newFixedThreadPool(2);
    public static native void bind();
    private static native void complete(long id,int status,byte[] body);
    public static native void command(int op,String user,String password);
    public static native String state();
    public static void attach(Activity owner){activity=new WeakReference<>(owner);bind();}
    public static void notice(String message){ui.post(()->{Activity a=activity.get();if(a!=null&&!a.isFinishing())Toast.makeText(a,message,Toast.LENGTH_LONG).show();});}
    public static void request(long id,String url,String post,String type,String agent){
        http.execute(()->{
            HttpsURLConnection connection=null;
            try{
                URL target=new URL(url);String host=target.getHost().toLowerCase(java.util.Locale.ROOT);
                if(!target.getProtocol().equals("https")||!(host.equals("retroachievements.org")||host.endsWith(".retroachievements.org")))throw new IOException("Unexpected achievement server");
                connection=(HttpsURLConnection)target.openConnection();connection.setConnectTimeout(15000);connection.setReadTimeout(15000);connection.setInstanceFollowRedirects(false);
                connection.setRequestProperty("User-Agent",agent);
                if(post!=null){connection.setRequestMethod("POST");connection.setDoOutput(true);connection.setRequestProperty("Content-Type",type);byte[] bytes=post.getBytes(StandardCharsets.UTF_8);connection.setFixedLengthStreamingMode(bytes.length);try(OutputStream out=connection.getOutputStream()){out.write(bytes);}java.util.Arrays.fill(bytes,(byte)0);}
                int status=connection.getResponseCode();InputStream source=status>=400?connection.getErrorStream():connection.getInputStream();
                ByteArrayOutputStream body=new ByteArrayOutputStream();if(source!=null)try(InputStream in=source){byte[] chunk=new byte[8192];int n;while((n=in.read(chunk))!=-1){if(body.size()+n>4*1024*1024)throw new IOException("Response too large");body.write(chunk,0,n);}}
                complete(id,status,body.toByteArray());
            }catch(Exception e){complete(id,-1,new byte[0]);}finally{if(connection!=null)connection.disconnect();}
        });
    }
    public static void open(Activity owner,Runnable closed){
        boolean de=owner.getPreferences(Activity.MODE_PRIVATE).getString("ui_language","en").equals("de");
        LinearLayout layout=new LinearLayout(owner);layout.setOrientation(LinearLayout.VERTICAL);int pad=(int)(16*owner.getResources().getDisplayMetrics().density);layout.setPadding(pad,pad,pad,pad);
        TextView status=new TextView(owner);status.setTextSize(17);layout.addView(status);
        EditText user=new EditText(owner);user.setSingleLine(true);user.setHint(de?"RetroAchievements-Benutzername":"RetroAchievements username");user.setTextSize(19);layout.addView(user);
        EditText pass=new EditText(owner);pass.setSingleLine(true);pass.setHint(de?"Passwort":"Password");pass.setInputType(InputType.TYPE_CLASS_TEXT|InputType.TYPE_TEXT_VARIATION_PASSWORD);pass.setTextSize(19);pass.setSaveEnabled(false);layout.addView(pass);
        Button login=new Button(owner);login.setText(de?"Anmelden":"Sign in");login.setTextSize(18);layout.addView(login);login.setOnClickListener(v->{command(1,user.getText().toString(),pass.getText().toString());pass.getText().clear();});
        Button logout=new Button(owner);logout.setText(de?"Abmelden":"Sign out");layout.addView(logout);logout.setOnClickListener(v->command(2,"",""));
        Button off=new Button(owner);off.setText(de?"Ausschalten":"Disable");layout.addView(off);off.setOnClickListener(v->command(3,"",""));
        Button list=new Button(owner);list.setText(de?"Erfolge":"Achievements");layout.addView(list);list.setOnClickListener(v->{TextView text=new TextView(owner);text.setText(state());text.setTextSize(18);text.setPadding(pad,pad,pad,pad);ScrollView scroll=new ScrollView(owner);scroll.addView(text);new AlertDialog.Builder(owner).setTitle("RetroAchievements").setView(scroll).setPositiveButton("OK",null).show();});
        ScrollView container=new ScrollView(owner);container.addView(layout);
        AlertDialog dialog=new AlertDialog.Builder(owner).setTitle(de?"Erfolge — Casual":"Achievements — Casual").setView(container).setPositiveButton(de?"Zurück":"Back",null).create();
        Runnable poll=new Runnable(){public void run(){String s=state();int at=s.indexOf("\n[");status.setText(at<0?s:s.substring(0,at));if(dialog.isShowing())ui.postDelayed(this,500);}};
        dialog.setOnDismissListener(d->{ui.removeCallbacks(poll);pass.getText().clear();closed.run();});dialog.show();ui.post(poll);
    }
    private AchievementBridge(){}
}

