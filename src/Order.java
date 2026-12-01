import java.util.*;
final class Order {
    private final Set<Graph.Node> active = new HashSet<>();
    private final Set<Graph.Node> done = new LinkedHashSet<>();
    private final Map<Graph.Node, Set<Graph.Node>> edges;
    boolean cyclic;
    Order(Graph graph) { edges = graph.edges; }
    List<Graph.Node> calculate() {
        for (Graph.Node node : edges.keySet()) visit(node);
        return new ArrayList<>(done);
    }
    private void visit(Graph.Node node) {
        if (done.contains(node)) return;
        if (!active.add(node)) { cyclic = true; return; }
        for (Graph.Node child : edges.getOrDefault(node, Set.of())) visit(child);
        active.remove(node);
        done.add(node);
    }
}
