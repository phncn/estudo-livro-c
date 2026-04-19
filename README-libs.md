# Criar Bibliotecas em C

## Conceito

Uma biblioteca em C é composta de dois arquivos por módulo:

| Arquivo | Papel |
|---|---|
| `.h` (header) | **interface pública** — declara o que existe |
| `.c` (source) | **implementação** — define como funciona |

Quem usa a biblioteca inclui apenas o `.h` e linka com o `.c` compilado. Não precisa saber como está implementado.

---

## Estrutura do projeto

```
projeto/
├── lib/
│   ├── strutils.h   ← interface da lib de strings
│   ├── strutils.c   ← implementação
│   ├── vec.h        ← interface do vetor dinâmico
│   └── vec.c        ← implementação
└── libs_main.c      ← programa que usa as libs
```

---

## 1. O arquivo `.h` — header

### Header guard — regra obrigatória

Evita que o mesmo header seja incluído duas vezes na mesma unidade de compilação (erro de redefinição):

```c
#ifndef STRUTILS_H   // se ainda não foi definido...
#define STRUTILS_H   // define agora

// ... conteúdo do header ...

#endif /* STRUTILS_H */
```

O nome da macro é por convenção `NOME_DO_ARQUIVO_H` em maiúsculas.

### O que vai no `.h`

```c
#ifndef STRUTILS_H
#define STRUTILS_H

#include <stddef.h>   /* tipos que a interface usa */

/* Apenas DECLARAÇÕES — não implementações */
char  *str_trim(char *s);
void   str_toupper(char *s);
int    str_count(const char *s, const char *sub);
char  *str_dup(const char *s);

#endif
```

**Regra:** o `.h` declara; o `.c` define.

---

## 2. O arquivo `.c` — implementação

```c
#include "strutils.h"   // inclui o próprio header (sincronia decl/def)
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

/* Função INTERNA — não exposta no header */
static int eh_espaco(char c) {        // static = só visível neste .c
    return c == ' ' || c == '\t' || c == '\n';
}

/* Implementação pública */
char *str_trim(char *s) {
    if (s == NULL) return NULL;
    while (*s && eh_espaco(*s)) s++;
    // ...
    return s;
}
```

### `static` para funções internas

`static` em função de arquivo restringe a visibilidade a aquela unidade de compilação. Use para funções auxiliares que não devem ser parte da API pública:

```c
static int crescer(Vec *v) { ... }   // ninguém de fora vê isso
```

---

## 3. Como compilar

### Tudo junto (projetos pequenos)

```bash
gcc libs_main.c lib/strutils.c lib/vec.c -Ilib -o libs_main
```

- `-Ilib` diz ao compilador onde procurar os headers

### Em etapas — `.o` (object files)

```bash
# Compila cada .c separadamente em .o
gcc -c lib/strutils.c -Ilib -o strutils.o
gcc -c lib/vec.c      -Ilib -o vec.o
gcc -c libs_main.c    -Ilib -o libs_main.o

# Linka os .o em um executável
gcc strutils.o vec.o libs_main.o -o libs_main
```

Vantagem: ao alterar só `strutils.c`, recompila apenas `strutils.o`.

### Como biblioteca estática (`.a`)

```bash
# 1. Compila os .o
gcc -c lib/strutils.c -Ilib
gcc -c lib/vec.c      -Ilib

# 2. Empacota em um .a
ar rcs libminha.a strutils.o vec.o

# 3. Compila o programa linkando com a lib
gcc libs_main.c -Ilib -L. -lminha -o libs_main
#                     ^^^  ^^^^^^
#                     onde procurar .a   nome sem "lib" e ".a"
```

---

## 4. Exemplo: `strutils`

```c
/* uso */
#include "strutils.h"
#include <stdlib.h>

char s[] = "   Ola, mundo!   \n";
printf("%s\n", str_trim(s));          // "Ola, mundo!"

str_toupper(s);                       // "OLA, MUNDO!"

int n = str_count("banana", "an");    // 2

char *copia = str_dup("texto");       // aloca no heap
free(copia);                          // chamador libera
```

---

## 5. Exemplo: `vec` — vetor dinâmico genérico

```c
#include "vec.h"
#include <stdlib.h>

Vec v;
vec_init(&v);

vec_push(&v, "primeiro");
vec_push(&v, "segundo");

printf("%s\n", (char*)vec_get(&v, 0));   // "primeiro"
printf("%zu\n", vec_len(&v));            // 2

char *ultimo = vec_pop(&v);              // "segundo"

vec_free(&v);   // libera o array interno
```

Usando com `int*`:
```c
int *p = malloc(sizeof(int));
*p = 42;
vec_push(&v, p);

int val = *(int*)vec_get(&v, 0);   // 42

// liberar os elementos antes de liberar o vec
for (size_t i = 0; i < vec_len(&v); i++)
    free(vec_get(&v, i));
vec_free(&v);
```

---

## 6. Boas práticas de biblioteca

### Prefixo nos nomes — evita colisão

```c
/* RUIM — "count" pode conflitar com qualquer coisa */
int count(const char *s, const char *sub);

/* BOM — prefixo identifica a lib */
int str_count(const char *s, const char *sub);
int vec_len(const Vec *v);
```

### O header inclui só o que a interface precisa

```c
/* strutils.h */
#include <stddef.h>   // precisa de size_t na interface

/* NÃO inclua <string.h>, <ctype.h> etc. — são detalhes de implementação */
/* Inclua esses no .c */
```

### Documentação junto à declaração

```c
/* Remove espaços do início e fim.
   Modifica 's' in-place e retorna ponteiro para dentro de 's'.
   Retorna NULL se 's' for NULL. */
char *str_trim(char *s);
```

---

## Resumo do fluxo

```
strutils.h  ←── incluído por ──→  libs_main.c
    ↑                                   │
    │ inclui o próprio header            │
strutils.c                              │
    │                                   │
    └── gcc -c ──→ strutils.o ──┐       │
                                 ├──→ libs_main (executável)
vec.c ──── gcc -c ──→ vec.o ────┘
```

## Arquivos

| Arquivo | Papel |
|---|---|
| [lib/strutils.h](lib/strutils.h) | interface da lib de strings |
| [lib/strutils.c](lib/strutils.c) | implementação |
| [lib/vec.h](lib/vec.h) | interface do vetor dinâmico |
| [lib/vec.c](lib/vec.c) | implementação |
| [libs_main.c](libs_main.c) | programa que usa as libs |

```bash
gcc libs_main.c lib/strutils.c lib/vec.c -Ilib -o libs_main && ./libs_main
```
