/* ------------------------------------------------------------------------
 *  main.c     Ejercicio 5.8 - mostrar una lista en orden inverso
 *             Lee enteros hasta fin de archivo, los pone al final y muestra
 *             la lista en los dos sentidos.
 *  Condición de corte: la lista (o lo que queda de ella) está vacía.
 *  Primero se llama con el resto de la lista y recién a la vuelta se
 *  muestra el nodo: el último en mostrarse es el primero.
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include "lista.h"

int mostrarAlRevesRec(const tLista *p, void (*mostrar)(const void *));
void mostrarEntero(const void *d);

int main(void)
{
    tLista  lista;
    int     num,
            cant;

    crearLista(&lista);
    while(scanf("%d", &num) == 1)
    {
        if(!ponerAlFinal(&lista, &num, sizeof(num)))
        {
            fprintf(stderr, "ERROR - sin memoria.\n");
            vaciarLista(&lista);
            return 1;
        }
    }
    printf("En orden: ");
    cant = mostrarLista(&lista, mostrarEntero);
    printf("\nAl reves: ");
    mostrarAlRevesRec(&lista, mostrarEntero);
    printf("\nNodos: %d\n", cant);
    vaciarLista(&lista);
    return 0;
}

/* Devuelve la cantidad de nodos mostrados */
int mostrarAlRevesRec(const tLista *p, void (*mostrar)(const void *))
{
    int     cant;

    if(*p == NULL)
    {
        return 0;
    }
    cant = mostrarAlRevesRec(&(*p)->sig, mostrar);
    mostrar((*p)->info);
    return cant + 1;
}

/* mostrarLista llama con NULL para el encabezado: acá no hay encabezado */
void mostrarEntero(const void *d)
{
    if(d)
    {
        printf("%d ", *(const int *)d);
    }
}
