import java.nio.file.Path;
public class Main {
    public static void main(String[] args) throws Exception {
        Config c = Config.read(Path.of(args[0]));
        if (args.length == 1) c.print();
        else System.out.println(new Npm(c.repository()).dependencies(c.name(), c.version()));
    }
}
