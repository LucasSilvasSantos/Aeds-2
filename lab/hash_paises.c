#include <ctype.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char **tabela;
    int tamTabela;
    int tamReserva;
    int numReserva;
} Hash;

static bool inicializar(Hash *h, int tamTabela, int tamReserva) {
    int total = tamTabela + tamReserva;
    h->tabela = malloc(total * sizeof *h->tabela);
    if (h->tabela == NULL) {
        return false;
    }

    h->tamTabela = tamTabela;
    h->tamReserva = tamReserva;
    h->numReserva = 0;

    for (int i = 0; i < total; i++) {
        h->tabela[i] = NULL;
    }
    return true;
}

static int calcular_indice(const Hash *h, const char *pais) {
    int resto = 0;
    for (size_t i = 0; pais[i] != '\0'; i++) {
        /* Aplicar o módulo a cada caractere dá o mesmo resto da soma inteira. */
        resto = (resto + (unsigned char)pais[i]) % h->tamTabela;
    }
    return resto;
}

/* Retorna o índice do país ou -1. */
static int pesquisar(const Hash *h, const char *pais) {
    int pos = calcular_indice(h, pais);
    if (h->tabela[pos] == NULL) {
        return -1;
    }
    if (strcmp(h->tabela[pos], pais) == 0) {
        return pos;
    }

    int fim = h->tamTabela + h->numReserva;
    for (int i = h->tamTabela; i < fim; i++) {
        if (strcmp(h->tabela[i], pais) == 0) {
            return i;
        }
    }
    return -1;
}

static bool inserir(Hash *h, const char *pais) {
    if (pais[0] == '\0' || pesquisar(h, pais) >= 0) {
        return false;
    }

    int pos = calcular_indice(h, pais);
    if (h->tabela[pos] != NULL) {
        if (h->numReserva == h->tamReserva) {
            return false;
        }
        pos = h->tamTabela + h->numReserva;
    }

    size_t bytes = strlen(pais) + 1;
    char *copia = malloc(bytes);
    if (copia == NULL) {
        return false;
    }
    memcpy(copia, pais, bytes);
    h->tabela[pos] = copia;

    if (pos >= h->tamTabela) {
        h->numReserva++;
    }
    return true;
}

static bool remover(Hash *h, const char *pais) {
    int pos = pesquisar(h, pais);
    if (pos == -1) {
        return false;
    }

    free(h->tabela[pos]);
    h->tabela[pos] = NULL;

    int fim = h->tamTabela + h->numReserva;
    if (pos < h->tamTabela) {
        /* Promove o primeiro país da reserva com a mesma posição principal. */
        int i = h->tamTabela;
        while (i < fim && calcular_indice(h, h->tabela[i]) != pos) {
            i++;
        }
        if (i == fim) {
            return true;
        }
        h->tabela[pos] = h->tabela[i];
        pos = i;
    }

    /* Fecha o espaço na reserva para manter todas as vagas usadas juntas. */
    for (int i = pos; i < fim - 1; i++) {
        h->tabela[i] = h->tabela[i + 1];
    }
    h->tabela[fim - 1] = NULL;
    h->numReserva--;
    return true;
}

static void mostrar(const Hash *h) {
    for (int i = 0; i < h->tamTabela; i++) {
        const char *pais = h->tabela[i];
        printf("%d Principal %s\n", i, pais == NULL ? "-" : pais);
    }

    int fim = h->tamTabela + h->numReserva;
    for (int i = h->tamTabela; i < fim; i++) {
        printf("%d Reserva %s\n", i, h->tabela[i]);
    }
}

static void liberar(Hash *h) {
    int fim = h->tamTabela + h->numReserva;
    for (int i = 0; i < fim; i++) {
        free(h->tabela[i]);
    }
    free(h->tabela);
}

/* Retorna 1 para uma linha, 0 no fim e -1 em caso de falha. */
static int ler_linha(char **linha, size_t *capacidade) {
    size_t tamanho = 0;
    int caractere;

    while ((caractere = getchar()) != EOF && caractere != '\n') {
        if (tamanho == *capacidade - 1) {
            if (*capacidade > SIZE_MAX / 2) {
                return -1;
            }

            size_t nova_capacidade = *capacidade * 2;
            char *maior = realloc(*linha, nova_capacidade);
            if (maior == NULL) {
                return -1;
            }

            *linha = maior;
            *capacidade = nova_capacidade;
        }

        (*linha)[tamanho++] = (char)caractere;
    }

    if (caractere == EOF && ferror(stdin)) {
        return -1;
    }
    if (caractere == EOF && tamanho == 0) {
        return 0;
    }

    (*linha)[tamanho] = '\0';
    return 1;
}

static char *aparar(char *texto) {
    while (isspace((unsigned char)*texto)) {
        texto++;
    }

    size_t fim = strlen(texto);
    while (fim > 0 && isspace((unsigned char)texto[fim - 1])) {
        fim--;
    }
    texto[fim] = '\0';
    return texto;
}

int main(void) {
    const int tamTabela = 11;
    /* Capacidade adotada para o exercício com base no exemplo público. */
    const int tamReserva = 3;

    size_t capacidade_linha = 64;
    char *linha = malloc(capacidade_linha);
    if (linha == NULL) {
        return EXIT_FAILURE;
    }

    Hash h;
    if (!inicializar(&h, tamTabela, tamReserva)) {
        free(linha);
        return EXIT_FAILURE;
    }

    int leitura;
    while ((leitura = ler_linha(&linha, &capacidade_linha)) == 1) {
        char *inicio = aparar(linha);
        if (inicio[0] == '\0') {
            continue;
        }

        char comando = inicio[0];
        const char *pais = aparar(inicio + 1);
        switch (comando) {
            case 'I':
                if (!inserir(&h, pais)) {
                    puts("Erro");
                }
                break;
            case 'P':
                puts(pesquisar(&h, pais) >= 0 ? "Sim" : "Nao");
                break;
            case 'R':
                if (!remover(&h, pais)) {
                    puts("Erro");
                }
                break;
            case 'M':
                mostrar(&h);
                break;
        }
    }

    liberar(&h);
    free(linha);
    return leitura == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
