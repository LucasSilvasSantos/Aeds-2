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

#define VERMELHO 1
#define PRETO    0

typedef struct No {
    const Veiculo* veiculo;
    struct No* esq;
    struct No* dir;
    struct No* pai;
    int cor; /* VERMELHO ou PRETO */
} No;

static void rotacao_esq(No** raiz, No* x) {
    No* y = x->dir;
    // O galho entre x e y passa para a direita de x e mantém a ordem dos modelos.
    x->dir = y->esq;
    if (y->esq != NULL) y->esq->pai = x;
    y->pai = x->pai;
    if (x->pai == NULL) *raiz = y;
    else if (x == x->pai->esq) x->pai->esq = y;
    else x->pai->dir = y;
    y->esq = x;
    x->pai = y;
}

static void rotacao_dir(No** raiz, No* y) {
    No* x = y->esq;
    // Na rotação à direita, esse galho passa para a esquerda de y.
    y->esq = x->dir;
    if (x->dir != NULL) x->dir->pai = y;
    x->pai = y->pai;
    if (y->pai == NULL) *raiz = x;
    else if (y == y->pai->esq) y->pai->esq = x;
    else y->pai->dir = x;
    x->dir = y;
    y->pai = x;
}

// Corrige o caso em que um nó vermelho fica com pai vermelho.
// Revisão da explicação deste método feita com ajuda de IA.
static void inserir_fixup(No** raiz, No* z) {
    while (z->pai != NULL && z->pai->cor == VERMELHO) {
        if (z->pai->pai != NULL && z->pai == z->pai->pai->esq) {
            No* tio = z->pai->pai->dir;
            if (tio != NULL && tio->cor == VERMELHO) {
                // Com o tio vermelho, basta trocar as cores aqui e conferir o avô.
                z->pai->cor = PRETO;
                tio->cor = PRETO;
                z->pai->pai->cor = VERMELHO;
                z = z->pai->pai;
            } else {
                if (z == z->pai->dir) {
                    // Se o caminho do avô até o nó faz uma curva, o primeiro giro alinha os três.
                    z = z->pai;
                    rotacao_esq(raiz, z);
                }
                // Com os dois alinhados, troca as cores e gira no avô.
                z->pai->cor = PRETO;
                z->pai->pai->cor = VERMELHO;
                rotacao_dir(raiz, z->pai->pai);
            }
        } else if (z->pai->pai != NULL) {
            // Se o pai está à direita do avô, os giros seguem o sentido inverso.
            No* tio = z->pai->pai->esq;
            if (tio != NULL && tio->cor == VERMELHO) {
                z->pai->cor = PRETO;
                tio->cor = PRETO;
                z->pai->pai->cor = VERMELHO;
                z = z->pai->pai;
            } else {
                if (z == z->pai->esq) {
                    z = z->pai;
                    rotacao_dir(raiz, z);
                }
                z->pai->cor = PRETO;
                z->pai->pai->cor = VERMELHO;
                rotacao_esq(raiz, z->pai->pai);
            }
        } else break;
    }
    (*raiz)->cor = PRETO; /* raiz sempre preta */
}

static No *inserir(No *raiz, const Veiculo *veiculo) {
    No *no = raiz;
    No *pai = NULL;
    int ordem = 0;

    while (no != NULL) {

        if (no->esq != NULL && no->dir != NULL &&
            no->esq->cor == VERMELHO && no->dir->cor == VERMELHO) {
            // Quando os dois filhos estão vermelhos, passa o vermelho para cima antes de seguir.
            no->cor = VERMELHO;
            no->esq->cor = PRETO;
            no->dir->cor = PRETO;
            inserir_fixup(&raiz, no);
        }
        ordem = strcmp(veiculo->modelo, no->veiculo->modelo);
        if (ordem == 0) return raiz;
        pai = no;
        no = ordem < 0 ? no->esq : no->dir;
    }

    No *novo = malloc(sizeof(*novo));
    if (novo == NULL) exit(EXIT_FAILURE);
    // A folha começa vermelha. O ajuste abaixo trata um possível pai vermelho.
    *novo = (No){.veiculo = veiculo, .pai = pai, .cor = VERMELHO};
    if (pai == NULL) raiz = novo;
    else if (ordem < 0) pai->esq = novo;
    else pai->dir = novo;

    inserir_fixup(&raiz, novo);

    return raiz;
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
    puts(" NAO");
}

static void emOrdem(const No *no) {
    if (no == NULL) return;
    emOrdem(no->esq);
    imprimir(no->veiculo);
    emOrdem(no->dir);
}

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
