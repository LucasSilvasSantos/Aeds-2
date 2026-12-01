import java.io.File;
import java.io.FileNotFoundException;
import java.util.Locale;
import java.util.Scanner;

public class TP04Q05 {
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
                    // O catálogo resolve os IDs. Na árvore, a chave é o nome do modelo.
                    catalogo[veiculo.id] = veiculo;
                }
            }
        }
        return catalogo;
    }

    private static final class No {
        final Veiculo veiculo;
        No esq, dir;

        No(Veiculo veiculo) {
            this.veiculo = veiculo;
        }
    }

    // O retorno liga o nó criado ao galho certo. Modelo repetido fica com o primeiro veículo.
    private static No inserir(No no, Veiculo veiculo) {
        if (no == null) return new No(veiculo);

        int ordem = veiculo.modelo.compareTo(no.veiculo.modelo);
        if (ordem < 0) no.esq = inserir(no.esq, veiculo);
        else if (ordem > 0) no.dir = inserir(no.dir, veiculo);
        return no;
    }

    // Vai anotando esq ou dir no caminho até achar o modelo ou chegar a um galho vazio.
    private static String pesquisar(No no, String modelo) {
        StringBuilder caminho = new StringBuilder("raiz");
        while (no != null) {
            int ordem = modelo.compareTo(no.veiculo.modelo);
            if (ordem == 0) return caminho.append(" SIM").toString();
            if (ordem < 0) {
                caminho.append(" esq");
                no = no.esq;
            } else {
                caminho.append(" dir");
                no = no.dir;
            }
        }
        return caminho.append(" NAO").toString();
    }

    // Imprime os modelos menores antes do nó atual e os maiores depois dele.
    private static void emOrdem(No no) {
        if (no == null) return;
        emOrdem(no.esq);
        System.out.println(no.veiculo.formatar());
        emOrdem(no.dir);
    }

    public static void main(String[] args) throws FileNotFoundException {
        Veiculo[] catalogo = lerCatalogo();
        No raiz = null;
        try (Scanner entrada = new Scanner(System.in, "UTF-8")) {
            while (entrada.hasNextLine()) {
                String linha = entrada.nextLine().trim();
                if (linha.isEmpty()) continue;
                int id = Integer.parseInt(linha);
                if (id == -1) break;
                if (id >= 0 && id < catalogo.length && catalogo[id] != null) {
                    raiz = inserir(raiz, catalogo[id]);
                }
            }
            // Depois do -1, as linhas passam a ser nomes de modelos para consultar.
            while (entrada.hasNextLine()) {
                String modelo = entrada.nextLine();
                if (modelo.equals("FIM")) break;
                System.out.println(pesquisar(raiz, modelo));
            }
        }
        emOrdem(raiz);
    }
}
