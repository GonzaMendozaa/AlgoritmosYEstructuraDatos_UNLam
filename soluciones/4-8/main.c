/* ------------------------------------------------------------------------
 *  main.c     Ejercicio 4.8 - las siete primitivas de pila y de cola sobre
 *             lista circular. Los mismos datos entran en las dos.
 *  Entrada: enteros hasta el fin de la entrada.
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include "circular.h"

int main(void)
{
    tPila   pila;
    tCola   cola;
    int     num;
    int     cant = 0;
    int     i;

    crearPila(&pila);
    crearCola(&cola);
    printf("pilaVacia %d, colaVacia %d\n", pilaVacia(&pila), colaVacia(&cola));
    printf("Entran:");
    while(scanf("%d", &num) == 1 && !pilaLlena(&pila, sizeof(num)) && !colaLlena(&cola, sizeof(num)))
    {
        ponerEnPila(&pila, &num, sizeof(num));
        ponerEnCola(&cola, &num, sizeof(num));
        printf(" %d", num);
        cant++;
    }
    printf("\n");
    if(verTope(&pila, &num, sizeof(num)))
    {
        printf("verTope: %d\n", num);
    }
    if(verPrimeroCola(&cola, &num, sizeof(num)))
    {
        printf("verPrimeroCola: %d\n", num);
    }
    printf("Salen de la pila (la mitad):");
    for(i = 0; i < cant / 2 && sacarDePila(&pila, &num, sizeof(num)); i++)
    {
        printf(" %d", num);
    }
    printf("\nSalen de la cola (todos):");
    while(sacarDeCola(&cola, &num, sizeof(num)))
    {
        printf(" %d", num);
    }
    printf("\ncolaVacia %d, sacarDeCola con la cola vacia: %d\n", colaVacia(&cola), sacarDeCola(&cola, &num, sizeof(num)));
    vaciarPila(&pila);
    printf("Despues de vaciarPila: pilaVacia %d, verTope %d\n", pilaVacia(&pila), verTope(&pila, &num, sizeof(num)));
    ponerEnCola(&cola, &num, sizeof(num));
    vaciarCola(&cola);
    printf("Despues de vaciarCola: colaVacia %d\n", colaVacia(&cola));
    return 0;
}
