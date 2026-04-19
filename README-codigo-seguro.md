# Escrever Código Seguro em C

## Os três grandes problemas

| Problema | O que é | Consequência |
|---|---|---|
| **Memory leak** | `malloc` sem `free` | processo come RAM progressivamente |
| **Segfault** | acesso a memória inválida | crash imediato |
| **Buffer overflow** | escrita fora dos limites | crash + vulnerabilidade de segurança |

---

## Parte 1 — Memory Leaks

### Liberar tudo nos caminhos de erro

Quando uma função aloca múltiplos recursos e falha no meio, tudo que já foi alocado deve ser liberado antes de retornar.

```c
/* ERRADO */
Pessoa *criar(const char *nome) {
    Pessoa *p = malloc(sizeof(Pessoa));
    if (p == NULL) return NULL;

    p->nome = malloc(strlen(nome) + 1);
    if (p->nome == NULL)
        return NULL;   // p vaza!
}

/* CORRETO */
Pessoa *criar(const char *nome) {
    Pessoa *p = malloc(sizeof(Pessoa));
    if (p == NULL) return NULL;

    p->nome = malloc(strlen(nome) + 1);
    if (p->nome == NULL) {
        free(p);       // libera o que já foi alocado
        return NULL;
    }
    return p;
}
```

### Função destruidora que zera o ponteiro

Receba `**pp` para poder zerar o ponteiro no chamador — evita uso acidental depois da liberação:

```c
void destruir_pessoa(Pessoa **pp) {
    if (pp == NULL || *pp == NULL) return;
    free((*pp)->nome);
    (*pp)->nome = NULL;
    free(*pp);
    *pp = NULL;   // zera o ponteiro no chamador
}

// uso:
Pessoa *p = criar("Carlos");
destruir_pessoa(&p);
// p == NULL aqui — seguro
```

### Não realocar sem liberar o anterior

```c
/* ERRADO — vaza o bloco anterior a cada iteração */
for (int i = 0; i < n; i++) {
    buf = malloc(tamanho);
    strcpy(buf, palavras[i]);
}

/* CORRETO */
for (int i = 0; i < n; i++) {
    free(buf);   // libera antes de realocar
    buf = malloc(tamanho);
    if (buf == NULL) break;
    strcpy(buf, palavras[i]);
}
free(buf);
```

---

## Parte 2 — Segfaults

### Verificar retorno de `malloc` sempre

```c
int *p = malloc(sizeof(int));
if (p == NULL) {
    fprintf(stderr, "malloc falhou: %s\n", strerror(errno));
    return;   // ou exit, ou propaga o erro
}
*p = 42;   // só usa depois da verificação
```

### Zerar ponteiro após `free` — evita dangling pointer

```c
free(p);
p = NULL;   // sem isso: p aponta para memória liberada

// antes de usar qualquer ponteiro recebido:
if (p != NULL) {
    printf("%d\n", *p);
}
```

### Acesso a array — usar `<` não `<=`

```c
/* ERRADO — acessa arr[5] que não existe */
for (int i = 0; i <= n; i++)
    printf("%d\n", arr[i]);

/* CORRETO */
for (int i = 0; i < n; i++)
    printf("%d\n", arr[i]);
```

### Recursão — sempre validar entrada e ter caso base

```c
/* ERRADO — loop infinito se n <= 0 */
int fatorial(int n) {
    return n * fatorial(n - 1);
}

/* CORRETO */
int fatorial(int n) {
    if (n < 0) return -1;   // entrada inválida
    if (n == 0) return 1;   // caso base
    return n * fatorial(n - 1);
}
```

---

## Parte 3 — Buffer Overflow

### `strcpy` → `strncpy` + terminador manual, ou `snprintf`

```c
char dest[10];
const char *src = "uma string muito longa";

/* ERRADO */
strcpy(dest, src);    // escreve além de dest[10]!

/* CORRETO com strncpy */
strncpy(dest, src, sizeof(dest) - 1);
dest[sizeof(dest) - 1] = '\0';   // strncpy não garante terminador!

/* MELHOR com snprintf */
snprintf(dest, sizeof(dest), "%s", src);
```

