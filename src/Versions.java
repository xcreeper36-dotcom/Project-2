final class Versions {
    private static final int MAJOR = 0, MINOR = 1, PATCH = 2;
    private static final int PARTS = 3;
    static int compare(String a, String b) {
        String[] x = a.split("\\."), y = b.split("\\.");
        for (int i = 0; i < PARTS; i++) {
            int c = Integer.compare(Integer.parseInt(x[i]), Integer.parseInt(y[i]));
            if (c != 0) return c;
        }
        return 0;
    }
    static boolean matches(String v, String range) {
        if (!v.matches("[0-9]+\\.[0-9]+\\.[0-9]+")) return false;
        if (range.equals("*")) return true;
        if (!range.matches("[~^][0-9]+\\.[0-9]+\\.[0-9]+")) return v.equals(range);
        String min = range.substring(1);
        if (compare(v, min) < 0) return false;
        String[] a = v.split("\\."), b = min.split("\\.");
        if (!a[MAJOR].equals(b[MAJOR])) return false;
        if (range.startsWith("~") || b[MAJOR].equals("0")) {
            if (!a[MINOR].equals(b[MINOR])) return false;
            return !range.startsWith("^") || !b[MINOR].equals("0") || a[PATCH].equals(b[PATCH]);
        }
        return true;
    }
}
