#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum { VERMELHO, PRETO } Cor;

typedef struct No {
    int chave;
    Cor cor;
    struct No *esquerda;
    struct No *direita;
    struct No *pai;
} No;

/* Folhas NULL contam como pretas */
static Cor corDe(const No *no) {
    return no == NULL ? PRETO : no->cor;
}

No *criarNo(int chave) {
    No *novo = malloc(sizeof *novo);
    if (novo == NULL) {
        return NULL;
    }
    novo->chave = chave;
    novo->cor = VERMELHO;
    novo->esquerda = NULL;
    novo->direita = NULL;
    novo->pai = NULL;
    return novo;
}

/* ---------- Rotacoes ---------- */

void rotacionarEsquerda(No **raiz, No *x) {
    No *y = x->direita;

    x->direita = y->esquerda;
    if (y->esquerda != NULL) {
        y->esquerda->pai = x;
    }
    y->pai = x->pai;
    if (x->pai == NULL) {
        *raiz = y;
    } else if (x == x->pai->esquerda) {
        x->pai->esquerda = y;
    } else {
        x->pai->direita = y;
    }
    y->esquerda = x;
    x->pai = y;
}

void rotacionarDireita(No **raiz, No *x) {
    No *y = x->esquerda;

    x->esquerda = y->direita;
    if (y->direita != NULL) {
        y->direita->pai = x;
    }
    y->pai = x->pai;
    if (x->pai == NULL) {
        *raiz = y;
    } else if (x == x->pai->esquerda) {
        x->pai->esquerda = y;
    } else {
        x->pai->direita = y;
    }
    y->direita = x;
    x->pai = y;
}

/* ---------- Insercao ---------- */

void corrigirInsercao(No **raiz, No *z) {
    while (corDe(z->pai) == VERMELHO) {
        No *pai = z->pai;
        No *avo = pai->pai; /* existe: a raiz nunca e vermelha */
        No *tio = (pai == avo->esquerda) ? avo->direita : avo->esquerda;

        if (corDe(tio) == VERMELHO) { /* tio vermelho: recoloracao */
            pai->cor = PRETO;
            tio->cor = PRETO;
            avo->cor = VERMELHO;
            z = avo;
        } else if (pai == avo->esquerda) {
            if (z == pai->direita) { /* esquerda-direita */
                rotacionarEsquerda(raiz, pai);
                z = pai;
                pai = z->pai;
            }
            pai->cor = PRETO; /* esquerda-esquerda */
            avo->cor = VERMELHO;
            rotacionarDireita(raiz, avo);
        } else {
            if (z == pai->esquerda) { /* direita-esquerda */
                rotacionarDireita(raiz, pai);
                z = pai;
                pai = z->pai;
            }
            pai->cor = PRETO; /* direita-direita */
            avo->cor = VERMELHO;
            rotacionarEsquerda(raiz, avo);
        }
    }
    (*raiz)->cor = PRETO;
}

/* Retorna 1 se inseriu, 0 se ja existia, -1 se faltou memoria */
int inserir(No **raiz, int chave) {
    No *pai = NULL;
    No **ligacao = raiz;

    while (*ligacao != NULL) {
        pai = *ligacao;
        if (chave == pai->chave) {
            return 0;
        }
        ligacao = (chave < pai->chave) ? &pai->esquerda : &pai->direita;
    }

    No *novo = criarNo(chave);
    if (novo == NULL) {
        return -1;
    }
    novo->pai = pai;
    *ligacao = novo;
    corrigirInsercao(raiz, novo);
    return 1;
}

/* ---------- Busca e percursos ---------- */

No *buscar(No *raiz, int chave) {
    if (raiz == NULL || raiz->chave == chave) {
        return raiz;
    }
    return buscar(chave < raiz->chave ? raiz->esquerda : raiz->direita, chave);
}

void preOrdem(const No *raiz) {
    if (raiz == NULL) return;
    printf("%d ", raiz->chave);
    preOrdem(raiz->esquerda);
    preOrdem(raiz->direita);
}

void emOrdem(const No *raiz) {
    if (raiz == NULL) return;
    emOrdem(raiz->esquerda);
    printf("%d ", raiz->chave);
    emOrdem(raiz->direita);
}

