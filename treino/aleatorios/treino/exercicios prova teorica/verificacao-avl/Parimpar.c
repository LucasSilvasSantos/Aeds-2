#include <stdio.h>

#define NULO -1

int tabela[1000]; // vetor global (tamanho máximo)
int m;            // tamanho usado

void inicializar() {
    for (int i = 0; i < m; i++) {
        tabela[i] = NULO;
    }
}

int h(int x) {
    return x % m;
}

int reh(int x) {
    return (x + 1) % m;
}

int inserir(int x) {
    int resp = 0;
    if (x != NULO) { // recusa -1
        int pos = h(x);
        if (tabela[pos] == NULO) {
            tabela[pos] = x;
            resp = 1; // inserido
        } else {
            pos = reh(x);
            if (tabela[pos] == NULO) {
                tabela[pos] = x;
                resp = 1; // inserido
            }
        }
    }
    return resp; 
}

int pesquisar(int x) {
    int resp = 0;
    int pos = h(x);
    if (tabela[pos] == x) {
        resp = 1; // encontrou
    } else if (tabela[pos] != NULO) {
        pos = reh(x);
        if (tabela[pos] == x) {
            resp = 1; // encontrou 
        }
    }
    return resp; 
}

void mostrar() {
    for (int i = 0; i < m; i++) {
        printf("[%d] = %d\n", i, tabela[i]);
    }
}

int main() {
    int n, x;
    scanf("%d", &m);
    inicializar();

    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &x);
        inserir(x);
    }

    mostrar();

    scanf("%d", &x);
    printf("%d\n", pesquisar(x));
    return 0;
}