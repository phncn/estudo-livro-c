#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* ============================================================
   PERFORMANCE REAL EM C
   ============================================================

   O processador moderno é MUITO mais rápido que a memória RAM.
   Para compensar, existem caches (L1, L2, L3) entre CPU e RAM.

   Hierarquia de memória (latências típicas):
     Registrador  →  < 1 ns
     Cache L1     →  ~1 ns      (32–64 KB)
     Cache L2     →  ~4 ns      (256 KB – 1 MB)
     Cache L3     →  ~10 ns     (8–32 MB)
     RAM          →  ~100 ns
     SSD NVMe     →  ~100 µs
     HDD          →  ~10 ms

   A CPU lê memória em blocos chamados CACHE LINES (64 bytes).
   Se o dado está no cache → acesso rápido (cache hit).
   Se não está → busca na RAM, muito lento (cache miss).

   A chave: escrever código que acessa memória de forma
   SEQUENCIAL e PREVISÍVEL.
   ============================================================ */


/* ------------------------------------------------------------ */
/* Utilitário de tempo em nanossegundos                         */
static double agora_ms()
{
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec * 1000.0 + t.tv_nsec / 1e6;
}

#define N 1024   /* lado da matriz */


/* ------------------------------------------------------------ */
/* 1. CACHE MISS vs CACHE HIT — acesso a matriz
      Row-major: C armazena arrays 2D linha por linha.
      Percorrer por COLUNAS pula 1024 posições a cada acesso
      → cache miss a cada elemento.                            */

int mat[N][N];

void exemplo_cache()
{
    printf("=== CACHE: acesso row-major vs column-major ===\n");

    /* Inicializa */
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            mat[i][j] = i + j;

    long long soma = 0;
    double t0, t1;

    /* Cache-friendly: percorre linha por linha (sequencial na memória) */
    soma = 0;
    t0 = agora_ms();
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            soma += mat[i][j];
    t1 = agora_ms();
    printf("row-major    (cache hit)  : soma=%lld  tempo=%.2f ms\n", soma, t1 - t0);

    /* Cache-unfriendly: percorre coluna por coluna (pulos na memória) */
    soma = 0;
    t0 = agora_ms();
    for (int j = 0; j < N; j++)
        for (int i = 0; i < N; i++)
            soma += mat[i][j];
    t1 = agora_ms();
    printf("column-major (cache miss) : soma=%lld  tempo=%.2f ms\n", soma, t1 - t0);
}


/* ------------------------------------------------------------ */
/* 2. STRUCT LAYOUT — dados quentes juntos (data locality)
      Se você acessa apenas alguns campos com frequência,
      agrupe esses campos juntos para que caibam em poucas
      cache lines.                                              */

#define NPESSOAS 200000

typedef struct {
    int   id;          /* campo quente — acessado sempre */
    float saldo;       /* campo quente */
    char  nome[64];    /* campo frio  — raramente acessado */
    char  endereco[128]; /* campo frio */
} PessoaFria;          /* 204 bytes — campos quentes dispersos */

typedef struct {
    int   id;          /* campo quente */
    float saldo;       /* campo quente */
} PessoaQuente;        /* 8 bytes — só o que é acessado frequentemente */

void exemplo_data_locality()
{
    printf("\n=== DATA LOCALITY: struct quente vs fria ===\n");

    PessoaFria   *frias   = calloc(NPESSOAS, sizeof(PessoaFria));
    PessoaQuente *quentes = calloc(NPESSOAS, sizeof(PessoaQuente));
    if (!frias || !quentes) { free(frias); free(quentes); return; }

    for (int i = 0; i < NPESSOAS; i++) {
        frias[i].id     = quentes[i].id     = i;
        frias[i].saldo  = quentes[i].saldo  = (float)i * 1.5f;
    }

    double soma, t0, t1;

    /* Struct fria: para acessar id+saldo, carrega 204 bytes no cache */
    soma = 0; t0 = agora_ms();
    for (int i = 0; i < NPESSOAS; i++)
        soma += frias[i].id + frias[i].saldo;
    t1 = agora_ms();
    printf("struct fria  (204 bytes): soma=%.0f  tempo=%.2f ms\n", soma, t1 - t0);

    /* Struct quente: carrega só 8 bytes — mais elementos por cache line */
    soma = 0; t0 = agora_ms();
    for (int i = 0; i < NPESSOAS; i++)
        soma += quentes[i].id + quentes[i].saldo;
    t1 = agora_ms();
    printf("struct quente (8 bytes) : soma=%.0f  tempo=%.2f ms\n", soma, t1 - t0);

    free(frias);
    free(quentes);
}


/* ------------------------------------------------------------ */
/* 3. BRANCH PREDICTION — o processador tenta adivinhar
      qual caminho do if será tomado.
      Dados aleatórios → adivinha errado ~50% → pipeline flush.
      Dados ordenados  → adivinha certo quase sempre → rápido. */

#define NELEM 100000