### `gets` → nunca usar; `fgets` é o substituto

```c
/* NUNCA FAÇA — gets não tem limite de tamanho */
gets(buf);

/* CORRETO */
if (fgets(buf, sizeof(buf), stdin) != NULL) {
    buf[strcspn(buf, "\n")] = '\0';   // remove o newline
}
```

### `scanf` com limite de tamanho

```c
char buf[100];

/* ERRADO */
scanf("%s", buf);       // overflow se entrada > 99 chars

/* CORRETO */
scanf("%99s", buf);     // 99 = sizeof(buf) - 1
```

### `sprintf` → `snprintf`

```c
/* ERRADO */
sprintf(resultado, "[%d] %s", codigo, mensagem);

/* CORRETO */
int n = snprintf(resultado, sizeof(resultado), "[%d] %s", codigo, mensagem);
if (n >= (int)sizeof(resultado))
    printf("aviso: string truncada\n");
```

---

## Parte 4 — Padrões defensivos

### Inicializar sempre — nunca confiar em lixo

```c
int x = 0;
int arr[5] = {0};
int *p = calloc(n, sizeof(int));   // calloc zera a memória
```

### Retornar status de erro, não apenas o dado

```c
typedef enum { OK = 0, ERR_MEM, ERR_PARAM } Status;

Status copiar_string(char **dest, const char *src) {
    if (dest == NULL || src == NULL) return ERR_PARAM;
    *dest = malloc(strlen(src) + 1);
    if (*dest == NULL) return ERR_MEM;
    memcpy(*dest, src, strlen(src) + 1);
    return OK;
}

// uso:
char *copia = NULL;
if (copiar_string(&copia, "texto") != OK) {
    // trata erro
}
free(copia);
```

### Macro de alocação com verificação automática

```c
#define MALLOC_SEGURO(tipo, n) \
    ((tipo*)malloc_seguro(sizeof(tipo) * (n), __FILE__, __LINE__))

void *malloc_seguro(size_t tam, const char *arquivo, int linha) {
    void *p = malloc(tam);
    if (p == NULL) {
        fprintf(stderr, "FATAL: malloc(%zu) falhou em %s:%d\n",
                tam, arquivo, linha);
        exit(EXIT_FAILURE);
    }
    return p;
}

// uso:
int *arr = MALLOC_SEGURO(int, 100);   // aborta com mensagem clara se falhar
```

---

## Ferramentas para detectar problemas

| Ferramenta | O que detecta |
|---|---|
| `valgrind --leak-check=full` | leaks, use-after-free, leituras não inicializadas |
| `gcc -fsanitize=address` | buffer overflow, use-after-free (AddressSanitizer) |
| `gcc -fsanitize=undefined` | comportamento indefinido (UBSan) |
| `gcc -Wall -Wextra` | avisos do compilador (ative sempre) |

```bash
# Compilar com todas as proteções (desenvolvimento)
gcc -Wall -Wextra -fsanitize=address,undefined -g codigo_seguro.c -o prog

# Verificar leaks com valgrind
valgrind --leak-check=full ./prog
```

---

## Checklist rápido

```
[ ] Todo malloc/calloc tem um free correspondente?
[ ] Todo caminho de erro libera os recursos já alocados?
[ ] O ponteiro é NULL após o free?
[ ] O retorno de malloc é verificado antes de usar?
[ ] Loops de array usam < e não <=?
[ ] Toda string copiada usa snprintf/strncpy, não strcpy/gets?
[ ] Toda variável é inicializada antes de ser lida?
[ ] Toda recursão tem caso base e valida a entrada?
```

## Arquivo de exemplos

Todos os exemplos executáveis estão em [codigo_seguro.c](codigo_seguro.c).

```bash
gcc -Wall -Wextra -fsanitize=address -g codigo_seguro.c -o seguro && ./seguro
```
