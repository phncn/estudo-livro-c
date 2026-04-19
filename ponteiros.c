#include <stdio.h>

/* ============================================================
   PONTEIROS EM C
   ============================================================

   Um ponteiro é uma variável que armazena o ENDEREÇO DE MEMÓRIA
   de outra variável.

   Declaração:
     tipo *nome;

   Operadores fundamentais:
     &  →  "endereço de"  (obtém o endereço de uma variável)
     *  →  "valor em"     (acessa o valor no endereço apontado)
   ============================================================ */

/* ------------------------------------------------------------ */
void exemplo_basico()
{
    int x = 42;
    int *p = &x;   /* p aponta para x */

    printf("=== BASICO ===\n");
    printf("x           = %d\n",  x);   /* 42        */
    printf("&x (end.)   = %p\n",  &x);  /* ex: 0x...  */
    printf("p           = %p\n",  p);   /* mesmo end. */
    printf("*p (valor)  = %d\n",  *p);  /* 42        */

    *p = 100;  /* altera x indiretamente pelo ponteiro */
    printf("x apos *p=100: %d\n", x);   /* 100       */
}

/* ------------------------------------------------------------ */
/* Ponteiros permitem que funções alterem variáveis do chamador  */
void dobrar(int *n)
{
    *n = *n * 2;
}

void exemplo_funcao()
{
    int valor = 5;
    printf("\n=== PONTEIRO EM FUNCAO ===\n");
    printf("antes: %d\n", valor);   /* 5  */
    dobrar(&valor);
    printf("depois: %d\n", valor);  /* 10 */
}

/* ------------------------------------------------------------ */
/*
   ARITMÉTICA DE PONTEIROS
   -----------------------
   Somar ou subtrair inteiros de um ponteiro move-o em unidades
   do TAMANHO DO TIPO, não em bytes.

   Se int tem 4 bytes e p aponta para arr[0]:
     p + 1  →  endereço de arr[1]  (+4 bytes)
     p + 2  →  endereço de arr[2]  (+8 bytes)

   Operações válidas:
     ponteiro + inteiro  →  ponteiro
     ponteiro - inteiro  →  ponteiro
     ponteiro - ponteiro →  ptrdiff_t (distância em elementos)
     ponteiro++  / ponteiro--
     comparação entre ponteiros do mesmo array (< > == !=)
*/
void exemplo_aritmetica()
{
    int arr[] = {10, 20, 30, 40, 50};
    int *p = arr;   /* equivale a  p = &arr[0] */

    printf("\n=== ARITMETICA DE PONTEIROS ===\n");
    printf("sizeof(int) = %zu bytes\n", sizeof(int));

    /* Percorrendo com aritmética */
    for (int i = 0; i < 5; i++) {
        printf("p+%d → end %p | valor %d\n", i, p + i, *(p + i));
    }

    /* arr[i]  é exatamente igual a  *(arr + i) */
    printf("\narr[2] == *(arr+2) ? %s\n",
           arr[2] == *(arr + 2) ? "sim" : "nao");

    /* Subtração entre ponteiros devolve o número de elementos */
    int *inicio = &arr[0];
    int *fim    = &arr[4];
    printf("fim - inicio = %td elementos\n", fim - inicio); /* 4 */

    /* Incremento/decremento */
    p = arr;
    printf("\nPercurso com p++:\n");
    while (p <= &arr[4]) {
        printf("%d ", *p);
        p++;
    }
    printf("\n");
}

/* ------------------------------------------------------------ */
/*
   PONTEIRO DE PONTEIRO  (int **)
   --------------------------------
   Um ponteiro que armazena o endereço de OUTRO PONTEIRO.

   int x   = 42;
   int *p  = &x;    // p  aponta para x   
   int **pp = &p;   // pp aponta para p  

   *pp  →  valor de p   (endereço de x)
   **pp →  valor de x   (42)

   Usos comuns:
     • Passar ponteiros por referência para funções
     • Matrizes dinâmicas (array de ponteiros)
     • argv em main(int argc, char **argv)
*/
void exemplo_ponteiro_de_ponteiro()
{
    int  x   = 42;
    int  *p  = &x;
    int **pp = &p;

    printf("\n=== PONTEIRO DE PONTEIRO ===\n");
    printf("x          = %d\n",  x);
    printf("p          = %p  (end. de x)\n",  (void*)p);
    printf("pp         = %p  (end. de p)\n",  (void*)pp);
    printf("*pp        = %p  (val. de p = end. de x)\n", (void*)*pp);
    printf("**pp       = %d  (val. de x)\n",  **pp);

    /* Alterando x via ponteiro duplo */
    **pp = 999;
    printf("x apos **pp = 999: %d\n", x);
}

/* ------------------------------------------------------------ */
/* Uso clássico: função que precisa mudar o próprio ponteiro     */
void alocar_proximo(int **ptr, int *arr, int indice)
{
    *ptr = &arr[indice];  /* muda para onde o ponteiro externo aponta */
}

void exemplo_ponteiro_ponteiro_funcao()
{
    int dados[] = {100, 200, 300};
    int *cursor = &dados[0];

    printf("\n=== PONTEIRO DE PONTEIRO EM FUNCAO ===\n");
    printf("antes: cursor aponta para %d\n", *cursor);  /* 100 */
    alocar_proximo(&cursor, dados, 2);
    printf("depois: cursor aponta para %d\n", *cursor); /* 300 */
}

/* ------------------------------------------------------------ */
/*
   PONTEIRO DE PONTEIRO + ARITMÉTICA: matriz via array de ponteiros
*/
void exemplo_matriz()
{
    int linha0[] = {1, 2, 3};
    int linha1[] = {4, 5, 6};
    int linha2[] = {7, 8, 9};

    int *matriz[] = {linha0, linha1, linha2};  /* array de ponteiros */
    int **m = matriz;  /* ponteiro para o primeiro ponteiro */

    printf("\n=== MATRIZ COM PONTEIRO DE PONTEIRO ===\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            /* m[i][j]  ==  *(*(m+i)+j) */
            printf("%d ", *(*(m + i) + j));
        }
        printf("\n");
    }
}

/* ------------------------------------------------------------ */
int main()
{
    exemplo_basico();
    exemplo_funcao();
    exemplo_aritmetica();
    exemplo_ponteiro_de_ponteiro();
    exemplo_ponteiro_ponteiro_funcao();
    exemplo_matriz();
    return 0;
}
