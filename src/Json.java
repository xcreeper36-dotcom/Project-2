import java.util.*;

final class Json {
    private final String text;
    private int pos;
    Json(String text) { this.text = text; }
    private void space() { while (pos < text.length() && Character.isWhitespace(text.charAt(pos))) pos++; }
    private char peek() { space(); return text.charAt(pos); }
    private void expect(char c) { if (peek() != c) throw new IllegalArgumentException("JSON: expected " + c); pos++; }
    Object value() {
        return switch (peek()) {
            case '{' -> object();
            case '[' -> array();
            case '"' -> string();
            default -> atom();
        };
    }
    private Map<String, Object> object() {
        Map<String, Object> result = new LinkedHashMap<>();
        expect('{');
        if (peek() != '}') {
            do {
                String key = string();
                expect(':');
                result.put(key, value());
            } while (comma());
        }
        expect('}');
        return result;
    }
    private List<Object> array() {
        List<Object> result = new ArrayList<>();
        expect('[');
        if (peek() != ']') { do { result.add(value()); } while (comma()); }
        expect(']');
        return result;
    }
    private boolean comma() { if (peek() != ',') return false; pos++; return true; }
    private String atom() {
        int start = pos;
        while (pos < text.length() && ",]} \r\n\t".indexOf(text.charAt(pos)) < 0) pos++;
        return text.substring(start, pos);
    }
    private String string() {
        expect('"');
        StringBuilder out = new StringBuilder();
        while (pos < text.length()) {
            char c = text.charAt(pos++);
            if (c == '"') return out.toString();
            out.append(c == '\\' ? escape() : c);
        }
        throw new IllegalArgumentException("Unclosed JSON string");
    }
    private char escape() {
        char c = text.charAt(pos++);
        return switch (c) {
            case 'n' -> '\n'; case 'r' -> '\r'; case 't' -> '\t';
            case 'b' -> '\b'; case 'f' -> '\f'; case 'u' -> unicode();
            default -> c;
        };
    }
    private char unicode() {
        final int digits = 4;
        final int radix = 16;
        char c = (char) Integer.parseInt(text.substring(pos, pos + digits), radix);
        pos += digits;
        return c;
    }
}
