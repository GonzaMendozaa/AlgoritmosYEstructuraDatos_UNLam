/* ------------------------------------------------------------------------
 *  main.c     Ejercicio 1.2 - estructura recursiva elegida: la LISTA
 *             Lee enteros hasta fin de archivo y prueba las primitivas.
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include "lista.h"

void mostrarEntero(const void *d);

int main(void)
{
    tLista  lista;
    int     num;

    crearLista(&lista);
    printf("Lista creada. listaVacia: %d, nodos: %u\n", listaVacia(&lista), contarNodos(&lista));
    while(scanf("%d", &num) == 1)
    {
        if(!ponerAlFinal(&lista, &num, sizeof(num)))
        {
            fprintf(stderr, "ERROR - sin memoria para el nodo.\n");
            vaciarLista(&lista);
            return 1;
        }
    }
    printf("Se cargaron %u nodos.\n", contarNodos(&lista));
    printf("En orden:  ");
    mostrarLista(&lista, mostrarEntero);
    printf("\nAl reves:  ");
    mostrarListaAlReves(&lista, mostrarEntero);
    printf("\n");
    if(sacarPrimeroLista(&lista, &num, sizeof(num)))
    {
        printf("sacarPrimeroLista: %d, quedan %u\n", num, contarNodos(&lista));
    }
    vaciarLista(&lista);
    printf("Despues de vaciarLista. listaVacia: %d, nodos: %u\n", listaVacia(&lista), contarNodos(&lista));
    return 0;
}

void mostrarEntero(const void *d)
{
    printf("%d ", *(const int *)d);
}
