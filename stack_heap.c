#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ============================================================
   STACK vs HEAP — DE VERDADE
   ============================================================

   STACK                          HEAP
   ───────────────────────────── ──────────────────────────────
   Alocação automática            Alocação manual (malloc/free)
   Liberação automática           Liberação manual (free)
   Tamanho fixo (~1-8 MB)         Limitado pela RAM disponível
   Muito rápida                   Mais lenta (syscall)
   Variáveis locais               Dados que sobrevivem à função
   Escopo = bloco/função          Escopo = até você chamar free()
   ============================================================ */


/* ------------------------------------------------------------ */
/* 1. Diferença de LIFETIME (tempo de vida)
      Este é o erro mais comum em C.
      Retornar endereço de variável local = ponteiro inválido.   */

int* errado_retorna_stack()
{
    int x = 42;
    return &x;   /* PERIGO: x some quando a função retorna! */
}

int* correto_retorna_heap()
{
    int *x = malloc(sizeof(int));
    *x = 42;
    return x;    /* OK: heap sobrevive ao retorno da função   */
}

void exemplo_lifetime()
{
    printf("=== LIFETIME ===\n");

    int *p_ruim = errado_retorna_stack();
    /* p_ruim aponta para memória já descartada — comportamento indefinido */
    printf("stack (INVALIDO): %d  <- lixo ou crash\n", *p_ruim);

    int *p_bom = correto_retorna_heap();
    printf("heap  (valido)  : %d\n", *p_bom);  /* 42, sempre */
    free(p_bom);
    p_bom = NULL;
}


/* ------------------------------------------------------------ */
/* 2. Diferença de ESCOPO                                       */

void exemplo_escopo()
{
    printf("\n=== ESCOPO ===\n");

    {
        int local = 10;           /* stack: existe só neste bloco */
        int *heap = malloc(sizeof(int));
        *heap = 10;               /* heap: existe até o free()    */

        printf("dentro do bloco: local=%d heap=%d\n", local, *heap);

        /* local é destruído ao sair do bloco.
           heap CONTINUA existindo — mas p_heap (o ponteiro) sumiu!
           Resultado: memory leak se não salvar o endereço.       */
        free(heap);   /* deve liberar ANTES de sair ou guardar o ponteiro */
    }

    /* printf("%d", local);  → erro de compilação: local não existe aqui */
    printf("fora do bloco: local nao existe mais\n");
}


/* ------------------------------------------------------------ */
/* 3. TAMANHO: stack tem limite, heap não                       */

void exemplo_tamanho()
{
    printf("\n=== TAMANHO ===\n");

    /* Stack: geralmente ~1-8 MB — arrays grandes causam Stack Overflow */
    /* int gigante[10000000];  ← stack overflow! não faça isso */

    /* Heap: pode alocar MBs/GBs (limitado pela RAM) */
    int n = 1000000;
    int *grande = malloc(n * sizeof(int));
    if (grande == NULL) {
        printf("Sem memoria\n");
        return;
    }
    grande[0]     = 1;
    grande[n - 1] = 999999;
    printf("1 milhao de ints no heap: [0]=%d [ultimo]=%d\n",
           grande[0], grande[n - 1]);
    free(grande);
    grande = NULL;

    /* Stack: ok para pequenos arrays */
    int pequeno[100];
    pequeno[0] = 7;
    printf("array pequeno na stack: %d\n", pequeno[0]);
}


/* ------------------------------------------------------------ */
/* 4. TAMANHO DINÂMICO: só o heap permite                       */

int* criar_array(int n)
{
    /* Stack NÃO permite tamanho desconhecido em C89/C90
       (VLA do C99 existe na stack mas tem riscos e limitações)  */
    int *arr = malloc(n * sizeof(int));
    if (arr == NULL) return NULL;
    for (int i = 0; i < n; i++)
        arr[i] = i * i;
    return arr;
}

void exemplo_tamanho_dinamico()
{
    printf("\n=== TAMANHO DINAMICO ===\n");

    int n = 7;
    int *quadrados = criar_array(n);
    if (quadrados == NULL) return;

    printf("quadrados: ");
    for (int i = 0; i < n; i++)
        printf("%d ", quadrados[i]);   /* 0 1 4 9 16 25 36 */
    printf("\n");

    free(quadrados);
    quadrados = NULL;
}


/* ------------------------------------------------------------ */
/* 5. Onde cada variável REALMENTE vive                         */

int global = 100;          /* DATA   — nem stack nem heap */
int nao_init;              /* BSS    — nem stack nem heap */

void exemplo_onde_vive()
{
    printf("\n=== ONDE CADA VARIAVEL VIVE ===\n");

    int local    = 1;              /* STACK */
    static int stat = 2;           /* DATA  — persiste entre chamadas */
    int *heap    = malloc(sizeof(int)); /* HEAP */
    if (heap == NULL) return;
    *heap = 3;

    printf("global (DATA)  : addr=%p val=%d\n", (void*)&global, global);
    printf("local  (STACK) : addr=%p val=%d\n", (void*)&local,  local);
    printf("static (DATA)  : addr=%p val=%d\n", (void*)&stat,   stat);
    printf("heap   (HEAP)  : addr=%p val=%d\n", (void*)heap,    *heap);

    /* Endereços típicos:
       global/static → baixos (seção de dados do executável)
       heap          → médios
       stack         → altos (cresce para baixo na maioria das arquiteturas) */

    free(heap);
    heap = NULL;
}


/* ------------------------------------------------------------ */
/* 6. Stack overflow na prática (recursão infinita)             */
/*    DESCOMENTADO causaria crash — deixado como referência     */

/*
int recursao_infinita(int n)
{
    return recursao_infinita(n + 1);  // stack overflow!
}
*/


/* ------------------------------------------------------------ */
/* 7. Quando usar cada um — guia prático                        */

typedef struct {
    char *dados;
    int   tamanho;
} Buffer;

Buffer criar_buffer(int n)
{
    Buffer b;
    b.tamanho = n;
    b.dados   = malloc(n * sizeof(char));  /* heap: tamanho dinâmico */
    if (b.dados)
        memset(b.dados, 0, n);
    return b;   /* struct retornada por valor (na stack do chamador) */
                /* mas b.dados ainda aponta para o heap              */
}

void liberar_buffer(Buffer *b)
{
    free(b->dados);
    b->dados   = NULL;
    b->tamanho = 0;
}

void exemplo_pratico()
{
    printf("\n=== PRATICO: struct na stack, dados no heap ===\n");

    /* A struct em si fica na stack (barata),
       mas o buffer de dados fica no heap (tamanho dinâmico).
       Padrão muito comum em C.                                  */
    Buffer buf = criar_buffer(16);
    if (buf.dados == NULL) return;

    snprintf(buf.dados, buf.tamanho, "Ola, C!");
    printf("buffer (%d bytes): \"%s\"\n", buf.tamanho, buf.dados);

    liberar_buffer(&buf);
    printf("apos liberar: dados=%p tamanho=%d\n",
           (void*)buf.dados, buf.tamanho);
}


/* ------------------------------------------------------------ */
int main()
{
    exemplo_lifetime();
    exemplo_escopo();
    exemplo_tamanho();
    exemplo_tamanho_dinamico();
    exemplo_onde_vive();
    exemplo_pratico();
    return 0;
}
