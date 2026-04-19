#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ============================================================
   GERENCIAMENTO MANUAL DE MEMÓRIA EM C
   ============================================================

   Em C, a memória é dividida em regiões principais:

   STACK (pilha)  → variáveis locais, alocação automática/liberação
   HEAP           → alocação manual; você controla quando alocar e liberar
   DATA / BSS     → variáveis globais e estáticas

   Funções da biblioteca <stdlib.h>:

     malloc(n)        → aloca n bytes; retorna void* ou NULL se falhar
     calloc(q, tam)   → aloca q*tam bytes e zera tudo
     realloc(p, n)    → redimensiona bloco apontado por p para n bytes
     free(p)          → libera o bloco apontado por p

   REGRA DE OURO: todo malloc/calloc deve ter um free correspondente.
   ============================================================ */


/* ------------------------------------------------------------ */
/* 1. malloc — aloca memória sem inicializar                    */
void exemplo_malloc()
{
    printf("=== malloc ===\n");

    /* Aloca espaço para 1 inteiro */
    int *p = malloc(sizeof(int));
    if (p == NULL) {           /* SEMPRE verificar retorno! */
        fprintf(stderr, "Falha ao alocar memoria\n");
        return;
    }

    *p = 42;
    printf("valor alocado no heap: %d\n", *p);

    free(p);           /* devolve a memória ao sistema */
    p = NULL;          /* boa prática: evita "ponteiro solto" */

    /* Aloca array de 5 inteiros */
    int n = 5;
    int *arr = malloc(n * sizeof(int));
    if (arr == NULL) { fprintf(stderr, "Falha\n"); return; }

    for (int i = 0; i < n; i++)
        arr[i] = i * 10;

    printf("array: ");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);   /* 0 10 20 30 40 */
    printf("\n");

    free(arr);
    arr = NULL;
}


/* ------------------------------------------------------------ */
/* 2. calloc — aloca E ZERA a memória                           */
void exemplo_calloc()
{
    printf("\n=== calloc ===\n");

    int n = 4;
    /* calloc(quantidade, tamanho_de_cada_elemento) */
    int *arr = calloc(n, sizeof(int));
    if (arr == NULL) { fprintf(stderr, "Falha\n"); return; }

    /* Todos os elementos já são 0 */
    printf("apos calloc: ");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);   /* 0 0 0 0 */
    printf("\n");

    free(arr);
    arr = NULL;
}


/* ------------------------------------------------------------ */
/* 3. realloc — redimensiona um bloco existente                 */
void exemplo_realloc()
{
    printf("\n=== realloc ===\n");

    int *arr = malloc(3 * sizeof(int));
    if (arr == NULL) { fprintf(stderr, "Falha\n"); return; }

    arr[0] = 1; arr[1] = 2; arr[2] = 3;

    /* Cresce o array de 3 para 6 elementos */
    /* IMPORTANTE: usar ponteiro temporário; se realloc falhar,
       o ponteiro original ainda é válido e deve ser liberado    */
    int *tmp = realloc(arr, 6 * sizeof(int));
    if (tmp == NULL) {
        fprintf(stderr, "Falha no realloc\n");
        free(arr);   /* libera bloco original */
        return;
    }
    arr = tmp;       /* só atualiza se realloc teve sucesso */

    arr[3] = 4; arr[4] = 5; arr[5] = 6;

    printf("array apos realloc: ");
    for (int i = 0; i < 6; i++)
        printf("%d ", arr[i]);   /* 1 2 3 4 5 6 */
    printf("\n");

    free(arr);
    arr = NULL;
}


/* ------------------------------------------------------------ */
/* 4. Alocação de string dinâmica                               */
void exemplo_string()
{
    printf("\n=== string dinamica ===\n");

    const char *origem = "Ola, mundo!";
    size_t tam = strlen(origem) + 1;   /* +1 para o '\0' */

    char *copia = malloc(tam * sizeof(char));
    if (copia == NULL) { fprintf(stderr, "Falha\n"); return; }

    strcpy(copia, origem);
    printf("copia: %s\n", copia);

    /* Concatenar mais texto */
    const char *extra = " Aprendendo C.";
    char *tmp = realloc(copia, tam + strlen(extra));
    if (tmp == NULL) { free(copia); return; }
    copia = tmp;

    strcat(copia, extra);
    printf("apos concat: %s\n", copia);

    free(copia);
    copia = NULL;
}


/* ------------------------------------------------------------ */
/* 5. Erros comuns                                              */
void exemplo_erros_comuns()
{
    printf("\n=== ERROS COMUNS (comentados para nao executar) ===\n");

    /*
     * MEMORY LEAK — alocar sem liberar:
     *
     *   int *p = malloc(sizeof(int));
     *   p = malloc(sizeof(int));   // o primeiro bloco vaza!
     *
     * ----------------------------------------------------
     * USE-AFTER-FREE — usar ponteiro após liberar:
     *
     *   int *p = malloc(sizeof(int));
     *   free(p);
     *   *p = 5;   // comportamento indefinido!
     *
     * ----------------------------------------------------
     * DOUBLE-FREE — liberar duas vezes:
     *
     *   free(p);
     *   free(p);   // comportamento indefinido / crash!
     *
     * Solução: sempre fazer  p = NULL  após free().
     *          free(NULL) é seguro e não faz nada.
     *
     * ----------------------------------------------------
     * BUFFER OVERFLOW — escrever além do bloco alocado:
     *
     *   int *arr = malloc(3 * sizeof(int));
     *   arr[5] = 99;   // fora dos limites!
     */

    printf("Leia os comentarios no codigo fonte.\n");
}


/* ------------------------------------------------------------ */
/* 6. Struct alocada dinamicamente                              */
typedef struct {
    char nome[50];
    int  idade;
} Pessoa;

void exemplo_struct()
{
    printf("\n=== struct dinamica ===\n");

    Pessoa *p = malloc(sizeof(Pessoa));
    if (p == NULL) { fprintf(stderr, "Falha\n"); return; }

    strcpy(p->nome, "Carlos");
    p->idade = 30;

    printf("Nome: %s, Idade: %d\n", p->nome, p->idade);

    free(p);
    p = NULL;

    /* Array de structs */
    int n = 3;
    Pessoa *equipe = malloc(n * sizeof(Pessoa));
    if (equipe == NULL) { fprintf(stderr, "Falha\n"); return; }

    strcpy(equipe[0].nome, "Ana");   equipe[0].idade = 25;
    strcpy(equipe[1].nome, "Bruno"); equipe[1].idade = 28;
    strcpy(equipe[2].nome, "Carla"); equipe[2].idade = 22;

    for (int i = 0; i < n; i++)
        printf("  %s (%d)\n", equipe[i].nome, equipe[i].idade);

    free(equipe);
    equipe = NULL;
}


/* ------------------------------------------------------------ */
int main()
{
    exemplo_malloc();
    exemplo_calloc();
    exemplo_realloc();
    exemplo_string();
    exemplo_erros_comuns();
    exemplo_struct();
    return 0;
}
