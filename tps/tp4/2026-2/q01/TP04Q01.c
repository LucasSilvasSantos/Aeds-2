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

static Veiculo *lerVeiculo(char *linha) {
    Veiculo v = {0};
    char turbo[6];
    // O limite em cada campo de texto deixa espaço para o fim da string.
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
                // O ID vira o índice do catálogo, então dá para buscar o veículo direto.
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

enum { K = 10 };

// Só ordena até o limite. A cada troca, procura o menor em todo o trecho que sobrou.
static void ordenar(Veiculo **itens, int n, int limite) {
    for (int i = 0; i < limite && i + 1 < n; i++) {
        int menor = i;
        for (int j = i + 1; j < n; j++) {
            if (strcmp(itens[j]->modelo, itens[menor]->modelo) < 0) menor = j;
        }
        Veiculo *temporario = itens[i];
        itens[i] = itens[menor];
        itens[menor] = temporario;
    }
}

int main(void) {
    Veiculo **catalogo = lerCatalogo();
    if (catalogo == NULL) return EXIT_FAILURE;

    int capacidade = 32, n = 0, id;
    Veiculo **itens = malloc(capacidade * sizeof(*itens));
    if (itens == NULL) exit(EXIT_FAILURE);
    while (lerId(&id)) {
        if (id < 0 || id > MAX_ID || catalogo[id] == NULL) continue;
        // Aumenta o vetor de veículos escolhidos conforme a entrada cresce.
        if (n == capacidade) {
            capacidade *= 2;
            Veiculo **maior = realloc(itens, capacidade * sizeof(*itens));
            if (maior == NULL) exit(EXIT_FAILURE);
            itens = maior;
        }
        itens[n++] = catalogo[id];
    }

    // Se vierem menos de dez veículos válidos, imprime só os que entraram.
    int limite = n < K ? n : K;
    ordenar(itens, n, limite);
    for (int i = 0; i < limite; i++) imprimir(itens[i]);

    free(itens);
    liberarCatalogo(catalogo);
    return EXIT_SUCCESS;
}
