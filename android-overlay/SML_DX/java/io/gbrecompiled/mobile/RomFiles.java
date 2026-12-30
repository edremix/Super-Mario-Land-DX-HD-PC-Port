package io.gbrecompiled.mobile;

import java.io.*;
import java.security.*;

/** Bounded, exact-identity import; a failed selection never replaces a valid ROM. */
public final class RomFiles {
    private RomFiles() {}
    private static String hash(InputStream in, long expected, OutputStream out) throws IOException {
        try {
            MessageDigest digest = MessageDigest.getInstance("SHA-256");
            byte[] buffer = new byte[16384]; long total = 0; int count;
            while ((count = in.read(buffer)) != -1) {
                if (count == 0) continue;
                total += count;
                if (total > expected) throw new IOException("ROM size does not match this port.");
                digest.update(buffer, 0, count);
                if (out != null) out.write(buffer, 0, count);
            }
            if (total != expected) throw new IOException("ROM size does not match this port.");
            StringBuilder result = new StringBuilder();
            for (byte b : digest.digest()) result.append(String.format(java.util.Locale.ROOT, "%02x", b & 255));
            return result.toString();
        } catch (NoSuchAlgorithmException e) { throw new IOException(e); }
    }
    public static boolean valid(File file, long size, String sha) {
        if (!file.isFile() || file.length() != size) return false;
        try (InputStream in = new FileInputStream(file)) { return sha.equals(hash(in, size, null)); }
        catch (IOException e) { return false; }
    }
    public static void importTo(InputStream in, File destination, long size, String sha) throws IOException {
        File temporary = new File(destination.getParentFile(), "rom-import.tmp");
        try {
            try (FileOutputStream out = new FileOutputStream(temporary)) {
                if (!sha.equals(hash(in, size, out))) throw new IOException("ROM SHA-256 does not match this port.");
                out.getFD().sync();
            }
            if (!temporary.renameTo(destination)) throw new IOException("Could not install the verified ROM.");
        } finally { if (temporary.exists()) temporary.delete(); }
    }
}

