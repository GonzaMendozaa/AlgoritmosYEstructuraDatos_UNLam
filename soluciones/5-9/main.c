/* ------------------------------------------------------------------------
 *  main.c     Ejercicio 5.9 - insertar en una lista de forma recursiva
 *             Lee enteros hasta fin de archivo y los inserta en orden y sin
 *             duplicados. También pone al final, recursivamente, en otra lista.
 *  insertarEnOrdenRec - condición de corte: se llegó al final (*p == NULL),
 *  a un nodo mayor (se engancha ahí) o a uno igual (clave duplicada).
 *  ponerAlFinalRec - condición de corte: *p == NULL.
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lista.h"

tNodo *nuevoNodo(const void *d, unsigned cantBytes, tNodo *sig);
int insertarEnOrdenRec(tLista *p, const void *d, unsigned cantBytes, tCmp cmp);
int ponerAlFinalRec(tLista *p, const void *d, unsigned cantBytes);
int compararEnteros(const void *a, const void *b);
void mostrarEntero(const void *d);

int main(void)
{
    tLista  ordenada,
            alFinal;
    int     num,
            rc;

    crearLista(&ordenada);
    crearLista(&alFinal);
    while(scanf("%d", &num) == 1)
    {
        rc = insertarEnOrdenRec(&ordenada, &num, sizeof(num), compararEnteros);
        if(rc == SIN_MEM || !ponerAlFinalRec(&alFinal, &num, sizeof(num)))
        {
            fprintf(stderr, "ERROR - sin memoria.\n");
            vaciarLista(&ordenada);
            vaciarLista(&alFinal);
            return 1;
        }
        if(rc == CLA_DUP)
        {
            printf("%d ya estaba en la lista ordenada\n", num);
        }
    }
    printf("Al final:   ");
    mostrarLista(&alFinal, mostrarEntero);
    printf("\nEn orden:   ");
    mostrarLista(&ordenada, mostrarEntero);
    printf("\n");
    vaciarLista(&ordenada);
    vaciarLista(&alFinal);
    return 0;
}

tNodo *nuevoNodo(const void *d, unsigned cantBytes, tNodo *sig)
{
    tNodo   *nue;

    if((nue = (tNodo *)malloc(sizeof(tNodo))) == NULL ||
       (nue->info = malloc(cantBytes)) == NULL)
    {
        free(nue);
        return NULL;
    }
    memcpy(nue->info, d, cantBytes);
    nue->tamInfo = cantBytes;
    nue->sig = sig;
    return nue;
}

int insertarEnOrdenRec(tLista *p, const void *d, unsigned cantBytes, tCmp cmp)
{
    int     rc;

    if(*p == NULL || (rc = cmp((*p)->info, d)) > 0)
    {
        if((*p = nuevoNodo(d, cantBytes, *p)) == NULL)
        {
            return SIN_MEM;
        }
        return TODO_BIEN;
    }
    if(rc == 0)
    {
        return CLA_DUP;
    }
    return insertarEnOrdenRec(&(*p)->sig, d, cantBytes, cmp);
}

int ponerAlFinalRec(tLista *p, const void *d, unsigned cantBytes)
{
    if(*p)
    {
        return ponerAlFinalRec(&(*p)->sig, d, cantBytes);
    }
    return (*p = nuevoNodo(d, cantBytes, NULL)) != NULL;
}

int compararEnteros(const void *a, const void *b)
{
    return *(const int *)a - *(const int *)b;
}

void mostrarEntero(const void *d)
{
    if(d)
    {
        printf("%d ", *(const int *)d);
    }
}
