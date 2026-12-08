/* ------------------------------------------------------------------------
 *  main.c     Ejercicio 5.5 - función de Ackermann
 *             Lee pares "m n" hasta fin de archivo.
 *  Condición de corte: m == 0 (devuelve n + 1).
 *  Condiciones de borde: m o n negativos no están definidos. La función
 *  crece tan rápido que con m >= 4 la pila de llamadas se desborda: se
 *  limitan los valores con MAX_M y MAX_N.
 * ------------------------------------------------------------------------ */
#include <stdio.h>

#define MAX_M   3
#define MAX_N   5

long ackermann(long m, long n);

int main(void)
{
    long    m,
            n;

    while(scanf("%ld %ld", &m, &n) == 2)
    {
        if(m < 0 || n < 0 || m > MAX_M || n > MAX_N)
        {
            printf("A(%ld, %ld): fuera de rango (m de 0 a %d, n de 0 a %d)\n", m, n, MAX_M, MAX_N);
            fprintf(stderr, "ERROR - argumentos fuera de rango.\n");
        }
        else
        {
            printf("A(%ld, %ld) = %ld\n", m, n, ackermann(m, n));
        }
    }
    return 0;
}

long ackermann(long m, long n)
{
    if(m == 0)
    {
        return n + 1;
    }
    if(n == 0)
    {
        return ackermann(m - 1, 1);
    }
    return ackermann(m - 1, ackermann(m, n - 1));
}
