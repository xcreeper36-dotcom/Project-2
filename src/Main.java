import java.nio.file.Path;

public class Main {
    public static void main(String[] args) throws Exception {
        Config.read(Path.of(args[0])).print();
    }
}
