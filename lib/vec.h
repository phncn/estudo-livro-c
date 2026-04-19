/*
 * vec.h — biblioteca de vetor dinâmico genérico (tipo void*)
 */
#ifndef VEC_H
#define VEC_H

#include <stddef.h>

typedef struct {
    void  **dados;     /* array de ponteiros */
    size_t  tamanho;   /* quantidade de elementos */
    size_t  capacidade;
} Vec;

/* Inicializa um Vec vazio. Deve ser chamado antes de qualquer uso. */
int  vec_init(Vec *v);

/* Adiciona elemento ao final. Retorna 0 em sucesso, -1 em falha. */
int  vec_push(Vec *v, void *elem);

/* Retorna elemento no índice i. NULL se fora dos limites. */
void *vec_get(const Vec *v, size_t i);

/* Remove e retorna o último elemento. NULL se vazio. */
void *vec_pop(Vec *v);

/* Quantidade de elementos. */
size_t vec_len(const Vec *v);

/* Libera os recursos internos (não libera os elementos, só o array). */
void vec_free(Vec *v);

#endif /* VEC_H */
