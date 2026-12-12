package io.gbrecompiled.mobile;
import java.io.*;
import java.nio.file.*;
import java.security.*;
import java.util.*;
public final class RomFilesTest {
    static void require(boolean value) {if(!value)throw new AssertionError();}
    static String sha(byte[] b)throws Exception {StringBuilder s=new StringBuilder();for(byte v:MessageDigest.getInstance("SHA-256").digest(b))s.append(String.format("%02x",v&255));return s.toString();}
    public static void main(String[] args)throws Exception {
        File dir=Files.createTempDirectory(Paths.get(args[0]),"rom-tests-").toFile();
        for(int game=0;game<2;game++) {
            byte[] data=Files.readAllBytes(Paths.get(args[game+1]));String digest=sha(data);File target=new File(dir,"game"+game+".gbc");
            require(!RomFiles.valid(target,data.length,digest));
            RomFiles.importTo(new ByteArrayInputStream(data),target,data.length,digest);
            require(RomFiles.valid(target,data.length,digest));
            for(byte[] bad:new byte[][]{new byte[0],Arrays.copyOf(data,data.length-1),Arrays.copyOf(data,data.length+1),new byte[data.length]}) {
                try {RomFiles.importTo(new ByteArrayInputStream(bad),target,data.length,digest);throw new AssertionError("Accepted invalid ROM");}catch(IOException expected){}
                require(Arrays.equals(data,Files.readAllBytes(target.toPath())));
                require(!new File(dir,"rom-import.tmp").exists());
            }
            InputStream failing=new InputStream(){int n=0;public int read()throws IOException{if(++n>20)throw new IOException("Simulated provider failure");return 0;}};
            try {RomFiles.importTo(failing,target,data.length,digest);throw new AssertionError();}catch(IOException expected){}
            require(RomFiles.valid(target,data.length,digest));require(!new File(dir,"rom-import.tmp").exists());
            require(!RomFiles.valid(target,data.length,"wrong-game-hash"));
            target.delete();
        }
        require(dir.delete());System.out.println("PASS: both real ROMs, valid import/reuse, wrong size/hash, truncated/oversized input, provider failure, cleanup and old-ROM preservation.");
    }
}