void posOrdem(const No *raiz) {
    if (raiz == NULL) return;
    posOrdem(raiz->esquerda);
    posOrdem(raiz->direita);
    printf("%d ", raiz->chave);
}

/* ---------- Remocao ---------- */

No *encontrarMinimo(No *raiz) {
    while (raiz->esquerda != NULL) {
        raiz = raiz->esquerda;
    }
    return raiz;
}

/* x carrega um "preto extra"; pai e necessario porque x pode ser NULL */
void corrigirRemocao(No **raiz, No *x, No *pai) {
    while (x != *raiz && corDe(x) == PRETO) {
        if (x == pai->esquerda) {
            No *irmao = pai->direita;

            if (corDe(irmao) == VERMELHO) {
                irmao->cor = PRETO;
                pai->cor = VERMELHO;
                rotacionarEsquerda(raiz, pai);
                irmao = pai->direita;
            }
            if (corDe(irmao->esquerda) == PRETO && corDe(irmao->direita) == PRETO) {
                irmao->cor = VERMELHO;
                x = pai;
                pai = x->pai;
            } else {
                if (corDe(irmao->direita) == PRETO) {
                    irmao->esquerda->cor = PRETO;
                    irmao->cor = VERMELHO;
                    rotacionarDireita(raiz, irmao);
                    irmao = pai->direita;
                }
                irmao->cor = pai->cor;
                pai->cor = PRETO;
                irmao->direita->cor = PRETO;
                rotacionarEsquerda(raiz, pai);
                x = *raiz;
            }
        } else {
            No *irmao = pai->esquerda;

            if (corDe(irmao) == VERMELHO) {
                irmao->cor = PRETO;
                pai->cor = VERMELHO;
                rotacionarDireita(raiz, pai);
                irmao = pai->esquerda;
            }
            if (corDe(irmao->esquerda) == PRETO && corDe(irmao->direita) == PRETO) {
                irmao->cor = VERMELHO;
                x = pai;
                pai = x->pai;
            } else {
                if (corDe(irmao->esquerda) == PRETO) {
                    irmao->direita->cor = PRETO;
                    irmao->cor = VERMELHO;
                    rotacionarEsquerda(raiz, irmao);
                    irmao = pai->esquerda;
                }
                irmao->cor = pai->cor;
                pai->cor = PRETO;
                irmao->esquerda->cor = PRETO;
                rotacionarDireita(raiz, pai);
                x = *raiz;
            }
        }
    }
    if (x != NULL) {
        x->cor = PRETO;
    }
}

/* Retorna 1 se removeu, 0 se nao encontrou */
int remover(No **raiz, int chave) {
    No *alvo = buscar(*raiz, chave);
    if (alvo == NULL) {
        return 0;
    }

    /* Dois filhos: copia o sucessor e passa a remove-lo */
    if (alvo->esquerda != NULL && alvo->direita != NULL) {
        No *sucessor = encontrarMinimo(alvo->direita);
        alvo->chave = sucessor->chave;
        alvo = sucessor;
    }

    /* Folha ou um filho */
    No *filho = (alvo->esquerda != NULL) ? alvo->esquerda : alvo->direita;
    No *pai = alvo->pai;

    if (filho != NULL) {
        filho->pai = pai;
    }
    if (pai == NULL) {
        *raiz = filho;
    } else if (alvo == pai->esquerda) {
        pai->esquerda = filho;
    } else {
        pai->direita = filho;
    }

    if (alvo->cor == PRETO) {
        corrigirRemocao(raiz, filho, pai);
    }
    free(alvo);
    return 1;
}

/* ---------- Cores e altura preta ---------- */

/* Pretos de qualquer caminho ate as folhas NULL, incluindo a folha.
   Retorna -1 se houver vermelho-vermelho ou caminhos diferentes. */
int verificarSubarvore(const No *no) {
    if (no == NULL) return 1;

    if (no->cor == VERMELHO &&
        (corDe(no->esquerda) == VERMELHO || corDe(no->direita) == VERMELHO)) {
        return -1;
    }

    int e = verificarSubarvore(no->esquerda);
    int d = verificarSubarvore(no->direita);
    if (e == -1 || d == -1 || e != d) return -1;

    return e + (no->cor == PRETO);
}

