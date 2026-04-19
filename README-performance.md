# Performance Real em C

## Por que o código pode ser lento mesmo sendo "correto"

O processador moderno é **muito mais rápido que a memória RAM**. Para compensar, existe uma hierarquia de caches entre a CPU e a RAM:

```
Registrador  →  < 1 ns       (bytes)
Cache L1     →  ~1 ns        (32–64 KB)
Cache L2     →  ~4 ns        (256 KB – 1 MB)
Cache L3     →  ~10 ns       (8–32 MB)
RAM          →  ~100 ns      ← 100x mais lento que L1
SSD NVMe     →  ~100 µs
HDD          →  ~10 ms
```

A CPU lê memória em blocos de **64 bytes** chamados **cache lines**. Se o dado está no cache → **cache hit** (rápido). Se não está → **cache miss**, busca na RAM (lento).

**A chave de toda performance em C: acessar memória de forma sequencial e previsível.**

---

## 1. Cache miss vs cache hit — acesso a matrizes

Em C, arrays 2D são armazenados **linha por linha** (row-major). Percorrer por colunas pula N posições a cada acesso, causando cache miss em quase todo elemento.

```c
int mat[1024][1024];

/* Cache-FRIENDLY: sequencial na memória */
for (int i = 0; i < N; i++)
    for (int j = 0; j < N; j++)
        soma += mat[i][j];   // ← acessa mat[0][0], [0][1], [0][2]...

/* Cache-UNFRIENDLY: pula 1024 posições a cada acesso */
for (int j = 0; j < N; j++)
    for (int i = 0; i < N; i++)
        soma += mat[i][j];   // ← acessa mat[0][0], [1][0], [2][0]...
```

**Resultado típico:** versão column-major é 3–10x mais lenta.

```
row-major    (cache hit)  : tempo=  4 ms
column-major (cache miss) : tempo= 28 ms
```

---

## 2. Data locality — mantenha dados quentes juntos

Se uma hot loop acessa apenas alguns campos de uma struct grande, o restante da struct desperdiça espaço na cache line.

```c
/* Struct fria — 204 bytes por elemento */
typedef struct {
    int   id;            // ← quente
    float saldo;         // ← quente
    char  nome[64];      // frio, raramente lido
    char  endereco[128]; // frio, raramente lido
} PessoaFria;

/* Struct quente — 8 bytes por elemento */
typedef struct {
    int   id;
    float saldo;
} PessoaQuente;
```

Com 200.000 elementos, `PessoaFria` ocupa ~40 MB → não cabe no L3.  
`PessoaQuente` ocupa ~1.6 MB → cabe totalmente no L2/L3.

```
struct fria  (204 bytes): tempo= 18 ms
struct quente (8 bytes) : tempo=  2 ms
```

**Técnica: separe campos quentes (acessados no loop crítico) de campos frios (acessados raramente).**

---

## 3. Branch prediction

A CPU usa um **preditor de branch** para adivinhar qual caminho do `if` será tomado e executar instruções adiantado (pipeline). Com dados aleatórios, erra ~50% das vezes → pipeline flush → lento.

```c
/* Array aleatório — preditor erra ~50% */
for (int i = 0; i < N; i++)
    if (arr[i] >= 128) soma += arr[i];   // branch imprevisível

/* Array ordenado — preditor acerta quase sempre */
qsort(arr, N, sizeof(int), cmp);
for (int i = 0; i < N; i++)
    if (arr[i] >= 128) soma += arr[i];   // branch previsível
```

```
array aleatorio : tempo= 45 ms
array ordenado  : tempo= 18 ms
```

**Alternativa sem branch (branchless):**
```c
soma += arr[i] * (arr[i] >= 128);   // sem if, sem branch miss
```

---

## 4. False sharing (multi-thread)

Em programas multi-thread, se duas threads escrevem em variáveis **diferentes mas na mesma cache line**, cada escrita invalida a cache line da outra thread → contenção desnecessária.

```c
/* RUIM: contador_a e contador_b ficam na mesma cache line (64 bytes) */
struct {
    long contador_a;   // thread 1 escreve aqui
    long contador_b;   // thread 2 escreve aqui → invalida cache da thread 1!
} juntos;

/* BOM: cada contador em sua própria cache line */
struct {
    long contador_a;
    char pad[56];      // padding até 64 bytes
    long contador_b;
} separados;
```

---

## 5. Loop unrolling — reduz overhead do loop

Cada iteração de loop tem custo: comparação, incremento, branch. Processar múltiplos elementos por iteração reduz esse overhead.

```c
/* Loop normal — 1 operação por iteração */
for (long i = 0; i < N; i++)
    soma += i;

/* Unrolled — 4 operações por iteração */
for (long i = 0; i < N; i += 4) {
    soma += i;
    soma += i + 1;
    soma += i + 2;
    soma += i + 3;
}
```

> Com `-O2` ou `-O3`, o compilador faz loop unrolling automaticamente. É mais útil saber o conceito para entender o que o compilador já otimiza.

---

## 6. Prefetch manual

Dica ao hardware para carregar dados antes de precisar deles:

```c
#define PREFETCH(addr) __builtin_prefetch((addr), 0, 1)

for (int i = 0; i < n; i++) {
    PREFETCH(&arr[i + 16]);   // avisa: vou precisar daqui a 16 posições
    soma += arr[i];
}
```

Útil em loops com acesso não-sequencial (listas ligadas, grafos). Para arrays, o hardware já faz prefetch automático.

---

## Flags de compilação que mudam tudo

```bash
gcc -O0 programa.c   # sem otimização (debug)
gcc -O2 programa.c   # otimizações seguras (produção)
gcc -O3 programa.c   # otimizações agressivas (vetorização, unrolling)
gcc -march=native    # otimiza para a CPU atual (SIMD, AVX, etc.)
```

Diferença entre `-O0` e `-O3` pode ser **5–20x** para código numérico.

---

## Checklist de performance em C

| Técnica | O que fazer |
|---|---|
| **Cache locality** | acessar arrays sequencialmente, nunca por coluna |
| **Data locality** | separar campos quentes dos frios na struct |
| **Struct packing** | ordenar membros do maior para o menor |
| **Branch prediction** | ordenar dados antes de filtrar; usar branchless quando possível |
| **False sharing** | separar variáveis de threads diferentes em cache lines distintas |
| **Compilador** | usar `-O2`/`-O3`; confiar no compilador antes de otimizar manualmente |
| **Medir antes** | nunca otimizar sem medir — profiler primeiro (`gprof`, `perf`, `valgrind --tool=callgrind`) |

---

## Resumo mental

```
Sequencial  →  rápido   (cache line aproveitada ao máximo)
Aleatório   →  lento    (cache miss a cada acesso)

Struct pequena  →  mais elementos por cache line  →  rápido
Struct grande   →  poucos elementos por cache line →  lento

Branch previsível  →  pipeline pleno   →  rápido
Branch aleatório   →  pipeline flush   →  lento
```

## Arquivo de exemplos

Todos os exemplos executáveis estão em [performance.c](performance.c).

```bash
# Sem otimização — mostra o custo real de cada técnica
gcc -O0 -o perf performance.c && ./perf

# Com otimização — mostra o que o compilador faz por você
gcc -O2 -o perf performance.c && ./perf
```
