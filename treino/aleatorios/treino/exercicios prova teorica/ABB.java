import java.util.ArrayDeque;
import java.util.Scanner;

public class ABB {
    private static class No {
        final int elemento;
        No esq, dir;
        int nivel = 1;

        No(int elemento) {
            this.elemento = elemento;
        }

        void setNivel() {
            nivel = 1 + Math.max(getNivel(esq), getNivel(dir));
        }

        static int getNivel(No no) {
            return no == null ? 0 : no.nivel;
        }

        int fatorDeBalanceamento() {
            return getNivel(dir) - getNivel(esq);
        }
    }

    private No raiz;
    private final ArrayDeque<No> nosInseridos = new ArrayDeque<>();

    public void inserir(int elemento) {
        No atual = raiz;
        No pai = null;

        while (atual != null) {
            pai = atual;
            if (elemento < atual.elemento) {
                atual = atual.esq;
            } else if (elemento > atual.elemento) {
                atual = atual.dir;
            } else {
                return;
            }
        }

        No novo = new No(elemento);
        if (pai == null) {
            raiz = novo;
        } else if (elemento < pai.elemento) {
            pai.esq = novo;
        } else {
            pai.dir = novo;
        }
        nosInseridos.push(novo);
    }

    private int[] contar() {
        int[] contagem = new int[5];

        // Na ordem inversa de inserção, os filhos são visitados antes do pai.
        for (No no : nosInseridos) {
            no.setNivel();
            int fator = no.fatorDeBalanceamento();

            if (fator <= -2) {
                contagem[0]++;
            } else if (fator == -1) {
                contagem[1]++;
            } else if (fator == 0) {
                contagem[2]++;
            } else if (fator == 1) {
                contagem[3]++;
            } else {
                contagem[4]++;
            }
        }

        return contagem;
    }

    public static void main(String[] args) {
        try (Scanner sc = new Scanner(System.in)) {
            while (sc.hasNextInt()) {
                int n = sc.nextInt();
                ABB arvore = new ABB();

                for (int i = 0; i < n; i++) {
                    arvore.inserir(sc.nextInt());
                }

                int[] contagem = arvore.contar();
                System.out.println(contagem[0] + " " + contagem[1] + " " + contagem[2]
                        + " " + contagem[3] + " " + contagem[4]);
            }
        }
    }
}
