import java.io.File;
import java.io.FileNotFoundException;
import java.util.Locale;
import java.util.Scanner;

public class TP04Q11 {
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

    private static final int TAMANHO = 31;

    private static int hash(String modelo) {
        int soma = 0;
        for (int i = 0; i < modelo.length(); i++) soma += modelo.charAt(i);
        return soma % TAMANHO;
    }

    private static final class Celula {
        final Veiculo veiculo;
        Celula proxima;

        Celula(Veiculo veiculo) {
            this.veiculo = veiculo;
        }
    }

    private static final class Tabela {
        private final Celula[] inicio = new Celula[TAMANHO];
        // Guardar o fim de cada lista evita percorrer os nós para inserir no final.
        private final Celula[] fim = new Celula[TAMANHO];

        void inserir(Veiculo veiculo) {
            int posicao = hash(veiculo.modelo);
            // Modelos que caem na mesma posição entram na mesma lista.
            Celula nova = new Celula(veiculo);
            // Se a lista está vazia, a nova célula também vira o início.
            if (inicio[posicao] == null) {
                inicio[posicao] = nova;
            } else {
                fim[posicao].proxima = nova;
            }
            fim[posicao] = nova;
        }

        // Só percorre a lista da posição calculada pelo hash desse modelo.
        String pesquisar(String modelo) {
            int posicao = hash(modelo);
            for (Celula atual = inicio[posicao]; atual != null; atual = atual.proxima) {
                if (atual.veiculo.modelo.equals(modelo)) {
                    // A resposta começa pelo índice na tabela e segue com os dados do veículo.
                    return posicao + " " + atual.veiculo.formatar();
                }
            }
            return "-1";
        }
    }

    public static void main(String[] args) throws FileNotFoundException {
        Veiculo[] catalogo = lerCatalogo();
        Tabela tabela = new Tabela();
        try (Scanner entrada = new Scanner(System.in, "UTF-8")) {
            while (entrada.hasNextLine()) {
                String linha = entrada.nextLine().trim();
                if (linha.isEmpty()) continue;
                int id = Integer.parseInt(linha);
                if (id == -1) break;
                if (id >= 0 && id < catalogo.length && catalogo[id] != null) {
                    tabela.inserir(catalogo[id]);
                }
            }
            while (entrada.hasNextLine()) {
                String modelo = entrada.nextLine();
                if (modelo.equals("FIM")) break;
                System.out.println(tabela.pesquisar(modelo));
            }
        }
    }
}
