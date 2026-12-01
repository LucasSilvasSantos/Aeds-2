#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { MAX_ID = 99999, MAX_LINHA = 1024 };

typedef struct {
    int id, ano, cilindros;
    char marca[80], modelo[160], categoria[80], combustiveis[80];
    char transmissao[80], tracao[80];
    int anoData, mesData, diaData;
    double cilindrada, consumoCidade, consumoEstrada, co2;
    bool turbo;
} Veiculo;

// Tira a quebra deixada pelo fgets para comparar só o nome do modelo.
static void removerQuebra(char *linha) {
    for (int i = 0; linha[i]; i++) {
        if (linha[i] == '\r' || linha[i] == '\n') {
            linha[i] = '\0';
            break;
        }
    }
}

static Veiculo *lerVeiculo(char *linha) {
    Veiculo v = {0};
    char turbo[6];
    int lidos = sscanf(linha,
        "%d,%79[^,],%159[^,],%d,%79[^,],%79[^,],%d,%lf,%79[^,],%79[^,],%lf,%lf,%lf,%5[^,],%d-%d-%d",
        &v.id, v.marca, v.modelo, &v.ano, v.categoria, v.combustiveis, &v.cilindros,
        &v.cilindrada, v.transmissao, v.tracao, &v.consumoCidade, &v.consumoEstrada,
        &v.co2, turbo, &v.anoData, &v.mesData, &v.diaData);
    if (lidos != 17 || v.id < 0 || v.id > MAX_ID) return NULL;
    v.turbo = strcmp(turbo, "true") == 0;
    for (int i = 0; v.combustiveis[i]; i++) {
        if (v.combustiveis[i] == ';') v.combustiveis[i] = ',';
    }

    Veiculo *veiculo = malloc(sizeof(*veiculo));
    if (veiculo == NULL) exit(EXIT_FAILURE);
    *veiculo = v;
    return veiculo;
}

static Veiculo **lerCatalogo(void) {
    const char *caminhos[] = {"/tmp/veiculos.csv", "veiculos.csv", "../veiculos.csv",
        "tps/tp2/2026-2/veiculos.csv", "../../tp2/2026-2/veiculos.csv",
        "../../../tp2/2026-2/veiculos.csv"};
    FILE *csv = NULL;
    for (size_t i = 0; i < sizeof(caminhos) / sizeof(caminhos[0]) && csv == NULL; i++) {
        csv = fopen(caminhos[i], "r");
    }
    if (csv == NULL) return NULL;

    Veiculo **catalogo = calloc(MAX_ID + 1, sizeof(*catalogo));
    if (catalogo == NULL) exit(EXIT_FAILURE);
    char linha[MAX_LINHA];
    if (fgets(linha, sizeof(linha), csv) != NULL) {
        while (fgets(linha, sizeof(linha), csv) != NULL) {
            Veiculo *v = lerVeiculo(linha);
            if (v != NULL) {
                free(catalogo[v->id]);
                catalogo[v->id] = v;
            }
        }
    }
    fclose(csv);
    return catalogo;
}

static void liberarCatalogo(Veiculo **catalogo) {
    for (int id = 0; id <= MAX_ID; id++) free(catalogo[id]);
    free(catalogo);
}

static void imprimir(const Veiculo *v) {
    printf("[%d ## %s ## %s ## %d ## %s ## [%s] ## %d ## %.1f ## %s ## %s ## %.2f ## %.2f ## %.1f ## %s ## %02d/%02d/%04d]\n",
        v->id, v->marca, v->modelo, v->ano, v->categoria, v->combustiveis,
        v->cilindros, v->cilindrada, v->transmissao, v->tracao, v->consumoCidade,
        v->consumoEstrada, v->co2, v->turbo ? "true" : "false",
        v->diaData, v->mesData, v->anoData);
}

static bool lerId(int *id) {
    char linha[MAX_LINHA];
    while (fgets(linha, sizeof(linha), stdin) != NULL) {
        if (sscanf(linha, "%d", id) == 1) return *id != -1;
    }
    return false;
}

typedef struct No {
    const Veiculo *veiculo;
    struct No *esq, *dir;
} No;

static No *inserir(No *no, const Veiculo *veiculo) {
    if (no == NULL) {
        no = malloc(sizeof(*no));
        if (no == NULL) exit(EXIT_FAILURE);
        // O nó guarda o endereço do veículo do catálogo. Os dois filhos começam vazios.
        *no = (No){.veiculo = veiculo};
        return no;
    }
    int ordem = strcmp(veiculo->modelo, no->veiculo->modelo);
    if (ordem < 0) no->esq = inserir(no->esq, veiculo);
    else if (ordem > 0) no->dir = inserir(no->dir, veiculo);
    return no;
}

static void pesquisar(const No *no, const char *modelo) {
    printf("raiz");
    while (no != NULL) {
        int ordem = strcmp(modelo, no->veiculo->modelo);
        if (ordem == 0) {
            puts(" SIM");
            return;
        }
        if (ordem < 0) {
            printf(" esq");
            no = no->esq;
        } else {
            printf(" dir");
            no = no->dir;
        }
    }
    // Chegar a um galho vazio encerra a busca pelo modelo.
    puts(" NAO");
}

// Visita esquerda, nó e direita para imprimir os modelos em ordem alfabética.
static void emOrdem(const No *no) {
    if (no == NULL) return;
    emOrdem(no->esq);
    imprimir(no->veiculo);
    emOrdem(no->dir);
}

// Libera os filhos antes do pai. Os veículos ainda pertencem ao catálogo.
static void liberar(No *no) {
    if (no == NULL) return;
    liberar(no->esq);
    liberar(no->dir);
    free(no);
}

int main(void) {
    Veiculo **catalogo = lerCatalogo();
    if (catalogo == NULL) return EXIT_FAILURE;

    No *raiz = NULL;
    int id;
    while (lerId(&id)) {
        if (id >= 0 && id <= MAX_ID && catalogo[id] != NULL) {
            raiz = inserir(raiz, catalogo[id]);
        }
    }

    char modelo[MAX_LINHA];
    while (fgets(modelo, sizeof(modelo), stdin) != NULL) {
        removerQuebra(modelo);
        if (strcmp(modelo, "FIM") == 0) break;
        pesquisar(raiz, modelo);
    }
    emOrdem(raiz);
    liberar(raiz);
    liberarCatalogo(catalogo);
    return EXIT_SUCCESS;
}
