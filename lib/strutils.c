/*
 * strutils.c — implementação de strutils.h
 *
 * Inclui o próprio header: garante que declaração e definição
 * estejam em sincronia (o compilador avisa se divergirem).
 */
#include "strutils.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* ── função interna (não visível fora deste .c) ──────────── */
/* 'static' restringe o símbolo a esta unidade de compilação. */
static int eh_espaco(char c)
{
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

/* ── implementações públicas ─────────────────────────────── */

char *str_trim(char *s)
{
    if (s == NULL) return NULL;

    /* avança até o primeiro não-espaço */
    while (*s && eh_espaco(*s))
        s++;

    if (*s == '\0') return s;

    /* encontra o último não-espaço */
    char *fim = s + strlen(s) - 1;
    while (fim > s && eh_espaco(*fim))
        fim--;
    *(fim + 1) = '\0';

    return s;
}

void str_toupper(char *s)
{
    if (s == NULL) return;
    for (; *s; s++)
        *s = (char)toupper((unsigned char)*s);
}

void str_tolower(char *s)
{
    if (s == NULL) return;
    for (; *s; s++)
        *s = (char)tolower((unsigned char)*s);
}

int str_count(const char *s, const char *sub)
{
    if (s == NULL || sub == NULL || *sub == '\0') return 0;

    int contagem = 0;
    size_t tam = strlen(sub);
    const char *p = s;

    while ((p = strstr(p, sub)) != NULL) {
        contagem++;
        p += tam;
    }
    return contagem;
}

char *str_dup(const char *s)
{
    if (s == NULL) return NULL;
    size_t tam = strlen(s) + 1;
    char *copia = malloc(tam);
    if (copia == NULL) return NULL;
    memcpy(copia, s, tam);
    return copia;
}

int str_starts_with(const char *s, const char *prefix)
{
    if (s == NULL || prefix == NULL) return 0;
    return strncmp(s, prefix, strlen(prefix)) == 0;
}
