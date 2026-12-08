/* ------------------------------------------------------------------------
 *  main.c     Ejercicio 5.4 - de base 10 a base 2
 *             Lee enteros hasta fin de archivo.
 *  Condición de corte: n < 2 (un solo dígito binario).
 *  Antes de mostrar el dígito n % 2 se muestran, recursivamente, los de
 *  n / 2: así los dígitos salen en el orden correcto sin guardarlos.
 *  Condición de borde: negativos, que se muestran con signo.
 * ------------------------------------------------------------------------ */
#include <stdio.h>

void mostrarBinarioRec(unsigned long n);
void mostrarBinario(long n);

int main(void)
{
    long    n;

    while(scanf("%ld", &n) == 1)
    {
        printf("%ld = ", n);
        mostrarBinario(n);
        printf("\n");
    }
    return 0;
}

/* Envoltura: resuelve el signo */
void mostrarBinario(long n)
{
    if(n < 0)
    {
        printf("-");
        mostrarBinarioRec((unsigned long)-n);
    }
    else
    {
        mostrarBinarioRec((unsigned long)n);
    }
}

void mostrarBinarioRec(unsigned long n)
{
    if(n >= 2)
    {
        mostrarBinarioRec(n / 2);
    }
    printf("%lu", n % 2);
}
