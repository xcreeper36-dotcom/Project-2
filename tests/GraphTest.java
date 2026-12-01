import java.util.*;
class GraphTest {
    public static void main(String[] args) throws Exception {
        check("chain", false);
        check("diamond", false);
        check("cycle", true);
        Graph filtered = new Graph(new TestSource("examples/diamond.txt"), "B");
        filtered.build(new Graph.Node("A", "1.0.0"));
        if (filtered.edges.keySet().stream().anyMatch(n -> n.name().equals("B"))) throw new AssertionError();
        System.out.println("Tests passed");
    }
    private static void check(String file, boolean cycle) throws Exception {
        Graph graph = new Graph(new TestSource("examples/" + file + ".txt"), "");
        graph.build(new Graph.Node("A", "1.0.0"));
        Order order = new Order(graph);
        if (order.calculate().size() != graph.edges.size() || order.cyclic != cycle) throw new AssertionError(file);
        if (!Visualize.describe(graph).contains(" -> ")) throw new AssertionError(file);
    }
}
