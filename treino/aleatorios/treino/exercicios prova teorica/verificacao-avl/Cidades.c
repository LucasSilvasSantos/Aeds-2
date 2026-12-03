#include <stdio.h>

#define NULO -1

int tabela[2000]; // vetor global (área normal + reserva)
int m1;           // tamanho da área normal
int m2;           // tamanho da área de reserva
int reserva;      // quantos já foram usados na reserva

void inicializar() {
    for (int i = 0; i < m1 + m2; i++) {
        tabela[i] = NULO;
    }
    reserva = 0; // reserva começa vazia
}

int h(int x) {
    return x % m1;
}

int inserir(int x) {
    int resp = 0; 
    if (x != NULO) {
        int pos = h(x);
        if (tabela[pos] == NULO) {
            tabela[pos] = x;
            resp = 1;
        } else if (reserva < m2) { // ainda cabe na reserva
            tabela[m1 + reserva] = x;
            reserva++; // avança o contador para o próximo livre
            resp = 1;
        }
    }
    return resp;
}

int pesquisar(int x) {
    int resp = 0;
    int pos = h(x);
    if (tabela[pos] == x) {
        resp = 1;
    } else if (tabela[pos] != NULO) {
        for (int i = 0; i < reserva; i++) { // percorre a reserva sequencialmente (busca linear)
            if (tabela[m1 + i] == x) {
                resp = 1;
            }
        }
    }
    return resp;
}

void mostrar() {
    for (int i = 0; i < m1 + m2; i++) {
        printf("[%d] = %d\n", i, tabela[i]);
    }
}

int main() {
    int n, x;
    scanf("%d %d", &m1, &m2);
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