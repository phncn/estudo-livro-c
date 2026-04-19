#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

/* ============================================================
   ESCREVER CÓDIGO SEGURO EM C
   ============================================================

   Os três grandes problemas de segurança/estabilidade em C:

   1. MEMORY LEAK     — malloc sem free (o processo come RAM)
   2. SEGFAULT        — acesso a memória inválida (crash)
   3. BUFFER OVERFLOW — escrever fora dos limites (crash + vuln.)

   Cada seção mostra o padrão ERRADO comentado e o CORRETO.
   ============================================================ */


/* ============================================================
   PARTE 1 — MEMORY LEAKS
   ============================================================ */

/* ------------------------------------------------------------ */
/* 1a. Caminho de erro sem liberar                              */

typedef struct { char *nome; int idade; } Pessoa;

Pessoa *criar_pessoa_errada(const char *nome, int idade)
{
    Pessoa *p = malloc(sizeof(Pessoa));
    if (p == NULL) return NULL;

    p->nome = malloc(strlen(nome) + 1);
    if (p->nome == NULL) {
        /* ERRO: esqueceu de liberar p antes de retornar NULL */
        return NULL;   /* p vaza! */
    }
    strcpy(p->nome, nome);
    p->idade = idade;
    return p;
}

Pessoa *criar_pessoa_correta(const char *nome, int idade)
{
    Pessoa *p = malloc(sizeof(Pessoa));
    if (p == NULL) return NULL;

    p->nome = malloc(strlen(nome) + 1);
    if (p->nome == NULL) {
        free(p);       /* libera o que já foi alocado */
        return NULL;
    }
    strcpy(p->nome, nome);
    p->idade = idade;
    return p;
}

void destruir_pessoa(Pessoa **pp)
{
    if (pp == NULL || *pp == NULL) return;
    free((*pp)->nome);
    (*pp)->nome = NULL;
    free(*pp);
    *pp = NULL;   /* zera o ponteiro no chamador */
}

void exemplo_leak_struct()
{
    printf("=== LEAK: struct com membros alocados ===\n");

    Pessoa *p = criar_pessoa_correta("Carlos", 30);
    if (p == NULL) { fprintf(stderr, "falha\n"); return; }

    printf("Nome: %s, Idade: %d\n", p->nome, p->idade);

    destruir_pessoa(&p);
    printf("p apos destruir: %p\n", (void*)p);  /* NULL */
}


/* ------------------------------------------------------------ */
/* 1b. Leak em loop — erro clássico de "quase certo"           */

void exemplo_leak_loop()
{
    printf("\n=== LEAK: realocar sem liberar anterior ===\n");

    char *buf = NULL;
    const char *palavras[] = {"um", "dois", "tres"};

    for (int i = 0; i < 3; i++) {
        /* ERRADO:
         * buf = malloc(strlen(palavras[i]) + 1);
         * O bloco anterior vaza a cada iteração!
         */

        /* CORRETO: libera antes de realocar */
        free(buf);
        buf = malloc(strlen(palavras[i]) + 1);
        if (buf == NULL) break;
        strcpy(buf, palavras[i]);
        printf("buf = \"%s\"\n", buf);
    }
    free(buf);
    buf = NULL;
}


/* ============================================================
   PARTE 2 — SEGFAULTS
   ============================================================ */

/* ------------------------------------------------------------ */
/* 2a. Verificar retorno de malloc SEMPRE                       */

void exemplo_null_check()
{
    printf("\n=== SEGFAULT: null check ===\n");

    /* Simulamos falha forçando tamanho absurdo */
    size_t tamanho_absurdo = (size_t)-1;   /* SIZE_MAX */
    int *p = malloc(tamanho_absurdo);

    if (p == NULL) {
        /* CORRETO: trata o erro */
        fprintf(stderr, "malloc falhou: %s\n", strerror(errno));
        /* não usa p */
    } else {
        *p = 42;
        free(p);
    }

    printf("programa nao crashou — null check funcionou\n");
}


/* ------------------------------------------------------------ */
/* 2b. Ponteiro solto (dangling pointer)                        */

void exemplo_dangling()
{
    printf("\n=== SEGFAULT: ponteiro solto ===\n");

    int *p = malloc(sizeof(int));
    if (p == NULL) return;
    *p = 99;

    free(p);
    p = NULL;   /* sem isso: p aponta para memória liberada */

    /* ERRADO (comportamento indefinido):
     * printf("%d\n", *p);  ← p solto!
     */

    if (p != NULL) {       /* CORRETO: checar antes de usar */
        printf("%d\n", *p);
    } else {
        printf("ponteiro e NULL — seguro\n");
    }
}


/* ------------------------------------------------------------ */
/* 2c. Acesso fora dos limites do array                         */

void exemplo_bounds()
{
    printf("\n=== SEGFAULT: acesso fora dos limites ===\n");

    int arr[5] = {1, 2, 3, 4, 5};
    int n = 5;

    /* ERRADO:
     * for (int i = 0; i <= n; i++)   ← <= causa acesso arr[5]!
     *     printf("%d\n", arr[i]);
     */

    /* CORRETO: */
    for (int i = 0; i < n; i++)
        printf("arr[%d] = %d\n", i, arr[i]);
}


/* ------------------------------------------------------------ */
/* 2d. Recursão sem caso base → stack overflow                  */

int fatorial(int n)
{
    /* ERRADO — sem proteção:
     * return n * fatorial(n - 1);  ← infinito se n <= 0
     */

    if (n < 0) return -1;    /* CORRETO: valida entrada */
    if (n == 0) return 1;    /* caso base */
    return n * fatorial(n - 1);
}

