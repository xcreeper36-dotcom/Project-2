import java.nio.file.Path;
class ConfigTest {
    public static void main(String[] args) throws Exception {
        if (!Config.read(Path.of("examples/chain.csv")).name().equals("A")) throw new AssertionError();
    }
}
