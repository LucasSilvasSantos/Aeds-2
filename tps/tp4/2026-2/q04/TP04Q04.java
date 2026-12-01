import java.io.File;
import java.io.FileNotFoundException;
import java.util.Locale;
import java.util.Scanner;

public class TP04Q04 {
    private static final class Veiculo {
        final int id, ano, cilindros;
        final String marca, modelo, categoria, combustiveis, transmissao, tracao, data;
        final double cilindrada, consumoCidade, consumoEstrada, co2;
        final boolean turbo;

        Veiculo(String linha) {
            String[] campos = linha.split(",", -1);
            id = Integer.parseInt(campos[0]);
            marca = campos[1];
            modelo = campos[2];
            ano = Integer.parseInt(campos[3]);
            categoria = campos[4];
            combustiveis = campos[5].replace(';', ',');
            cilindros = Integer.parseInt(campos[6]);
            cilindrada = Double.parseDouble(campos[7]);
            transmissao = campos[8];
            tracao = campos[9];
            consumoCidade = Double.parseDouble(campos[10]);
            consumoEstrada = Double.parseDouble(campos[11]);
            co2 = Double.parseDouble(campos[12]);
            turbo = Boolean.parseBoolean(campos[13]);
            String[] partesData = campos[14].split("-");
            data = partesData[2] + "/" + partesData[1] + "/" + partesData[0];
        }

        String formatar() {
            return String.format(Locale.ROOT,
                "[%d ## %s ## %s ## %d ## %s ## [%s] ## %d ## %.1f ## %s ## %s ## %.2f ## %.2f ## %.1f ## %b ## %s]",
                id, marca, modelo, ano, categoria, combustiveis, cilindros, cilindrada,
                transmissao, tracao, consumoCidade, consumoEstrada, co2, turbo, data);
        }
    }

    private static Veiculo[] lerCatalogo() throws FileNotFoundException {
        String[] caminhos = {"/tmp/veiculos.csv", "veiculos.csv", "../veiculos.csv",
            "tps/tp2/2026-2/veiculos.csv", "../../tp2/2026-2/veiculos.csv",
            "../../../tp2/2026-2/veiculos.csv"};
        File arquivo = new File(caminhos[0]);
        for (String caminho : caminhos) {
            File candidato = new File(caminho);
            if (candidato.isFile()) {
                arquivo = candidato;
                break;
            }
        }

        Veiculo[] catalogo = new Veiculo[100000];
        try (Scanner csv = new Scanner(arquivo, "UTF-8")) {
            if (csv.hasNextLine()) csv.nextLine();
            while (csv.hasNextLine()) {
                String linha = csv.nextLine();
                if (!linha.isEmpty()) {
                    Veiculo veiculo = new Veiculo(linha);
                    catalogo[veiculo.id] = veiculo;
                }
            }
        }
        return catalogo;
    }

    private static final int K = 10;

    private static int comparar(Veiculo a, Veiculo b) {
        int ordem = Double.compare(a.co2, b.co2);
        // Se as emissões empatam, o nome da transmissão decide a ordem.
        return ordem != 0 ? ordem : a.transmissao.compareTo(b.transmissao);
    }

    private static void trocar(Veiculo[] itens, int a, int b) {
        Veiculo temporario = itens[a];
        itens[a] = itens[b];
        itens[b] = temporario;
    }

    private static void descer(Veiculo[] itens, int pai, int tamanho) {
        int filho = 2 * pai + 1;
        while (filho < tamanho) {
            // Para acertar o heap, o pai desce pelo lado do filho maior.
            if (filho + 1 < tamanho && comparar(itens[filho + 1], itens[filho]) > 0) filho++;
            if (comparar(itens[pai], itens[filho]) >= 0) break;
            trocar(itens, pai, filho);
            pai = filho;
            filho = 2 * pai + 1;
        }
    }

    private static void ordenar(Veiculo[] itens, int n, int limite) {
        // Começa no último pai. Os nós depois dele já são folhas.
        for (int i = limite / 2 - 1; i >= 0; i--) descer(itens, i, limite);
        // A raiz do heap guarda o maior dos candidatos. Se aparecer um menor, ele toma o lugar dela.
        for (int i = limite; i < n; i++) {
            if (comparar(itens[i], itens[0]) < 0) {
                trocar(itens, 0, i);
                descer(itens, 0, limite);
            }
        }
        // Manda o maior para o fim e repete com o trecho que ainda falta ordenar.
        for (int fim = limite - 1; fim > 0; fim--) {
            trocar(itens, 0, fim);
            descer(itens, 0, fim);
        }
    }

    public static void main(String[] args) throws FileNotFoundException {
        Veiculo[] catalogo = lerCatalogo();
        Veiculo[] itens = new Veiculo[32];
        int n = 0;
        try (Scanner entrada = new Scanner(System.in, "UTF-8")) {
            while (entrada.hasNextInt()) {
                int id = entrada.nextInt();
                if (id == -1) break;
                if (id < 0 || id >= catalogo.length || catalogo[id] == null) continue;
                if (n == itens.length) {
                    Veiculo[] maior = new Veiculo[n * 2];
                    for (int i = 0; i < n; i++) maior[i] = itens[i];
                    itens = maior;
                }
                itens[n++] = catalogo[id];
            }
        }

        int limite = Math.min(n, K);
        ordenar(itens, n, limite);
        for (int i = 0; i < limite; i++) System.out.println(itens[i].formatar());
    }
}
