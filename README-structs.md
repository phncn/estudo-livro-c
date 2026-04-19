# Como Structs Ocupam Memória em C

## As 3 regras do compilador

1. **Alinhamento**: cada membro começa em um endereço múltiplo do seu próprio tamanho
2. **Padding**: o compilador insere bytes vazios para satisfazer o alinhamento
3. **Tamanho final**: o `sizeof` da struct é múltiplo do maior alinhamento interno

---

## Alinhamento típico (x86-64)

| Tipo | Tamanho | Alinha em |
|---|---|---|
| `char` | 1 byte | 1 |
| `short` | 2 bytes | 2 |
| `int` | 4 bytes | 4 |
| `float` | 4 bytes | 4 |
| `double` | 8 bytes | 8 |
| ponteiro | 8 bytes | 8 |

---

## Padding na prática

### Struct com ordem ruim — 12 bytes

```c
struct Ruim {
    char a;   // 1 byte  @ offset 0
              // 3 bytes de padding
    int  b;   // 4 bytes @ offset 4
    char c;   // 1 byte  @ offset 8
              // 3 bytes de padding ao final
};            // total: 12 bytes
```

```
[a][___][___][___][b  b  b  b][c][___][___][___]
 0   1    2    3   4  5  6  7  8   9   10   11
```

### Mesmos membros, ordem diferente — 8 bytes

```c
struct Boa {
    int  b;   // 4 bytes @ offset 0
    char a;   // 1 byte  @ offset 4
    char c;   // 1 byte  @ offset 5
              // 2 bytes de padding ao final
};            // total: 8 bytes
```

```
[b  b  b  b][a][c][___][___]
 0  1  2  3  4  5   6    7
```

> **Regra prática:** ordene os membros do maior para o menor para minimizar padding.

---

## Struct sem padding

Quando todos os membros têm o mesmo alinhamento, não há desperdício:

```c
struct SemPadding {
    int x;   // offset 0
    int y;   // offset 4
    int z;   // offset 8
};           // total: 12 bytes — exato
```

---

## `double` exige alinhamento de 8

```c
struct ComDouble {
    char   a;   // 1 byte  @ offset 0
                // 7 bytes de padding
    double d;   // 8 bytes @ offset 8
    int    b;   // 4 bytes @ offset 16
                // 4 bytes de padding ao final
};              // total: 24 bytes
```

---

## `offsetof` — descobre onde cada membro começa

```c
#include <stddef.h>

printf("%zu\n", offsetof(struct Boa, b));   // 0
printf("%zu\n", offsetof(struct Boa, a));   // 4
printf("%zu\n", offsetof(struct Boa, c));   // 5
```

---

## Struct empacotada — remove o padding

```c
struct __attribute__((packed)) Empacotada {
    char a;   // offset 0
    int  b;   // offset 1  ← desalinhado!
    char c;   // offset 5
};            // total: 6 bytes
```

**Cuidado:** acessos desalinhados são mais lentos e podem causar comportamento indefinido em algumas arquiteturas (ARM, por exemplo). Use apenas quando necessário (ex: protocolos de rede, formatos de arquivo binários).

---

## Struct aninhada

O alinhamento da struct interna é o do seu maior membro:

```c
struct Ponto { int x; int y; };   // tamanho 8, alinhamento 4

struct Retangulo {
    struct Ponto origem;   // 8 bytes @ offset 0
    struct Ponto fim;      // 8 bytes @ offset 8
    int          cor;      // 4 bytes @ offset 16
                           // 4 bytes de padding ao final
};                         // total: 24 bytes
```

---

## Bit fields — controle em nível de bits

```c
struct Flags {
    unsigned int ativo     : 1;   // 1 bit
    unsigned int modo      : 2;   // 2 bits
    unsigned int prioridade: 4;   // 4 bits
    unsigned int reservado : 1;   // 1 bit
};                                // empacotado dentro de 1 int (4 bytes)

struct Flags f = {0};
f.ativo      = 1;
f.modo       = 2;
f.prioridade = 5;
```

Úteis para registradores de hardware e flags compactos.

---

## Array de structs — padding se multiplica

O padding final da struct existe para que **cada elemento do array** fique alinhado:

```c
struct Ruim arr[3];
// arr[0] ocupa bytes 0–11  (12 bytes incluindo padding)
// arr[1] ocupa bytes 12–23
// arr[2] ocupa bytes 24–35
sizeof(arr) == 36   // não 18!
```

---

## Inspecionando byte a byte

```c
struct Boa s;
s.b = 0x01020304;
s.a = 'A';   // 0x41
s.c = 'Z';   // 0x5A

unsigned char *bytes = (unsigned char*)&s;
for (size_t i = 0; i < sizeof(s); i++)
    printf("[%zu] = 0x%02X\n", i, bytes[i]);

// [0]=0x04 [1]=0x03 [2]=0x02 [3]=0x01  ← int em little-endian
// [4]=0x41  ← 'A'
// [5]=0x5A  ← 'Z'
// [6]=0x00  ← padding
// [7]=0x00  ← padding
```

---

## Resumo: como minimizar o tamanho da struct

**Antes (12 bytes):**
```c
struct { char a; int b; char c; };
```

**Depois (8 bytes) — maior para menor:**
```c
struct { int b; char a; char c; };
```

Ordem recomendada dos membros:
1. `double` / ponteiros (8 bytes)
2. `int` / `float` (4 bytes)
3. `short` (2 bytes)
4. `char` (1 byte)

---

## Arquivo de exemplos

Todos os exemplos executáveis estão em [structs_memoria.c](structs_memoria.c).

```bash
gcc structs_memoria.c -o structs_memoria && ./structs_memoria
```
