import java.nio.file.*;
final class Visualize {
    static void render(Graph graph, String output) throws Exception {
        Path png = Path.of(output);
        Files.createDirectories(png.toAbsolutePath().getParent());
        Path dot = Path.of(output.substring(0, output.length() - ".png".length()) + ".dot");
        Files.writeString(dot, describe(graph));
        Process process = new ProcessBuilder("dot", "-Tpng", dot.toString(), "-o", png.toString())
                .inheritIO().start();
        if (process.waitFor() != 0) throw new IllegalStateException("Graphviz failed");
    }
    static String describe(Graph graph) {
        StringBuilder out = new StringBuilder("digraph dependencies {\n");
        graph.edges.forEach((node, children) -> {
            out.append(quote(node.toString())).append(";\n");
            for (Graph.Node child : children) {
                out.append(quote(node.toString())).append(" -> ").append(quote(child.toString())).append(";\n");
            }
        });
        return out.append("}\n").toString();
    }
    private static String quote(String s) { return "\"" + s.replace("\\", "\\\\").replace("\"", "\\\"") + "\""; }
}
