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

enum { TAMANHO = 83 };

static int hash(const char *modelo) {
    unsigned int soma = 0;
    // Soma os bytes do nome e usa o resto para caber dentro da tabela.
    for (int i = 0; modelo[i]; i++) soma += (unsigned char)modelo[i];
    return soma % TAMANHO;
}

static void inserir(const Veiculo **tabela, const Veiculo *veiculo) {
    int posicao = hash(veiculo->modelo);
    // Só tenta mais uma posição. Se estiver na última, a próxima é a zero.
    if (tabela[posicao] != NULL) posicao = (posicao + 1) % TAMANHO;
    // Se as duas vagas estiverem ocupadas, imprime o modelo que ficou de fora.
    if (tabela[posicao] == NULL) tabela[posicao] = veiculo;
    else puts(veiculo->modelo);
}

// Confere as mesmas duas posições que a inserção poderia ter usado.
static int pesquisar(const Veiculo *const *tabela, const char *modelo) {
    int posicao = hash(modelo);
    if (tabela[posicao] != NULL && strcmp(tabela[posicao]->modelo, modelo) == 0) return posicao;
    posicao = (posicao + 1) % TAMANHO;
    if (tabela[posicao] != NULL && strcmp(tabela[posicao]->modelo, modelo) == 0) return posicao;
    return -1;
}

int main(void) {
    Veiculo **catalogo = lerCatalogo();
    if (catalogo == NULL) return EXIT_FAILURE;

    const Veiculo *tabela[TAMANHO] = {NULL};
    int id;
    while (lerId(&id)) {
        if (id >= 0 && id <= MAX_ID && catalogo[id] != NULL) inserir(tabela, catalogo[id]);
    }

    // O -1 encerra os IDs. A partir daqui a entrada traz os modelos consultados.
    char modelo[MAX_LINHA];
    while (fgets(modelo, sizeof(modelo), stdin) != NULL) {
        removerQuebra(modelo);
        if (strcmp(modelo, "FIM") == 0) break;
        int posicao = pesquisar(tabela, modelo);
        if (posicao < 0) {
            puts("-1");
        } else {
            printf("%d ", posicao);
            imprimir(tabela[posicao]);
        }
    }

    liberarCatalogo(catalogo);
    return EXIT_SUCCESS;
}
