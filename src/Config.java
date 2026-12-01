import java.nio.file.*;
import java.net.URI;
import java.util.*;

record Config(String name, String repository, boolean test, String version,
              String output, String filter) {
    private static final Set<String> KEYS = Set.of("package", "repository", "test",
            "version", "output", "filter");
    private static final int COLUMNS = 2;

    static Config read(Path path) throws Exception {
        Map<String, String> values = new LinkedHashMap<>();
        for (String line : Files.readAllLines(path)) {
            if (!line.isBlank()) readLine(values, line);
        }
        if (!values.keySet().equals(KEYS)) throw new IllegalArgumentException("Missing keys");
        return validate(values);
    }

    private static void readLine(Map<String, String> values, String line) {
        String[] parts = line.split(",", COLUMNS);
        if (parts.length != COLUMNS || !KEYS.contains(parts[0].trim())) {
            throw new IllegalArgumentException("Invalid CSV row: " + line);
        }
        if (values.putIfAbsent(parts[0].trim(), parts[1].trim()) != null) {
            throw new IllegalArgumentException("Duplicate key");
        }
    }

    private static Config validate(Map<String, String> v) {
        String mode = v.get("test");
        if (!Set.of("true", "false").contains(mode)) fail("test");
        boolean test = Boolean.parseBoolean(mode);
        String name = v.get("package");
        if (!name.matches(test ? "[A-Z]+" : "(?:@[a-z0-9._-]+/)?[a-z0-9._-]+")) fail("package");
        String version = v.get("version");
        if (!version.matches("[0-9]+\\.[0-9]+\\.[0-9]+(?:[-+][0-9A-Za-z.+-]+)?")) fail("version");
        String output = v.get("output");
        if (!output.endsWith(".png") || Path.of(output).getFileName().toString().equals(".png")) fail("output");
        if (v.get("filter").chars().anyMatch(Character::isISOControl)) fail("filter");
        validateRepository(v.get("repository"), test);
        return new Config(name, v.get("repository"), test, version, output, v.get("filter"));
    }

    private static void validateRepository(String value, boolean test) {
        if (test) {
            if (!Files.isRegularFile(Path.of(value))) fail("repository");
            return;
        }
        URI uri = URI.create(value);
        if (!Set.of("http", "https").contains(String.valueOf(uri.getScheme())) || uri.getHost() == null) fail("repository");
    }

    private static void fail(String key) { throw new IllegalArgumentException("Invalid " + key); }

    void print() {
        System.out.println("package=" + name + "\nrepository=" + repository + "\ntest=" + test
                + "\nversion=" + version + "\noutput=" + output + "\nfilter=" + filter);
    }
}
