package io.gbrecompiled.mobile;

import java.util.HashMap;
import java.util.Map;

/** Pure input merger: digital, analog and touch sources never release one another. */
public final class InputState {
    private final Map<Integer,Map<Integer,Integer>> buttons=new HashMap<>();
    private final Map<Integer,Integer> axes=new HashMap<>();
    private final Map<Integer,Integer> touches=new HashMap<>();
    public void button(int device,int key,int mask,boolean down) {
        Map<Integer,Integer> held=buttons.get(device);
        if(held==null){held=new HashMap<>();buttons.put(device,held);}
        if(down) held.put(key,mask); else held.remove(key);
    }
    public void axes(int device,int mask){axes.put(device,mask);}
    public void touch(int token,int mask,boolean down){if(down)touches.put(token,mask);else touches.remove(token);}
    public void remove(int device){buttons.remove(device);axes.remove(device);}
    public void clearTouch(){touches.clear();}
    public void clear(){buttons.clear();axes.clear();touches.clear();}
    public int mask(){int mask=0;for(Map<Integer,Integer> held:buttons.values())for(int value:held.values())mask|=value;for(int value:axes.values())mask|=value;for(int value:touches.values())mask|=value;return mask;}
    public static int analog(float x,float y,float hx,float hy,float lt,float rt,float deadzone){
        if(Math.abs(hx)>.5f)x=hx;if(Math.abs(hy)>.5f)y=hy;
        int mask=0;
        if(x>deadzone)mask|=1;if(x< -deadzone)mask|=2;
        if(y< -deadzone)mask|=4;if(y>deadzone)mask|=8;
        if(lt>.5f)mask|=1<<17;if(rt>.5f)mask|=1<<8;
        return mask;
    }
}

