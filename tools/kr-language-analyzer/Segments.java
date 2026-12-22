import java.nio.charset.StandardCharsets;
import kr.compile.KrParser;

class Segments {
    public static void main(String[] args) throws Exception {
        String source = new String(System.in.readAllBytes(), StandardCharsets.UTF_8);
        var parser = new KrParser(args[0], source);
        for (var s : parser.parse()) {
            System.out.printf("%s %d %d%n", s.language,
                source.codePointCount(0, s.startOffset), source.codePointCount(0, s.endOffset));
        }
        if (!parser.getDiagnostics().isEmpty())
            throw new IllegalArgumentException(args[0] + " " + parser.getDiagnostics());
    }
}
