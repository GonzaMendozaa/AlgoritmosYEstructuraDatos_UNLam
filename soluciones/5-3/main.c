/* ------------------------------------------------------------------------
 *  main.c     Ejercicio 5.3 - término i de la serie de Fibonacci
 *             Lee valores de i hasta fin de archivo.
 *  Condición de corte: i == 1 o i == 2 (valen 1).
 *  Condiciones de borde: i < 1 no es un término de la serie; i muy grande
 *  hace explotar la cantidad de llamadas (se limita a MAX_TERMINO).
 *  Además cuenta las llamadas, para ver por qué esta recursión es costosa.
 * ------------------------------------------------------------------------ */
#include <stdio.h>

#define MAX_TERMINO     30

long fibo(int i, long *llamadas);

int main(void)
{
    int     i;
    long    llamadas,
            res;

    while(scanf("%d", &i) == 1)
    {
        if(i < 1 || i > MAX_TERMINO)
        {
            printf("fibo(%d): fuera de rango (1 a %d)\n", i, MAX_TERMINO);
            fprintf(stderr, "ERROR - termino fuera de rango.\n");
        }
        else
        {
            llamadas = 0;
            res = fibo(i, &llamadas);
            printf("fibo(%d) = %ld  (%ld llamadas)\n", i, res, llamadas);
        }
    }
    return 0;
}

long fibo(int i, long *llamadas)
{
    (*llamadas)++;
    if(i <= 2)
    {
        return 1;
    }
    return fibo(i - 1, llamadas) + fibo(i - 2, llamadas);
}
