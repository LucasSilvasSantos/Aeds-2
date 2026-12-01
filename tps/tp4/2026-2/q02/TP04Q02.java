import java.io.File;
import java.io.FileNotFoundException;
import java.util.Locale;
import java.util.Scanner;

public class TP04Q02 {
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
                    // Guardar pelo ID evita percorrer o catálogo a cada linha da entrada.
                    catalogo[veiculo.id] = veiculo;
                }
            }
        }
        return catalogo;
    }

    private static final int K = 10;

    private static void ordenar(Veiculo[] itens, int n, int limite) {
        // O começo do vetor guarda até dez veículos em ordem de marca.
        for (int i = 1; i < n; i++) {
            Veiculo atual = itens[i];
            // Se o grupo já está cheio, só entra quem vier antes da última marca.
            if (i >= limite && atual.marca.compareTo(itens[limite - 1].marca) >= 0) continue;

            // Com a janela cheia, começa pela última vaga e abre espaço deslocando as marcas maiores.
            int posicao = Math.min(i, limite - 1);
            // As marcas iguais mantêm a ordem de entrada, já que o laço só desloca as maiores.
            while (posicao > 0 && atual.marca.compareTo(itens[posicao - 1].marca) < 0) {
                itens[posicao] = itens[posicao - 1];
                posicao--;
            }
            itens[posicao] = atual;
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