/* Arvore deitada: direita em cima, esquerda embaixo */
void exibirCores(const No *no, int nivel) {
    if (no == NULL) return;
    exibirCores(no->direita, nivel + 1);
    printf("%*s%d (%s)\n", nivel * 6, "", no->chave,
           no->cor == VERMELHO ? "V" : "P");
    exibirCores(no->esquerda, nivel + 1);
}

void exibirCoresEAlturaPreta(const No *raiz) {
    if (raiz == NULL) {
        printf("Arvore vazia. Altura preta: 0\n");
        return;
    }

    exibirCores(raiz, 0);

    int total = verificarSubarvore(raiz);
    if (total == -1 || raiz->cor != PRETO) {
        printf("ERRO: propriedades rubro-negras violadas\n");
        return;
    }
    /* A altura preta nao conta o proprio no, que aqui e a raiz preta */
    printf("Altura preta: %d\n", total - 1);
    printf("Propriedades rubro-negras: OK\n");
}

void liberarArvore(No *raiz) {
    if (raiz == NULL) return;
    liberarArvore(raiz->esquerda);
    liberarArvore(raiz->direita);
    free(raiz);
}

/* ---------- Interface ---------- */

/* Retorna 1 com um inteiro valido em *valor, ou 0 no fim da entrada */
int lerInteiro(const char *mensagem, int *valor) {
    char linha[64];

    for (;;) {
        printf("%s", mensagem);
        fflush(stdout);
        if (fgets(linha, sizeof linha, stdin) == NULL) {
            return 0;
        }

        char *fim;
        errno = 0;
        long n = strtol(linha, &fim, 10);
        int temDigito = fim != linha;
        while (*fim == ' ' || *fim == '\t' || *fim == '\r' || *fim == '\n') {
            fim++;
        }
        if (temDigito && *fim == '\0' && errno == 0 && n >= INT_MIN && n <= INT_MAX) {
            *valor = (int)n;
            return 1;
        }

        /* descarta o resto de uma linha longa demais */
        int c = 0;
        while (strchr(linha, '\n') == NULL && c != '\n' && c != EOF) {
            c = getchar();
        }
        printf("Entrada invalida.\n");
    }
}

void menuPercursos(const No *raiz) {
    int opcao;

    printf("\n1 - Pre-ordem\n2 - Em ordem\n3 - Pos-ordem\n");
    if (!lerInteiro("Opcao: ", &opcao)) return;

    switch (opcao) {
        case 1:
            preOrdem(raiz);
            printf("\n");
            break;
        case 2:
            emOrdem(raiz);
            printf("\n");
            break;
        case 3:
            posOrdem(raiz);
            printf("\n");
            break;
        default:
            printf("Opcao invalida.\n");
    }
}

int main(void) {
    No *raiz = NULL;
    int opcao = -1;
    int valor;

    do {
        printf("\n1 - Inserir valor\n"
               "2 - Buscar valor\n"
               "3 - Remover valor\n"
               "4 - Percorrer arvore\n"
               "5 - Exibir cores e altura preta\n"
               "0 - Sair\n");
        if (!lerInteiro("Opcao: ", &opcao)) break;

        switch (opcao) {
            case 1:
                if (!lerInteiro("Valor: ", &valor)) break;
                switch (inserir(&raiz, valor)) {
                    case 1:  printf("%d inserido.\n", valor); break;
                    case 0:  printf("%d ja existe na arvore.\n", valor); break;
                    default: printf("Erro: memoria insuficiente.\n");
                }
                break;
            case 2:
                if (!lerInteiro("Valor: ", &valor)) break;
                printf("%d %s.\n", valor,
                       buscar(raiz, valor) ? "encontrado" : "nao encontrado");
                break;
            case 3:
                if (!lerInteiro("Valor: ", &valor)) break;
                printf("%d %s.\n", valor,
                       remover(&raiz, valor) ? "removido" : "nao encontrado");
                break;
            case 4:
                menuPercursos(raiz);
                break;
            case 5:
                exibirCoresEAlturaPreta(raiz);
                break;
            case 0:
                break;
            default:
                printf("Opcao invalida.\n");
        }
    } while (opcao != 0);

    liberarArvore(raiz);
    return 0;
}
