import java.net.*;
import java.net.http.*;
import java.util.*;

final class Npm implements Source {
    private static final int OK = 200;
    private final String base;
    private final HttpClient client = HttpClient.newHttpClient();
    Npm(String base) { this.base = base.replaceAll("/+$", ""); }
    public Map<String, String> dependencies(String name, String version) throws Exception {
        String encoded = URLEncoder.encode(name, java.nio.charset.StandardCharsets.UTF_8);
        Map<?, ?> metadata = get(base + "/" + encoded);
        Map<?, ?> versions = (Map<?, ?>) metadata.get("versions");
        String selected = select(versions, version);
        Map<?, ?> release = (Map<?, ?>) versions.get(selected);
        Map<String, String> result = new TreeMap<>();
        if (release.get("dependencies") instanceof Map<?, ?> deps) {
            deps.forEach((k, v) -> result.put(k.toString(), v.toString()));
        }
        return result;
    }
    private Map<?, ?> get(String url) throws Exception {
        var response = client.send(HttpRequest.newBuilder(URI.create(url)).GET().build(),
                HttpResponse.BodyHandlers.ofString());
        if (response.statusCode() != OK) throw new IllegalArgumentException("HTTP " + response.statusCode());
        return (Map<?, ?>) new Json(response.body()).value();
    }
    private String select(Map<?, ?> versions, String range) {
        if (versions.containsKey(range)) return range;
        return versions.keySet().stream().map(Object::toString)
                .filter(v -> Versions.matches(v, range)).max(Versions::compare)
                .orElseThrow(() -> new IllegalArgumentException("Unsupported or unmatched version: " + range));
    }
}
