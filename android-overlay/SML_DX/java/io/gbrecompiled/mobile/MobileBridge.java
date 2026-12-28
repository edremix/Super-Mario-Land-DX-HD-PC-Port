package io.gbrecompiled.mobile;
public final class MobileBridge {
    private MobileBridge(){}
    public static native void command(int operation,int value);
    public static native int state();
    public static native int requestSave(int operation,String path);
    public static native int saveResult();
}

