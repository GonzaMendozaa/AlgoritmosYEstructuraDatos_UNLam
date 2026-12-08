/* ------------------------------------------------------------------------
 *  main.c     Ejercicio 2.7 - suma de enteros de muchos dígitos con pilas
 *             Lee dos números (uno por línea) y muestra la suma.
 *             Compilar con pilaEstatica o pilaDinamica debe dar lo mismo.
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include "pila.h"
#include "suma.h"

int main(void)
{
    char    numero1[TAM_NUMERO];
    char    numero2[TAM_NUMERO];
    char    resultado[TAM_NUMERO + 1];
    int     estado;

    while(leerNumero(numero1, sizeof(numero1)) && leerNumero(numero2, sizeof(numero2)))
    {
        estado = sumarConPilas(numero1, numero2, resultado, sizeof(resultado));
        if(estado == SUMA_OK)
        {
            printf("%s\n+ %s\n= %s\n\n", numero1, numero2, resultado);
        }
        else
        {
            fprintf(stderr, "No se pudo sumar (codigo %d).\n", estado);
        }
    }
    return 0;
}
