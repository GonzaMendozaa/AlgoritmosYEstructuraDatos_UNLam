/* ------------------------------------------------------------------------
 *  main.c     Ejercicio 1.4 - una lista simplemente enlazada armada "a mano"
 *             con los nodos del 1.3, y tres formas de recorrerla.
 *
 *    lista
 *    +---+     +----+---+     +----+---+     +----+------+
 *    | *-+---> | 10 | *-+---> | 20 | *-+---> | 30 | NULL |
 *    +---+     +----+---+     +----+---+     +----+------+
 *
 *  Entrada: enteros hasta fin de archivo.
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include "nodo.h"

typedef tNodo *tLista;

int enlazarAlFinal(tLista *p, const void *d, unsigned cantBytes);
void recorrerConAuxiliar(const tLista *p);
void recorrerConDoblePuntero(const tLista *p);
void recorrerRecursivo(const tLista *p);
void liberarLista(tLista *p);

int main(void)
{
    tLista  lista = NULL;
    int     num;

    while(scanf("%d", &num) == 1)
    {
        if(!enlazarAlFinal(&lista, &num, sizeof(num)))
        {
            fprintf(stderr, "ERROR - sin memoria.\n");
            liberarLista(&lista);
            return 1;
        }
    }
    printf("1) puntero auxiliar:   ");
    recorrerConAuxiliar(&lista);
    printf("2) puntero a puntero:  ");
    recorrerConDoblePuntero(&lista);
    printf("3) recursivo:          ");
    recorrerRecursivo(&lista);
    printf("\n");
    liberarLista(&lista);
    printf("Lista liberada: %s\n", lista == NULL ? "lista == NULL" : "quedo algo");
    return 0;
}

/* p avanza por los campos 'sig' hasta encontrar el que vale NULL,
   y ahí (en ese mismo puntero) se engancha el nodo nuevo */
int enlazarAlFinal(tLista *p, const void *d, unsigned cantBytes)
{
    tNodo   *nue;

    while(*p)
    {
        p = &(*p)->sig;
    }
    if((nue = crearNodo(d, cantBytes)) == NULL)
    {
        return 0;
    }
    *p = nue;
    return 1;
}

void recorrerConAuxiliar(const tLista *p)
{
    const tNodo *act = *p;      /* copia de la dirección del primero */

    while(act != NULL)
    {
        printf("%d ", *(int *)act->info);
        act = act->sig;
    }
    printf("\n");
}

void recorrerConDoblePuntero(const tLista *p)
{
    while(*p)
    {
        printf("%d ", *(int *)(*p)->info);
        p = &(*p)->sig;         /* p pasa a apuntar al campo sig del nodo */
    }
    printf("\n");
}

void recorrerRecursivo(const tLista *p)
{
    if(*p == NULL)
    {
        return;
    }
    printf("%d ", *(int *)(*p)->info);
    recorrerRecursivo(&(*p)->sig);
}

void liberarLista(tLista *p)
{
    tNodo   *aux;

    while(*p)
    {
        aux = *p;
        *p = aux->sig;
        destruirNodo(aux, NULL, 0);
    }
}
