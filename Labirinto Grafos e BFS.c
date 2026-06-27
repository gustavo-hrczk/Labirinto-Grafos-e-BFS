/* ============================================================
 *  LABIRINTO COM GRAFOS
 *  Disciplina : Estrutura de Dados  |  Avaliacao N3
 *  Algoritmo  : Busca em Largura (BFS)
 *  Linguagem  : C ANSI
 *  Acadêmico: : Gustavo Hreczuck
 * ============================================================ */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ============================================================
 *  BLOCO 1 — CONSTANTES
 * ============================================================ */

#define MAX_LINHAS  21
#define MAX_COLUNAS 49
#define TAM_FILA   (MAX_LINHAS * MAX_COLUNAS)

#define PAREDE     '*'
#define ENTRADA    'E'  
#define SAIDA      'S'  
#define VISITADO   '.'  
#define CAMINHO    '@'  
#define NAO_ACHADO -1   


/* ============================================================
 *  BLOCO 2 — ESTRUTURAS DE DADOS
 * ============================================================ */

typedef struct {
    int linha;
    int coluna;
} Posicao;

typedef struct {
    Posicao dados[TAM_FILA];
    int     inicio;
    int     fim;
    int     tamanho;
} Fila;

/* ============================================================
 *  BLOCO 3 — VARIAVEIS GLOBAIS DO LABIRINTO
 * ============================================================ */

char labirinto[MAX_LINHAS][MAX_COLUNAS + 1]; /* +1 para '\0' */
int  num_linhas;
int  num_colunas;

/* ============================================================
 *  BLOCO 4 — PROTOTIPOS
 * ============================================================ */

/* --- Fila --- */
void    fila_inicializar  (Fila *f);
int     fila_vazia        (Fila *f);
void    fila_enfileirar   (Fila *f, Posicao p);
Posicao fila_desenfileirar(Fila *f);

/* --- Labirinto --- */
void    carregar_labirinto	(const char *mapa[], int linhas, int colunas);
void    exibir_labirinto  	(void);
int     caminho_livre     	(int l, int c);
Posicao localizar_char    	(char alvo);
int     mesma_posicao     	(Posicao a, Posicao b);
void    erro_nao_encontrado	(char alvo, const char *nome);

/* --- Busca --- */
int marcar_caminho(Posicao entrada, Posicao saida, Posicao pai[MAX_LINHAS][MAX_COLUNAS]);
int bfs           (Posicao entrada, Posicao saida);

/* ============================================================
 *  BLOCO 5 — IMPLEMENTACAO: FILA
 * ============================================================ */

void fila_inicializar(Fila *f) {
    f->inicio  = 0;
    f->fim     = 0;
    f->tamanho = 0;
}

int fila_vazia(Fila *f) {
    return f->tamanho == 0;
}

void fila_enfileirar(Fila *f, Posicao p) {
    f->dados[f->fim] = p;
    f->fim           = (f->fim + 1) % TAM_FILA;
    f->tamanho++;
}

Posicao fila_desenfileirar(Fila *f) {
    Posicao p  = f->dados[f->inicio];
    f->inicio  = (f->inicio + 1) % TAM_FILA;
    f->tamanho--;
    return p;
}

/* ============================================================
 *  BLOCO 6 — IMPLEMENTACAO: LABIRINTO
 * ============================================================ */

void carregar_labirinto(const char *mapa[], int linhas, int colunas) {
    int i;
    num_linhas  = linhas;
    num_colunas = colunas;
    for (i = 0; i < num_linhas; i++) {
        strncpy(labirinto[i], mapa[i], MAX_COLUNAS);
        labirinto[i][MAX_COLUNAS] = '\0';
    }
}

void exibir_labirinto(void) {
    int i;
    for (i = 0; i < num_linhas; i++) {
        printf("  %s\n", labirinto[i]);
    }
}

int caminho_livre(int l, int c) {
    if (l < 0 || l >= num_linhas)  return 0;
    if (c < 0 || c >= num_colunas) return 0;
    return labirinto[l][c] != PAREDE;
}

Posicao localizar_char(char alvo) {
    Posicao p;
    int     i, j;
    for (i = 0; i < num_linhas; i++) {
        for (j = 0; j < num_colunas; j++) {
            if (labirinto[i][j] == alvo) {
                p.linha  = i;
                p.coluna = j;
                return p;
            }
        }
    }
    p.linha  = NAO_ACHADO;
    p.coluna = NAO_ACHADO;
    return p;
}

int mesma_posicao(Posicao a, Posicao b) {
    return (a.linha == b.linha) && (a.coluna == b.coluna);
}

void erro_nao_encontrado(char alvo, const char *nome) {
    printf("\nErro: %s '%c' nao encontrada.\n", nome, alvo);
}

/* ============================================================
 *  BLOCO 7 — IMPLEMENTACAO: BUSCA (BFS)
 * ============================================================ */

