import java.util.Map;
interface Source {
    Map<String, String> dependencies(String name, String version) throws Exception;
}
