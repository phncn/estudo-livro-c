#include <stdio.h>
#include <stddef.h>   /* offsetof */
#include <stdint.h>   /* uint8_t, uint32_t... */

/* ============================================================
   COMO STRUCTS OCUPAM MEMÓRIA EM C
   ============================================================

   Regras do compilador:
   1. Cada membro começa em um endereço múltiplo do seu ALINHAMENTO
   2. O compilador insere bytes de PADDING (preenchimento) para garantir isso
   3. O tamanho final da struct é múltiplo do maior alinhamento interno
   4. A ORDEM dos membros afeta o tamanho total

   Alinhamento típico (x86-64):
     char    → 1 byte  (alinha em 1)
     short   → 2 bytes (alinha em 2)
     int     → 4 bytes (alinha em 4)
     float   → 4 bytes (alinha em 4)
     double  → 8 bytes (alinha em 8)
     pointer → 8 bytes (alinha em 8)
   ============================================================ */


/* ------------------------------------------------------------ */
/* 1. Struct com padding — ordem ruim                           */

struct Ruim {
    char   a;    /* 1 byte  @ offset 0 */
                 /* 3 bytes de padding aqui */
    int    b;    /* 4 bytes @ offset 4 */
    char   c;    /* 1 byte  @ offset 8 */
                 /* 3 bytes de padding aqui */
};               /* total: 12 bytes (podia ser 6!) */

/* Layout na memória:
   [a][pad][pad][pad][b  b  b  b][c][pad][pad][pad]
    0   1    2    3   4  5  6  7  8   9   10   11   */


/* ------------------------------------------------------------ */
/* 2. Struct otimizada — mesmos membros, ordem diferente        */

struct Boa {
    int    b;    /* 4 bytes @ offset 0 */
    char   a;    /* 1 byte  @ offset 4 */
    char   c;    /* 1 byte  @ offset 5 */
                 /* 2 bytes de padding ao final */
};               /* total: 8 bytes */

/* Layout na memória:
   [b  b  b  b][a][c][pad][pad]
    0  1  2  3  4  5   6    7  */


/* ------------------------------------------------------------ */
/* 3. Struct sem padding (todos com mesmo alinhamento)          */

struct SemPadding {
    int  x;   /* 4 bytes @ offset 0 */
    int  y;   /* 4 bytes @ offset 4 */
    int  z;   /* 4 bytes @ offset 8 */
};            /* total: 12 bytes — exato, sem desperdício */


/* ------------------------------------------------------------ */
/* 4. Struct com double — alinhamento de 8 bytes                */

struct ComDouble {
    char   a;      /* 1 byte  @ offset 0 */
                   /* 7 bytes de padding */
    double d;      /* 8 bytes @ offset 8 */
    int    b;      /* 4 bytes @ offset 16 */
                   /* 4 bytes de padding ao final */
};                 /* total: 24 bytes */


/* ------------------------------------------------------------ */
/* 5. Struct empacotada — sem padding (GCC/Clang)               */

struct __attribute__((packed)) Empacotada {
    char   a;    /* 1 byte @ offset 0 */
    int    b;    /* 4 bytes @ offset 1 — desalinhado! */
    char   c;    /* 1 byte @ offset 5 */
};               /* total: 6 bytes — mas acesso mais lento ou
                    comportamento indefinido em algumas arquiteturas */


/* ------------------------------------------------------------ */
/* 6. Struct aninhada                                           */

struct Ponto {
    int x;   /* 4 bytes */
    int y;   /* 4 bytes */
};           /* total: 8 bytes, alinhamento: 4 */

struct Retangulo {
    struct Ponto origem;  /* 8 bytes @ offset 0 */
    struct Ponto fim;     /* 8 bytes @ offset 8 */
    int          cor;     /* 4 bytes @ offset 16 */
                          /* 4 bytes de padding ao final */
};                        /* total: 24 bytes */


/* ------------------------------------------------------------ */
/* 7. Bit fields — controle fino de bits                        */

struct Flags {
    unsigned int ativo    : 1;   /* 1 bit  */
    unsigned int modo     : 2;   /* 2 bits */
    unsigned int prioridade: 4;  /* 4 bits */
    unsigned int reservado: 1;   /* 1 bit  */
};                               /* empacotado em 1 byte (dentro de um int) */


