# Estudo de C — Guia Prático

Conceitos avançados de C explicados com código real, exemplos comentados e arquivos prontos para compilar.

---

## Tópicos

<div class="grid cards" markdown>

-   :material-arrow-expand-all: **Ponteiros**

    ---

    Ponteiro de ponteiro, aritmética de ponteiros, acesso a arrays via ponteiro e uso em funções.

    [:octicons-arrow-right-24: README-ponteiros.md](README-ponteiros.md)

-   :material-memory: **Gerenciamento de Memória**

    ---

    `malloc`, `calloc`, `realloc`, `free`. Erros comuns: leak, use-after-free, double-free.

    [:octicons-arrow-right-24: README-memoria.md](README-memoria.md)

-   :material-layers-triple: **Stack vs Heap**

    ---

    Lifetime, escopo, tamanho, layout real na memória. Quando usar cada região.

    [:octicons-arrow-right-24: README-stack-heap.md](README-stack-heap.md)

-   :material-table: **Structs na Memória**

    ---

    Padding, alinhamento, `offsetof`, struct packed, bit fields e impacto em arrays.

    [:octicons-arrow-right-24: README-structs.md](README-structs.md)

-   :material-speedometer: **Performance Real**

    ---

    Cache miss, data locality, branch prediction, false sharing, loop unrolling, prefetch.

    [:octicons-arrow-right-24: README-performance.md](README-performance.md)

-   :material-shield-check: **Código Seguro**

    ---

    Evitar leaks, segfaults e buffer overflow. Padrões defensivos e ferramentas de análise.

    [:octicons-arrow-right-24: README-codigo-seguro.md](README-codigo-seguro.md)

-   :material-package-variant: **Criar Bibliotecas**

    ---

    Header guards, separação `.h`/`.c`, funções `static`, `.o`, `.a` e prefixos de API.

    [:octicons-arrow-right-24: README-libs.md](README-libs.md)

</div>

---

## Como usar os exemplos

Cada tópico tem um arquivo `.c` pronto para compilar:

=== "GCC"

    ```bash
    gcc ponteiros.c      -o ponteiros      && ./ponteiros
    gcc memoria.c        -o memoria        && ./memoria
    gcc stack_heap.c     -o stack_heap     && ./stack_heap
    gcc structs_memoria.c -o structs       && ./structs
    gcc performance.c    -o performance    && ./performance
    gcc codigo_seguro.c  -o seguro         && ./seguro
    gcc libs_main.c lib/strutils.c lib/vec.c -Ilib -o libs_main && ./libs_main
    ```

=== "Com sanitizers (recomendado)"

    ```bash
    gcc -Wall -Wextra -fsanitize=address,undefined -g arquivo.c -o prog && ./prog
    ```

=== "Com otimização"

    ```bash
    gcc -O2 performance.c -o performance && ./performance
    ```

---

## Pré-requisitos

!!! note "Compilador"
    É necessário ter o **GCC** (ou Clang) instalado.

    - **Linux/macOS:** `sudo apt install gcc` ou `brew install gcc`
    - **Windows:** [MinGW-w64](https://www.mingw-w64.org/) ou WSL

!!! tip "MkDocs"
    Para visualizar esta documentação localmente:

    ```bash
    pip install mkdocs-material
    mkdocs serve
    ```

    Acesse em `http://localhost:8000`.
