# Stack vs Heap em C — de verdade

## A tabela que importa

| | Stack | Heap |
|---|---|---|
| Alocação | automática | `malloc` / `calloc` |
| Liberação | automática (fim do escopo) | manual (`free`) |
| Tamanho | fixo (~1–8 MB) | RAM disponível |
| Velocidade | muito rápida | mais lenta |
| Uso típico | variáveis locais, parâmetros | dados dinâmicos ou que sobrevivem à função |

---

## 1. Lifetime — o erro mais comum

A **stack** é destruída quando a função retorna. O **heap** sobrevive até você chamar `free`.

```c
/* ERRADO — retorna endereço de variável local */
int* errado() {
    int x = 42;
    return &x;   // x some ao retornar → ponteiro inválido!
}

/* CORRETO — heap sobrevive ao retorno */
int* correto() {
    int *x = malloc(sizeof(int));
    *x = 42;
    return x;    // chamador deve chamar free() depois
}
```

---

## 2. Escopo

```c
{
    int local = 10;           // stack: destruído ao sair do bloco
    int *heap = malloc(sizeof(int));
    *heap = 10;               // heap: continua existindo!

    free(heap);               // libere ANTES de sair, ou guarde o ponteiro
}
/* local não existe mais */
/* heap continua existindo se não tiver feito free → memory leak */
```

---

## 3. Tamanho — stack tem limite rígido

```c
int gigante[10000000];                    // stack overflow!

int *grande = malloc(1000000 * sizeof(int));  // OK — heap aguenta
free(grande);
```

Stack overflow acontece em recursão infinita: cada chamada empilha um novo frame até estourar o limite.

---

## 4. Tamanho dinâmico — só o heap permite de forma segura

```c
int n = lerDoUsuario();

// Stack: VLA (C99) é possível mas perigoso para valores grandes
int arr_stack[n];   // risco de stack overflow se n for grande

// Heap: seguro para qualquer tamanho (verifique NULL)
int *arr_heap = malloc(n * sizeof(int));
if (arr_heap == NULL) { /* tratar erro */ }
free(arr_heap);
```

---

## 5. Onde cada variável realmente vive

```c
int global = 1;      // DATA  — seção do executável, persiste o programa todo
int nao_init;        // BSS   — zerado pelo SO na inicialização

void func() {
    int local  = 2;          // STACK — endereços altos, cresce ↓
    static int s = 3;        // DATA  — persiste entre chamadas da função
    int *p = malloc(4);      // HEAP  — endereços médios, cresce ↑
    free(p);
}
```

Layout típico na memória (x86-64):

```
Endereços altos  ┌───────────┐
                 │   STACK   │  ↓ cresce para baixo
                 ├───────────┤
                 │   (gap)   │
                 ├───────────┤
                 │   HEAP    │  ↑ cresce para cima
                 ├───────────┤
                 │ DATA/BSS  │  globais e estáticas
                 ├───────────┤
                 │   TEXT    │  código do programa
Endereços baixos └───────────┘
```

---

## 6. Padrão muito comum em C

Struct leve na **stack**, dados pesados no **heap**:

```c
typedef struct {
    char *dados;
    int   tamanho;
} Buffer;

Buffer criar_buffer(int n) {
    Buffer b;
    b.tamanho = n;
    b.dados   = malloc(n);   // heap: tamanho dinâmico
    return b;                // struct copiada na stack do chamador
}

void liberar_buffer(Buffer *b) {
    free(b->dados);
    b->dados   = NULL;
    b->tamanho = 0;
}
```

A struct em si é barata (stack). O buffer de dados fica no heap e sobrevive ao escopo.

---

## 7. Guia rápido: quando usar cada um

**Use a stack quando:**
- O tamanho é conhecido em tempo de compilação
- Os dados só precisam existir dentro da função/bloco
- São pequenos (variáveis, structs simples)

**Use o heap quando:**
- O tamanho é definido em tempo de execução
- Os dados precisam sobreviver ao retorno da função
- São grandes (arrays, buffers, grafos, listas)

---

## Resumo visual

```
Stack                          Heap
─────────────────────────────  ──────────────────────────────
int x = 5;                     int *p = malloc(sizeof(int));
automatico                     manual
rapido                         mais lento
tamanho fixo                   tamanho dinamico
morre com o escopo             vive ate free()
```

## Arquivo de exemplos

Todos os exemplos executáveis estão em [stack_heap.c](stack_heap.c).

```bash
gcc stack_heap.c -o stack_heap && ./stack_heap
```
