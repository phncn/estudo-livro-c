# Ponteiros em C

## 1. Conceito fundamental

Um ponteiro é uma variável que guarda um **endereço de memória**.

```
int x = 42;          x vive no end. 0xABC → [42]
int *p = &x;         p guarda 0xABC        → [0xABC]
```

| Operador | Significado |
|---|---|
| `&x` | endereço de `x` |
| `*p` | valor no endereço guardado em `p` |

```c
int x = 42;
int *p = &x;

printf("%d\n", *p);   // 42
*p = 100;
printf("%d\n", x);    // 100 — x foi alterado pelo ponteiro
```

---

## 2. Aritmética de ponteiros

Ao somar/subtrair de um ponteiro, o deslocamento é em **unidades do tipo**, não em bytes:

```c
int arr[] = {10, 20, 30};
int *p = arr;   // aponta para arr[0]

p + 1  →  endereço de arr[1]  (+4 bytes se int = 4)
p + 2  →  endereço de arr[2]  (+8 bytes)
```

`arr[i]` e `*(arr + i)` são **exatamente equivalentes**.

Subtrair dois ponteiros retorna a distância em **elementos**:

```c
int *ini = &arr[0], *fim = &arr[2];
fim - ini;  // → 2
```

Percorrendo um array com ponteiro:

```c
int *p = arr;
while (p <= &arr[4]) {
    printf("%d ", *p);
    p++;
}
```

---

## 3. Ponteiro de ponteiro (`**`)

Um `int **pp` guarda o endereço de um `int *p`:

```
x = 42   p = &x      pp = &p
 [42]  <───  [0xABC]  <───  [0xDEF]
  x            p               pp

*pp   →  valor de p  (endereço de x)
**pp  →  valor de x  (42)
```

```c
int   x  = 42;
int  *p  = &x;
int **pp = &p;

printf("%d\n", **pp);   // 42
**pp = 999;
printf("%d\n", x);      // 999
```

### Uso clássico: alterar o ponteiro dentro de uma função

Sem `**`, a função receberia uma cópia do ponteiro e não conseguiria mudar para onde ele aponta:

```c
void alocar_proximo(int **ptr, int *arr, int i) {
    *ptr = &arr[i];   // muda para onde o ponteiro externo aponta
}

int dados[] = {100, 200, 300};
int *cursor = &dados[0];

alocar_proximo(&cursor, dados, 2);
printf("%d\n", *cursor);  // 300
```

### Matrizes com `int **`

```c
int *matriz[] = {linha0, linha1, linha2};
int **m = matriz;

*(*(m + i) + j)   // equivale a m[i][j]
```

---

## Resumo visual

```
Tipo        Declaração    Acesso ao valor
────────    ──────────    ───────────────
int         int x         x
ponteiro    int *p        *p
pont. pont. int **pp      **pp
```

## Arquivo de exemplos

Todos os exemplos executáveis estão em [ponteiros.c](ponteiros.c).

```bash
gcc ponteiros.c -o ponteiros && ./ponteiros
```
