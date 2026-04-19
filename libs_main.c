/*
 * libs_main.c — programa que usa as bibliotecas strutils e vec
 *
 * Compilar tudo junto (forma mais simples):
 *   gcc libs_main.c lib/strutils.c lib/vec.c -Ilib -o libs_main
 *
 * Compilar em etapas (forma real de projetos maiores):
 *   gcc -c lib/strutils.c -Ilib -o strutils.o
 *   gcc -c lib/vec.c      -Ilib -o vec.o
 *   gcc -c libs_main.c    -Ilib -o libs_main.o
 *   gcc strutils.o vec.o libs_main.o -o libs_main
 *
 * Como biblioteca estática (.a):
 *   ar rcs libminha.a strutils.o vec.o
 *   gcc libs_main.o -L. -lminha -Ilib -o libs_main
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "strutils.h"
#include "vec.h"


/* ------------------------------------------------------------ */
void demo_strutils()
{
    printf("=== strutils ===\n");

    /* str_trim */
    char s1[] = "   Ola, mundo!   \n";
    printf("trim: \"%s\"\n", str_trim(s1));

    /* str_toupper / str_tolower */
    char s2[] = "Hello, World!";
    str_toupper(s2);
    printf("upper: %s\n", s2);
    str_tolower(s2);
    printf("lower: %s\n", s2);

    /* str_count */
    int n = str_count("banana", "an");
    printf("\"an\" em \"banana\": %d vez(es)\n", n);

    /* str_dup */
    char *copia = str_dup("texto copiado");
    if (copia) {
        printf("dup: %s\n", copia);
        free(copia);
    }

    /* str_starts_with */
    printf("starts_with(\"prefixo_ok\", \"prefixo\"): %d\n",
           str_starts_with("prefixo_ok", "prefixo"));
    printf("starts_with(\"outro\", \"prefixo\"): %d\n",
           str_starts_with("outro", "prefixo"));
}


/* ------------------------------------------------------------ */
void demo_vec()
{
    printf("\n=== vec (vetor dinamico) ===\n");

    Vec v;
    vec_init(&v);

    /* Adiciona strings (ponteiros para literais, só para demo) */
    vec_push(&v, "primeiro");
    vec_push(&v, "segundo");
    vec_push(&v, "terceiro");

    printf("tamanho: %zu\n", vec_len(&v));

    for (size_t i = 0; i < vec_len(&v); i++)
        printf("  [%zu] = %s\n", i, (char*)vec_get(&v, i));

    /* pop */
    char *ultimo = (char*)vec_pop(&v);
    printf("pop: %s\n", ultimo);
    printf("tamanho apos pop: %zu\n", vec_len(&v));

    /* Vec de inteiros alocados no heap */
    printf("\nvec de inteiros:\n");
    Vec vi;
    vec_init(&vi);

    for (int i = 0; i < 5; i++) {
        int *p = malloc(sizeof(int));
        if (p == NULL) break;
        *p = i * i;
        vec_push(&vi, p);
    }

    for (size_t i = 0; i < vec_len(&vi); i++)
        printf("  [%zu] = %d\n", i, *(int*)vec_get(&vi, i));

    /* Libera os inteiros antes de liberar o vetor */
    for (size_t i = 0; i < vec_len(&vi); i++)
        free(vec_get(&vi, i));
    vec_free(&vi);

    vec_free(&v);
}


/* ------------------------------------------------------------ */
int main()
{
    demo_strutils();
    demo_vec();
    return 0;
}
