
import java.util.Scanner;

class No {
    int elemento;
    No esq;
    No dir;

    No(int elemento) {
        this(elemento, null, null);
    }

    No(int elemento, No esq, No dir) {
        this.elemento = elemento;
        this.esq = esq;
        this.dir = dir;
    }
}

class ArvoreBinaria {
    No raiz;

    ArvoreBinaria() {
        raiz = null;
    }

    // INSERÇÃO
    public void inserir(int x) {
        raiz = inserir(x, raiz);
    }

    private No inserir(int x, No pos) {
        if (pos == null) {
            pos = new No(x);
        }
        else if (x < pos.elemento) {
            pos.esq = inserir(x, pos.esq);
        }
        else if (x > pos.elemento) {
            pos.dir = inserir(x, pos.dir);
        }

        return pos;
    }

    // PESQUISA
    public boolean pesquisar(int x) {
        return pesquisar(x, raiz);
    }

    private boolean pesquisar(int x, No pos) {
        if (pos == null) {
            return false;
        }

        System.out.print(pos.elemento + " ");

        if (x == pos.elemento) {
            return true;
        }
        else if (x < pos.elemento) {
            return pesquisar(x, pos.esq);
        }
        else {
            return pesquisar(x, pos.dir);
        }
    }

    // PRE-ORDEM
    public void caminharPre() {
        if (raiz == null) {
            System.out.println("V");
        }
        else {
            caminharPre(raiz);
            System.out.println();
        }
    }

    private void caminharPre(No i) {
        if (i != null) {
            System.out.print(i.elemento + " ");
            caminharPre(i.esq);
            caminharPre(i.dir);
        }
    }

    // POS-ORDEM
    public void caminharPos() {
        if (raiz == null) {
            System.out.println("V");
        }
        else {
            caminharPos(raiz);
            System.out.println();
        }
    }

    private void caminharPos(No i) {
        if (i != null) {
            caminharPos(i.esq);
            caminharPos(i.dir);
            System.out.print(i.elemento + " ");
        }
    }

    // EM ORDEM
    public void caminharEm() {
        if (raiz == null) {
            System.out.println("V");
        }
        else {
            caminharEm(raiz);
            System.out.println();
        }
    }

    private void caminharEm(No i) {
        if (i != null) {
            caminharEm(i.esq);
            System.out.print(i.elemento + " ");
            caminharEm(i.dir);
        }
    }
}

public class LabArvoreBinaria {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        ArvoreBinaria arvore = new ArvoreBinaria();

        while (sc.hasNext()) {
            String op = sc.next().toUpperCase();

            switch (op) {
                case "I":
                    int x = sc.nextInt();
                    arvore.inserir(x);
                    break;

                case "P":
                    int y = sc.nextInt();
                    boolean achou = arvore.pesquisar(y);
                    System.out.println(achou ? "S" : "N");
                    break;

                case "PRE":
                    arvore.caminharPre();
                    break;

                case "POS":
                    arvore.caminharPos();
                    break;

                case "EM":
                    arvore.caminharEm();
                    break;
            }
        }

        sc.close();
    }
}