/* ------------------------------------------------------------ */
/* Helper: imprime layout de uma struct                         */
#define MOSTRA(tipo, membro) \
    printf("  %-12s offset=%-3zu tamanho=%zu\n", \
           #membro, offsetof(tipo, membro), sizeof(((tipo*)0)->membro))


void exemplo_layouts()
{
    printf("=== STRUCT RUIM ===\n");
    printf("sizeof(struct Ruim) = %zu bytes\n", sizeof(struct Ruim));
    MOSTRA(struct Ruim, a);
    MOSTRA(struct Ruim, b);
    MOSTRA(struct Ruim, c);

    printf("\n=== STRUCT BOA (mesmos membros, ordem diferente) ===\n");
    printf("sizeof(struct Boa) = %zu bytes\n", sizeof(struct Boa));
    MOSTRA(struct Boa, b);
    MOSTRA(struct Boa, a);
    MOSTRA(struct Boa, c);

    printf("\n=== SEM PADDING ===\n");
    printf("sizeof(struct SemPadding) = %zu bytes\n", sizeof(struct SemPadding));
    MOSTRA(struct SemPadding, x);
    MOSTRA(struct SemPadding, y);
    MOSTRA(struct SemPadding, z);

    printf("\n=== COM DOUBLE ===\n");
    printf("sizeof(struct ComDouble) = %zu bytes\n", sizeof(struct ComDouble));
    MOSTRA(struct ComDouble, a);
    MOSTRA(struct ComDouble, d);
    MOSTRA(struct ComDouble, b);

    printf("\n=== EMPACOTADA (packed) ===\n");
    printf("sizeof(struct Empacotada) = %zu bytes\n", sizeof(struct Empacotada));
    MOSTRA(struct Empacotada, a);
    MOSTRA(struct Empacotada, b);
    MOSTRA(struct Empacotada, c);

    printf("\n=== ANINHADA ===\n");
    printf("sizeof(struct Retangulo) = %zu bytes\n", sizeof(struct Retangulo));
    MOSTRA(struct Retangulo, origem);
    MOSTRA(struct Retangulo, fim);
    MOSTRA(struct Retangulo, cor);
}


/* ------------------------------------------------------------ */
void exemplo_array_structs()
{
    printf("\n=== ARRAY DE STRUCTS — padding se repete! ===\n");

    struct Ruim arr[3];
    printf("sizeof(arr) = %zu  (%zu * 3)\n",
           sizeof(arr), sizeof(struct Ruim));

    /* Cada elemento ocupa 12 bytes incluindo o padding.
       O padding final da struct é necessário para que arr[1]
       também esteja corretamente alinhado.                  */
    printf("&arr[0] = %p\n", (void*)&arr[0]);
    printf("&arr[1] = %p  (diferenca: %td bytes)\n",
           (void*)&arr[1], (char*)&arr[1] - (char*)&arr[0]);
}


/* ------------------------------------------------------------ */
void exemplo_bit_fields()
{
    printf("\n=== BIT FIELDS ===\n");
    printf("sizeof(struct Flags) = %zu bytes\n", sizeof(struct Flags));

    struct Flags f = {0};
    f.ativo     = 1;
    f.modo      = 2;
    f.prioridade = 5;

    printf("ativo=%u modo=%u prioridade=%u\n",
           f.ativo, f.modo, f.prioridade);
}


/* ------------------------------------------------------------ */
void exemplo_inspecao_bytes()
{
    printf("\n=== INSPECAO BYTE A BYTE ===\n");

    struct Boa s = {0};
    s.b = 0x01020304;   /* valor facilmente identificável */
    s.a = 'A';           /* 0x41 */
    s.c = 'Z';           /* 0x5A */

    unsigned char *bytes = (unsigned char*)&s;
    printf("bytes da struct Boa (%zu bytes):\n", sizeof(s));
    for (size_t i = 0; i < sizeof(s); i++)
        printf("  [%zu] = 0x%02X\n", i, bytes[i]);
}


/* ------------------------------------------------------------ */
int main()
{
    exemplo_layouts();
    exemplo_array_structs();
    exemplo_bit_fields();
    exemplo_inspecao_bytes();
    return 0;
}