void exemplo_branch_prediction()
{
    printf("\n=== BRANCH PREDICTION: array ordenado vs aleatorio ===\n");

    int *arr = malloc(NELEM * sizeof(int));
    if (!arr) return;

    srand(42);
    for (int i = 0; i < NELEM; i++)
        arr[i] = rand() % 256;

    long long soma;
    double t0, t1;

    /* Array com dados aleatórios — muitos branch mispredict */
    soma = 0; t0 = agora_ms();
    for (int rep = 0; rep < 100; rep++)
        for (int i = 0; i < NELEM; i++)
            if (arr[i] >= 128) soma += arr[i];
    t1 = agora_ms();
    printf("array aleatorio : soma=%lld  tempo=%.2f ms\n", soma, t1 - t0);

    /* Ordena o array */
    int cmp(const void *a, const void *b) { return *(int*)a - *(int*)b; }
    qsort(arr, NELEM, sizeof(int), cmp);

    /* Array ordenado — CPU prevê branch corretamente quase sempre */
    soma = 0; t0 = agora_ms();
    for (int rep = 0; rep < 100; rep++)
        for (int i = 0; i < NELEM; i++)
            if (arr[i] >= 128) soma += arr[i];
    t1 = agora_ms();
    printf("array ordenado  : soma=%lld  tempo=%.2f ms\n", soma, t1 - t0);

    free(arr);
}


/* ------------------------------------------------------------ */
/* 4. FALSE SHARING — threads escrevendo em variáveis
      diferentes mas na MESMA cache line causam invalidação
      mútua (demonstrado aqui com acesso sequencial que simula
      o padrão problemático em arrays compartilhados)           */

#define NCONT 50000000

typedef struct {
    long contador_a;   /* cache line compartilhada */
    long contador_b;   /* mesmo bloco de 64 bytes  */
} ContadoresJuntos;    /* false sharing em multi-thread */

typedef struct {
    long contador_a;
    char pad[56];      /* padding para ocupar cache line inteira (64 bytes) */
    long contador_b;
} ContadoresSeparados; /* cada contador em sua própria cache line */

void exemplo_false_sharing()
{
    printf("\n=== FALSE SHARING: contadores juntos vs separados ===\n");
    printf("(simulacao single-thread do padrao de acesso)\n");

    ContadoresJuntos   j = {0, 0};
    ContadoresSeparados s = {0, {0}, 0};

    double t0, t1;

    t0 = agora_ms();
    for (long i = 0; i < NCONT; i++) { j.contador_a++; j.contador_b++; }
    t1 = agora_ms();
    printf("juntos    (mesma cache line): a=%ld b=%ld  tempo=%.2f ms\n",
           j.contador_a, j.contador_b, t1 - t0);

    t0 = agora_ms();
    for (long i = 0; i < NCONT; i++) { s.contador_a++; s.contador_b++; }
    t1 = agora_ms();
    printf("separados (cache lines dif.): a=%ld b=%ld  tempo=%.2f ms\n",
           s.contador_a, s.contador_b, t1 - t0);
}


/* ------------------------------------------------------------ */
/* 5. LOOP UNROLLING manual — reduz overhead do loop            */

#define NLOOP 100000000

void exemplo_loop_unrolling()
{
    printf("\n=== LOOP UNROLLING ===\n");

    long soma;
    double t0, t1;

    /* Loop normal — uma operação por iteração */
    soma = 0; t0 = agora_ms();
    for (long i = 0; i < NLOOP; i++)
        soma += i;
    t1 = agora_ms();
    printf("loop normal   : soma=%ld  tempo=%.2f ms\n", soma, t1 - t0);

    /* Loop desenrolado — 4 operações por iteração
       Reduz: comparações, incrementos e branch do loop */
    soma = 0; t0 = agora_ms();
    for (long i = 0; i < NLOOP; i += 4) {
        soma += i;
        soma += i + 1;
        soma += i + 2;
        soma += i + 3;
    }
    t1 = agora_ms();
    printf("unrolled (x4) : soma=%ld  tempo=%.2f ms\n", soma, t1 - t0);
    /* Nota: -O2/-O3 faz isso automaticamente. Use para entender o conceito. */
}


/* ------------------------------------------------------------ */
/* 6. PREFETCH manual — dica ao hardware para carregar dados    */

#ifdef __GNUC__
#define PREFETCH(addr) __builtin_prefetch((addr), 0, 1)
#else
#define PREFETCH(addr)
#endif

void exemplo_prefetch()
{
    printf("\n=== PREFETCH ===\n");

    int n = 10000000;
    int *arr = malloc(n * sizeof(int));
    if (!arr) return;
    for (int i = 0; i < n; i++) arr[i] = i;

    long soma;
    double t0, t1;

    soma = 0; t0 = agora_ms();
    for (int i = 0; i < n; i++)
        soma += arr[i];
    t1 = agora_ms();
    printf("sem prefetch: soma=%ld  tempo=%.2f ms\n", soma, t1 - t0);

    /* Pré-carrega dados futuros enquanto processa os atuais */
    soma = 0; t0 = agora_ms();
    for (int i = 0; i < n; i++) {
        PREFETCH(&arr[i + 16]);   /* avisa a CPU: vou precisar daqui a 16 pos. */
        soma += arr[i];
    }
    t1 = agora_ms();
    printf("com prefetch: soma=%ld  tempo=%.2f ms\n", soma, t1 - t0);

    free(arr);
}


/* ------------------------------------------------------------ */
int main()
{
    exemplo_cache();
    exemplo_data_locality();
    exemplo_branch_prediction();
    exemplo_false_sharing();
    exemplo_loop_unrolling();
    exemplo_prefetch();
    return 0;
}
