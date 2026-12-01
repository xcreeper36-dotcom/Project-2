import java.nio.file.Path;
public class Main {
    public static void main(String[] args) throws Exception {
        Config c = Config.read(Path.of(args[0]));
        String stage = args.length == 1 ? "3" : args[1];
        if (stage.equals("1")) { c.print(); return; }
        Source source = c.test() ? new TestSource(c.repository()) : new Npm(c.repository());
        if (stage.equals("2")) { System.out.println(source.dependencies(c.name(), c.version())); return; }
        Graph graph = new Graph(source, c.filter());
        graph.build(new Graph.Node(c.name(), c.version()));
        if (stage.equals("4")) {
            Order order = new Order(graph);
            System.out.println(order.calculate());
            if (order.cyclic) System.out.println("Cycle: no strict topological order");
        } else if (stage.equals("5")) Visualize.render(graph, c.output());
        else if (stage.equals("3")) System.out.println(graph.edges);
        else throw new IllegalArgumentException("Stage must be 1..5");
    }
}
