import java.util.Scanner;

class No {
    No esq, dir;
    int elemento;
    int nivel;

    // Cria uma folha. Como filho nulo tem nível 0, a folha começa com nível 1.
    public No(int elemento) {
        this.elemento = elemento;
        esq = null;
        dir = null;
        nivel = 1;
    }

    // Calcula a altura deste nó a partir das alturas de seus filhos.
    public void setNivel() {
        nivel = 1 + Math.max(getNivel(esq), getNivel(dir));
    }

    // Lê a altura guardada no nó. Um filho nulo tem altura 0.
    public static int getNivel(No i) {
        if (i == null) {
            return 0;
        } else {
            return i.nivel;
        }
    }
}

public class AVL {
    No raiz;
    No Desbalanceamento;

    // Cria a árvore vazia.
    public AVL() {
        raiz = null;
    }

    // Começa pela raiz e guarda a raiz devolvida pela inserção.
    public void inserir(int x) {
        raiz = inserir(raiz, x);
    }

    // Insere x na subárvore de i e devolve a raiz dessa subárvore.
    No inserir(No i, int x) {
        if (i == null) {
            return new No(x);
        } else if (x < i.elemento) {
            i.esq = inserir(i.esq, x);
        } else if (x > i.elemento) {
            i.dir = inserir(i.dir, x);
        } else {
            return i;
        }

        // Na volta, a chamada do filho já terminou e este nó pode ser verificado.
        i.setNivel();
        categoria(i);
        return i;
    }

    // Subtrai a altura da esquerda da altura da direita.
    int fatordebalanceamento(No i) {
        return No.getNivel(i.dir) - No.getNivel(i.esq);
    }

    // Guarda o primeiro desbalanceamento encontrado na volta da inserção.
    void categoria(No i) {
        int fb = fatordebalanceamento(i);
        if (Desbalanceamento == null && (fb <= -2 || fb >= 2)) {
            Desbalanceamento = i;
        }
    }

    // Informa o nome da rotação indicada para o nó desbalanceado.
    String rotacaoNecessaria(No i) {
        if (fatordebalanceamento(i) < 0) {
            if (fatordebalanceamento(i.esq) <= 0) {
                return "DIREITA";
            } else {
                return "ESQUERDA-DIREITA";
            }
        } else {
            if (fatordebalanceamento(i.dir) >= 0) {
                return "ESQUERDA";
            } else {
                return "DIREITA-ESQUERDA";
            }
        }
    }

    // Lê os casos até o fim da entrada e imprime um resultado por caso.
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        while (sc.hasNextInt()) {
            int n = sc.nextInt();
            AVL arvore = new AVL();
            String resultado = "NENHUM";

            for (int i = 0; i < n; i++) {
                // Cada chave precisa ser lida, inclusive as que não serão inseridas.
                int chave = sc.nextInt();
                if (arvore.Desbalanceamento == null) {
                    arvore.inserir(chave);
                    No no = arvore.Desbalanceamento;
                    if (no != null) {
                        resultado = chave + " " + no.elemento + " "
                                + arvore.fatordebalanceamento(no) + " " + arvore.rotacaoNecessaria(no);
                    }
                }
            }

            System.out.println(resultado);
        }
        sc.close();
    }
}
