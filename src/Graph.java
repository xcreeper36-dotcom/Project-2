import java.util.*;
final class Graph {
    record Node(String name, String version) {
        public String toString() { return name + "@" + version; }
    }
    final Map<Node, Set<Node>> edges = new LinkedHashMap<>();
    private final Set<Node> seen = new HashSet<>();
    private final Deque<Node> queue = new ArrayDeque<>();
    private final Source source;
    private final String filter;
    Graph(Source source, String filter) { this.source = source; this.filter = filter; }
    void build(Node root) throws Exception {
        if (excluded(root.name())) return;
        enqueue(root);
        bfs();
    }
    private boolean excluded(String name) { return !filter.isEmpty() && name.contains(filter); }
    private void enqueue(Node node) { if (seen.add(node)) queue.add(node); }
    private void bfs() throws Exception {
        if (queue.isEmpty()) return;
        Node node = queue.remove();
        Set<Node> children = new LinkedHashSet<>();
        edges.put(node, children);
        for (var dep : source.dependencies(node.name(), node.version()).entrySet()) {
            if (excluded(dep.getKey())) continue;
            Node child = new Node(dep.getKey(), dep.getValue());
            children.add(child);
            enqueue(child);
        }
        bfs();
    }
}
