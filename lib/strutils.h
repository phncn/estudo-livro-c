/*
 * strutils.h — biblioteca de utilitários de string
 *
 * HEADER GUARD: evita que o arquivo seja incluído mais de uma
 * vez na mesma unidade de compilação (inclui transitiva).
 */
#ifndef STRUTILS_H
#define STRUTILS_H

#include <stddef.h>   /* size_t */

/* ── declarações públicas da biblioteca ── */

/* Remove espaços/tabs/newlines do início e fim.
   Retorna ponteiro para dentro do próprio buffer (sem malloc).
   O buffer original é modificado. */
char *str_trim(char *s);

/* Converte todos os caracteres para maiúsculo (in-place). */
void str_toupper(char *s);

/* Converte todos os caracteres para minúsculo (in-place). */
void str_tolower(char *s);

/* Conta quantas vezes 'sub' aparece em 's'. */
int str_count(const char *s, const char *sub);

/* Duplica a string alocando no heap.
   Chamador é responsável por chamar free(). */
char *str_dup(const char *s);

/* Retorna 1 se 's' começa com 'prefix', 0 caso contrário. */
int str_starts_with(const char *s, const char *prefix);

#endif /* STRUTILS_H */
