# Gerenciamento Manual de Memória em C

## Regiões de memória

```
┌─────────────┐
│    STACK    │  variáveis locais — alocação/liberação automática
├─────────────┤
│    HEAP     │  alocação manual — você controla com malloc/free
├─────────────┤
│  DATA/BSS   │  globais e estáticas
└─────────────┘
```

Na **stack**, a memória é gerenciada automaticamente pelo compilador. No **heap**, você é responsável por alocar e liberar.

---

## Funções (`<stdlib.h>`)

| Função | O que faz |
|---|---|
| `malloc(n)` | aloca `n` bytes sem inicializar; retorna `void*` ou `NULL` |
| `calloc(q, tam)` | aloca `q * tam` bytes e **zera** tudo |
| `realloc(p, n)` | redimensiona o bloco apontado por `p` para `n` bytes |
| `free(p)` | libera o bloco apontado por `p` |

---

## `malloc` — aloca sem inicializar

```c
int *p = malloc(sizeof(int));
if (p == NULL) {          /* SEMPRE verificar o retorno */
    fprintf(stderr, "Falha ao alocar memoria\n");
    return;
}

*p = 42;
printf("%d\n", *p);   /* 42 */

free(p);
p = NULL;             /* boa prática: evita ponteiro solto */
```

Array dinâmico:

```c
int *arr = malloc(5 * sizeof(int));
arr[0] = 10; arr[1] = 20; /* ... */
free(arr);
```

---

## `calloc` — aloca e **zera**

```c
int *arr = calloc(4, sizeof(int));
/* arr[0] == arr[1] == arr[2] == arr[3] == 0 */
free(arr);
```

Prefira `calloc` quando precisar que todos os valores comecem em zero.

---

## `realloc` — redimensiona

```c
int *arr = malloc(3 * sizeof(int));
arr[0] = 1; arr[1] = 2; arr[2] = 3;

/* Crescer para 6 elementos */
int *tmp = realloc(arr, 6 * sizeof(int));
if (tmp == NULL) {
    free(arr);   /* libera bloco original se falhar */
    return;
}
arr = tmp;       /* só atualiza se teve sucesso */

arr[3] = 4; arr[4] = 5; arr[5] = 6;
free(arr);
```

> **Nunca** faça `arr = realloc(arr, ...)` diretamente — se falhar, o ponteiro original é perdido e a memória vaza.

---

## `free` e boas práticas

```c
free(p);    /* libera a memória */
p = NULL;   /* evita uso acidental do ponteiro solto */

/* free(NULL) é seguro — não faz nada */
```

---

## Erros comuns

### Memory leak — alocar sem liberar

```c
int *p = malloc(sizeof(int));
p = malloc(sizeof(int));   /* o primeiro bloco vazou! */
```

### Use-after-free — usar após liberar

```c
int *p = malloc(sizeof(int));
free(p);
*p = 5;   /* comportamento indefinido! */
```

### Double-free — liberar duas vezes

```c
free(p);
free(p);   /* crash ou comportamento indefinido! */
```

### Buffer overflow — escrever fora do bloco

```c
int *arr = malloc(3 * sizeof(int));
arr[5] = 99;   /* fora dos limites alocados! */
```

---

## Structs dinâmicas

```c
typedef struct { char nome[50]; int idade; } Pessoa;

Pessoa *p = malloc(sizeof(Pessoa));
strcpy(p->nome, "Carlos");
p->idade = 30;
free(p);
p = NULL;
```

Array de structs:

```c
Pessoa *equipe = malloc(3 * sizeof(Pessoa));
strcpy(equipe[0].nome, "Ana"); equipe[0].idade = 25;
/* ... */
free(equipe);
```

---

## Regra de ouro

> **Todo `malloc`/`calloc` deve ter exatamente um `free` correspondente.**

---

## Resumo visual

```
malloc(n)          →  aloca n bytes         (conteúdo indefinido)
calloc(q, tam)     →  aloca q*tam bytes     (tudo zerado)
realloc(p, n)      →  redimensiona bloco p  (dados originais preservados)
free(p)            →  libera o bloco
p = NULL           →  sempre após free()
```

## Arquivo de exemplos

Todos os exemplos executáveis estão em [memoria.c](memoria.c).

```bash
gcc memoria.c -o memoria && ./memoria
```