void exemplo_recursao()
{
    printf("\n=== SEGFAULT: recursao sem caso base ===\n");
    printf("fatorial(5)  = %d\n", fatorial(5));
    printf("fatorial(-1) = %d  (entrada invalida, tratada)\n", fatorial(-1));
}


/* ============================================================
   PARTE 3 — BUFFER OVERFLOW
   ============================================================ */

/* ------------------------------------------------------------ */
/* 3a. strcpy / gets → nunca usar; preferir strncpy / fgets    */

void exemplo_string_segura()
{
    printf("\n=== BUFFER OVERFLOW: string segura ===\n");

    char destino[10];
    const char *origem = "uma string muito longa para o buffer";

    /* ERRADO:
     * strcpy(destino, origem);  ← escreve além de destino[10]!
     * gets(destino);            ← NUNCA use gets()
     */

    /* CORRETO: limita à capacidade do buffer */
    strncpy(destino, origem, sizeof(destino) - 1);
    destino[sizeof(destino) - 1] = '\0';   /* garante terminador */
    printf("destino: \"%s\"\n", destino);

    /* Ainda melhor com snprintf: */
    char buf[10];
    snprintf(buf, sizeof(buf), "%s", origem);
    printf("snprintf: \"%s\"\n", buf);
}


/* ------------------------------------------------------------ */
/* 3b. sprintf → snprintf                                       */

void exemplo_snprintf()
{
    printf("\n=== BUFFER OVERFLOW: snprintf ===\n");

    char resultado[20];
    int codigo = 12345;
    const char *mensagem = "ERRO_CRITICO_DO_SISTEMA";

    /* ERRADO:
     * sprintf(resultado, "[%d] %s", codigo, mensagem);
     * Pode ultrapassar os 20 bytes!
     */

    /* CORRETO: */
    int escrito = snprintf(resultado, sizeof(resultado),
                           "[%d] %s", codigo, mensagem);
    if (escrito >= (int)sizeof(resultado))
        printf("aviso: string truncada\n");
    printf("resultado: \"%s\"\n", resultado);
}


/* ------------------------------------------------------------ */
/* 3c. leitura de stdin sem limite de tamanho                   */

void exemplo_leitura_stdin()
{
    printf("\n=== LEITURA SEGURA DE STDIN ===\n");
    printf("(exemplo de codigo — nao interativo aqui)\n");

    /*
     * ERRADO:
     *   char buf[100];
     *   scanf("%s", buf);    ← sem limite: overflow se > 99 chars
     *   gets(buf);           ← NUNCA use gets
     *
     * CORRETO:
     *   char buf[100];
     *   if (fgets(buf, sizeof(buf), stdin) != NULL) {
     *       buf[strcspn(buf, "\n")] = '\0';   // remove newline
     *   }
     *
     * ou com scanf limitado:
     *   scanf("%99s", buf);   // 99 = sizeof(buf) - 1
     */

    /* Simulação com string fixa */
    char buf[10];
    const char *entrada_simulada = "hello\n";
    strncpy(buf, entrada_simulada, sizeof(buf) - 1);
    buf[sizeof(buf) - 1] = '\0';
    buf[strcspn(buf, "\n")] = '\0';   /* remove newline */
    printf("lido: \"%s\"\n", buf);
}


/* ============================================================
   PARTE 4 — PADRÕES DEFENSIVOS
   ============================================================ */

/* ------------------------------------------------------------ */
/* 4a. Macro de alocação segura com verificação automática      */

#define MALLOC_SEGURO(tipo, n) \
    ((tipo*)malloc_seguro(sizeof(tipo) * (n), __FILE__, __LINE__))

void *malloc_seguro(size_t tam, const char *arquivo, int linha)
{
    void *p = malloc(tam);
    if (p == NULL) {
        fprintf(stderr, "FATAL: malloc(%zu) falhou em %s:%d\n",
                tam, arquivo, linha);
        exit(EXIT_FAILURE);
    }
    return p;
}


/* ------------------------------------------------------------ */
/* 4b. Função que retorna status de erro, não o dado            */

typedef enum { OK = 0, ERR_MEM, ERR_PARAM } Status;

Status copiar_string(char **dest, const char *src)
{
    if (dest == NULL || src == NULL) return ERR_PARAM;

    size_t tam = strlen(src) + 1;
    *dest = malloc(tam);
    if (*dest == NULL) return ERR_MEM;

    memcpy(*dest, src, tam);
    return OK;
}

void exemplo_status_erro()
{
    printf("\n=== PADRAO: retornar status de erro ===\n");

    char *copia = NULL;
    Status s = copiar_string(&copia, "Ola, mundo!");

    if (s != OK) {
        fprintf(stderr, "erro: %d\n", s);
        return;
    }

    printf("copia: \"%s\"\n", copia);
    free(copia);
    copia = NULL;
}


/* ------------------------------------------------------------ */
/* 4c. Inicializar sempre — nunca confiar em lixo               */

void exemplo_inicializacao()
{
    printf("\n=== PADRAO: inicializar variaveis ===\n");

    /* ERRADO: */
    /* int x;  printf("%d\n", x);  ← lixo! */

    /* CORRETO: */
    int x = 0;
    int arr[5] = {0};          /* zera tudo */
    int *heap = calloc(5, sizeof(int));   /* calloc zera */

    printf("x=%d arr[0]=%d heap[0]=%d\n", x, arr[0], heap[0]);
    free(heap);
    heap = NULL;
}


/* ------------------------------------------------------------ */
int main()
{
    exemplo_leak_struct();
    exemplo_leak_loop();
    exemplo_null_check();
    exemplo_dangling();
    exemplo_bounds();
    exemplo_recursao();
    exemplo_string_segura();
    exemplo_snprintf();
    exemplo_leitura_stdin();
    exemplo_status_erro();
    exemplo_inicializacao();
    return 0;
}
