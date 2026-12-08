/* ------------------------------------------------------------------------
 *  main.c     Repaso 7 - prueba de las funciones recursivas
 *  Entrada: un entero (para el factorial) y después palabras.
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include "recursivas.h"

#define TAM_PALABRA 31

int main(void)
{
    int     n;
    char    palabra[TAM_PALABRA];

    while(scanf("%d", &n) == 1 && n != -99)
    {
        if(factorial(n) == ERROR_FACT)
        {
            printf("%d!: no existe para negativos\n", n);
        }
        else
        {
            printf("%d! = %lu\n", n, factorial(n));
        }
    }
    while(scanf("%30s", palabra) == 1)
    {
        printf("== %s ==\n", palabra);
        mostrarCaracteres(palabra);
        printf("\n");
        mostrarCaracteresInverso(palabra);
        printf("\n");
        mostrarSufijos(palabra);
        mostrarSufijosInverso(palabra);
        mostrarPrefijos(palabra);
        mostrarPrefijosInverso(palabra);
    }
    return 0;
}
