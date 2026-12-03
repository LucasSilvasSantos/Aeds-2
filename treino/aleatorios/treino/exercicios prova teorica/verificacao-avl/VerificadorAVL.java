import java.io.ByteArrayInputStream;
import java.io.ByteArrayOutputStream;
import java.io.InputStream;
import java.io.PrintStream;
import java.lang.reflect.InvocationTargetException;
import java.net.URL;
import java.net.URLClassLoader;
import java.nio.file.DirectoryStream;
import java.nio.file.Files;
import java.nio.file.Path;
import javax.tools.JavaCompiler;
import javax.tools.ToolProvider;

import static java.nio.charset.StandardCharsets.UTF_8;

public class VerificadorAVL {
    private static final String ENTRADA_PADRAO = String.join("\n",
            "8", "40 20 60 10 5 30 50 70",
            "3", "10 30 20",
            "5", "40 20 60 10 30",
            "3", "10 20 30",
            "3", "30 10 20");

    private static final String ESPERADA_PADRAO = String.join("\n",
            "5 20 -2 DIREITA",
            "20 10 2 DIREITA-ESQUERDA",
            "NENHUM",
            "30 10 2 ESQUERDA",
            "20 30 -2 ESQUERDA-DIREITA");

    public static void main(String[] args) throws Exception {
        if (args.length != 0 && args.length != 2) {
            System.err.println("Uso: java VerificadorAVL.java [entrada.txt esperada.txt]");
            System.exit(2);
        }

        JavaCompiler compilador = ToolProvider.getSystemJavaCompiler();
        if (compilador == null) {
            System.err.println("Execute este verificador com um JDK 11 ou superior.");
            System.exit(2);
        }

        String entrada = args.length == 0 ? ENTRADA_PADRAO : Files.readString(Path.of(args[0]), UTF_8);
        String esperada = args.length == 0 ? ESPERADA_PADRAO : Files.readString(Path.of(args[1]), UTF_8);
        Path pastaClasses = Files.createTempDirectory("verificador-avl-");
        boolean correta = false;

        try {
            int status = compilador.run(null, System.out, System.err,
                    "-encoding", "UTF-8", "-d", pastaClasses.toString(), "AVL.java");
            if (status != 0) {
                System.err.println("AVL.java não compilou. Confira os erros acima.");
            } else {
                String obtida = executar(pastaClasses, entrada);
                correta = normalizar(esperada).equals(normalizar(obtida));
                System.out.println("Saída esperada:");
                System.out.println(normalizar(esperada));
                System.out.println("Saída obtida:");
                System.out.println(normalizar(obtida));
                System.out.println(correta ? "SAÍDA CORRETA" : "SAÍDA ERRADA");
            }
        } catch (InvocationTargetException e) {
            System.err.println("Erro ao executar AVL.java: " + e.getCause());
        } finally {
            try (DirectoryStream<Path> arquivos = Files.newDirectoryStream(pastaClasses)) {
                for (Path arquivo : arquivos) {
                    Files.deleteIfExists(arquivo);
                }
            }
            Files.deleteIfExists(pastaClasses);
        }

        if (!correta) {
            System.exit(1);
        }
    }

    private static String executar(Path pastaClasses, String entrada) throws Exception {
        InputStream entradaOriginal = System.in;
        PrintStream saidaOriginal = System.out;
        ByteArrayOutputStream bytes = new ByteArrayOutputStream();
        URL[] classes = {pastaClasses.toUri().toURL()};

        try (URLClassLoader carregador = new URLClassLoader(classes, ClassLoader.getPlatformClassLoader());
             PrintStream captura = new PrintStream(bytes, true, UTF_8)) {
            System.setIn(new ByteArrayInputStream(entrada.getBytes(UTF_8)));
            System.setOut(captura);
            try {
                carregador.loadClass("AVL").getMethod("main", String[].class).invoke(null, (Object) new String[0]);
            } finally {
                System.setIn(entradaOriginal);
                System.setOut(saidaOriginal);
            }
        }
        return bytes.toString(UTF_8);
    }

    private static String normalizar(String saida) {
        saida = saida.replace("\r\n", "\n");
        return saida.endsWith("\n") ? saida.substring(0, saida.length() - 1) : saida;
    }
}
