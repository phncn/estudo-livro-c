/*
 * vec.c — implementação do vetor dinâmico
 */
#include "vec.h"

#include <stdlib.h>
#include <string.h>

#define CAPACIDADE_INICIAL 8

/* Dobra a capacidade quando o array está cheio */
static int crescer(Vec *v)
{
    size_t nova = v->capacidade == 0 ? CAPACIDADE_INICIAL : v->capacidade * 2;
    void **novo_array = realloc(v->dados, nova * sizeof(void*));
    if (novo_array == NULL) return -1;
    v->dados      = novo_array;
    v->capacidade = nova;
    return 0;
}

int vec_init(Vec *v)
{
    if (v == NULL) return -1;
    v->dados      = NULL;
    v->tamanho    = 0;
    v->capacidade = 0;
    return 0;
}

int vec_push(Vec *v, void *elem)
{
    if (v == NULL) return -1;
    if (v->tamanho == v->capacidade) {
        if (crescer(v) != 0) return -1;
    }
    v->dados[v->tamanho++] = elem;
    return 0;
}

void *vec_get(const Vec *v, size_t i)
{
    if (v == NULL || i >= v->tamanho) return NULL;
    return v->dados[i];
}

void *vec_pop(Vec *v)
{
    if (v == NULL || v->tamanho == 0) return NULL;
    return v->dados[--v->tamanho];
}

size_t vec_len(const Vec *v)
{
    if (v == NULL) return 0;
    return v->tamanho;
}

void vec_free(Vec *v)
{
    if (v == NULL) return;
    free(v->dados);
    v->dados      = NULL;
    v->tamanho    = 0;
    v->capacidade = 0;
}
