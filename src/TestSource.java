import java.nio.file.*;
import java.util.*;
final class TestSource implements Source {
    private final Map<String, Map<String, String>> graph = new LinkedHashMap<>();
    TestSource(String file) throws Exception {
        for (String line : Files.readAllLines(Path.of(file))) {
            if (!line.isBlank()) parse(line);
        }
    }
    private void parse(String line) {
        String[] parts = line.split(":", -1);
        final int columns = 2;
        if (parts.length != columns || !parts[0].trim().matches("[A-Z]+")) throw new IllegalArgumentException(line);
        Map<String, String> deps = new LinkedHashMap<>();
        for (String name : parts[1].trim().split("\\s+")) {
            if (name.isEmpty()) continue;
            if (!name.matches("[A-Z]+")) throw new IllegalArgumentException(name);
            deps.put(name, "1.0.0");
        }
        graph.put(parts[0].trim(), deps);
    }
    public Map<String, String> dependencies(String name, String version) {
        return graph.getOrDefault(name, Map.of());
    }
}