int marcar_caminho(Posicao entrada, Posicao saida, Posicao pai[MAX_LINHAS][MAX_COLUNAS]) {
    Posicao cursor;
    int     passos;

    cursor = saida;
    passos = 0;

    while (!mesma_posicao(cursor, entrada)) {
        if (labirinto[cursor.linha][cursor.coluna] != SAIDA  &&
            labirinto[cursor.linha][cursor.coluna] != ENTRADA) {
            labirinto[cursor.linha][cursor.coluna] = CAMINHO;
        }
        cursor = pai[cursor.linha][cursor.coluna];
        passos++;
    }

    return passos;
}

int bfs(Posicao entrada, Posicao saida) {
    int     deslocarLinha[] 	= 	{-1,  1,  0,  0};  /* cima, baixo, esquerda, direita */
    int     deslocarColuna[] 	= 	{ 0,  0, -1,  1};

    int     visitado[MAX_LINHAS][MAX_COLUNAS];
    Posicao pai[MAX_LINHAS][MAX_COLUNAS];
    Fila    fila;
    Posicao atual;
    Posicao vizinho;
    int     i, novaLinha, novaColuna;

    memset(visitado, 0, sizeof(visitado));
    memset(pai,      0, sizeof(pai));

    fila_inicializar(&fila);
    fila_enfileirar(&fila, entrada);
    visitado[entrada.linha][entrada.coluna] = 1;

    while (!fila_vazia(&fila)) {
        atual = fila_desenfileirar(&fila);

        if (mesma_posicao(atual, saida)) {
            return marcar_caminho(entrada, saida, pai);
        }

        for (i = 0; i < 4; i++) {
            novaLinha 	= atual.linha  + deslocarLinha[i];
            novaColuna 	= atual.coluna + deslocarColuna[i];

            if (caminho_livre(novaLinha, novaColuna) && !visitado[novaLinha][novaColuna]) {
                visitado[novaLinha][novaColuna] = 1;
                pai[novaLinha][novaColuna]      = atual;

                vizinho.linha  = novaLinha;
                vizinho.coluna = novaColuna;
                fila_enfileirar(&fila, vizinho);

                if (labirinto[novaLinha][novaColuna] != ENTRADA && labirinto[novaLinha][novaColuna] != SAIDA) {
                    labirinto[novaLinha][novaColuna]  = VISITADO;
                }
            }
        }
    }

    return NAO_ACHADO;
}

/* ============================================================
 *  BLOCO 8 — MAIN
 * ============================================================ */

int main(void) {
    const char *mapa[] = {
        "*************************************************",
        "E       *   *               *           *       *",
        "******  * * * ******* * ***** ***** *** *** * * *",
        "*       *         *   *     *     * *       * * *",
        "* ** * ** ******* *  **** * ***** * * ** **** * *",
        "* *         *   * *       *       * * *   *     *",
        "* *********** * **** ************** *** * * *****",
        "*             *                           *   * *",
        "****** ******** *** ************* * ***** *** * *",
        "*       *       *       *       * *   * * *     *",
        "*** * * * * *** * ***** *** *** * *** * * *******",
        "*   *     *   *   *         *   *   *   * *     *",
        "* ***** ***** * ************* *** * *** * * *** *",
        "* *   * *   * * *     *     * *   *     *     * *",
        "* * * * * * * *** *** * *** * * *** * ********* *",
        "*   * * * * * *   *   *   * * *               * *",
        "*  ** * * * * * *** ***** * ***** * *** * *** * *",
        "*   *   * * * * *   *   * *           *   *   * *",
        "*** ******* * * * * * * * ********* *******   * *",
        "*           *   *     *           *             S",
        "*************************************************"
    };

    Posicao entrada, saida;
    int     passos;

    carregar_labirinto(mapa, 21, 49);

    printf("  ============== LABIRINTO ORIGINAL ===============\n\n");
    exibir_labirinto();

    entrada = localizar_char(ENTRADA);
    saida   = localizar_char(SAIDA);

    if (entrada.linha == NAO_ACHADO) {
        erro_nao_encontrado(ENTRADA, "entrada");
        return EXIT_FAILURE;
    }
    if (saida.linha == NAO_ACHADO) {
        erro_nao_encontrado(SAIDA, "saida");
        return EXIT_FAILURE;
    }

    printf("\n  Entrada localizada:\t linha %i, coluna %i\n", entrada.linha, entrada.coluna);
    printf("  Saida localizada  :\t linha %i, coluna %i\n", 	saida.linha,   saida.coluna);

    passos = bfs(entrada, saida);

    printf("\n Pressione ENTER para exibir o labirinto resolvido.");
    fflush(stdin);
    getchar();

    system("cls");
    printf("  ============== LABIRINTO RESOLVIDO ==============\n\n");

    if (passos == NAO_ACHADO) {
        printf("   Nao existe caminho entre a entrada e a saida.\n");
        return EXIT_FAILURE;
    }

    exibir_labirinto();
    printf("\n Menor caminho encontrado: %i passos.\n", passos);

    return EXIT_SUCCESS;
}
