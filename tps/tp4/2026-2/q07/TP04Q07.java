import java.io.File;
import java.io.FileNotFoundException;
import java.util.Locale;
import java.util.Scanner;

public class TP04Q07 {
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

    private static final class No {
        final Veiculo veiculo;
        No esq, dir;
        int altura = 1;

        No(Veiculo veiculo) {
            this.veiculo = veiculo;
        }
    }

    private static No inserir(No no, Veiculo veiculo) {
        if (no == null) return new No(veiculo);

        int ordem = veiculo.modelo.compareTo(no.veiculo.modelo);
        if (ordem < 0) no.esq = inserir(no.esq, veiculo);
        else if (ordem > 0) no.dir = inserir(no.dir, veiculo);
        // Na volta da recursão, o balanceamento pode trocar a raiz desse galho.
        return balancear(no);
    }

    // Um galho vazio tem altura zero e uma folha começa com altura um.
    private static int altura(No no) {
        return no == null ? 0 : no.altura;
    }

    // Um fator positivo indica que o lado esquerdo está mais alto.
    private static int fator(No no) {
        return altura(no.esq) - altura(no.dir);
    }

    private static void atualizarAltura(No no) {
        no.altura = 1 + Math.max(altura(no.esq), altura(no.dir));
    }

    private static No girarEsquerda(No no) {
        No novoTopo = no.dir;
        no.dir = novoTopo.esq;
        novoTopo.esq = no;
        atualizarAltura(no);
        // A altura do novo topo depende do nó que acabou de descer.
        atualizarAltura(novoTopo);
        return novoTopo;
    }

    private static No girarDireita(No no) {
        No novoTopo = no.esq;
        no.esq = novoTopo.dir;
        novoTopo.dir = no;
        atualizarAltura(no);
        // A altura do novo topo depende do nó que acabou de descer.
        atualizarAltura(novoTopo);
        return novoTopo;
    }

    private static No balancear(No no) {
        atualizarAltura(no);
        int diferenca = fator(no);
        // Se estiver pesado de um lado e o filho pender para o outro, precisa de duas rotações.
        if (diferenca > 1) {
            if (fator(no.esq) < 0) no.esq = girarEsquerda(no.esq);
            return girarDireita(no);
        }
        if (diferenca < -1) {
            if (fator(no.dir) > 0) no.dir = girarDireita(no.dir);
            return girarEsquerda(no);
        }
        return no;
    }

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
            while (entrada.hasNextLine()) {
                String modelo = entrada.nextLine();
                if (modelo.equals("FIM")) break;
                System.out.println(pesquisar(raiz, modelo));
            }
        }
        emOrdem(raiz);
    }
}
