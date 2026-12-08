/* ------------------------------------------------------------------------
 *  arbol.c     crear, enlazar y recorrer los nodos del árbol
 * ------------------------------------------------------------------------ */
#include "arbol.h"

void crearArbolBinBusq(tArbolBinBusq *p)
{
    *p = NULL;
}

/* baja comparando hasta encontrar el puntero NULL donde va el nodo nuevo */
int insertarArbolBinBusq(tArbolBinBusq *p, const void *d, unsigned tam,
                         int (*cmp)(const void *, const void *))
{
    tNodoArbol  *nue;
    int          rc;

    while(*p)
    {
        if((rc = cmp(d, (*p)->info)) < 0)
        {
            p = &(*p)->izq;
        }
        else if(rc > 0)
        {
            p = &(*p)->der;
        }
        else
        {
            return CLA_DUP;
        }
    }
    if((nue = (tNodoArbol *)malloc(sizeof(tNodoArbol))) == NULL ||
       (nue->info = malloc(tam)) == NULL)
    {
        free(nue);
        return SIN_MEM;
    }
    memcpy(nue->info, d, tam);
    nue->tamInfo = tam;
    nue->izq = NULL;
    nue->der = NULL;
    *p = nue;
    return TODO_BIEN;
}

/* n es el nivel del nodo (la raíz está en el nivel 0) */
void recorrerEnOrdenArbolBinBusq(const tArbolBinBusq *p, unsigned n,
                                 void (*accion)(void *, unsigned, unsigned))
{
    if(*p == NULL)
    {
        return;
    }
    recorrerEnOrdenArbolBinBusq(&(*p)->izq, n + 1, accion);
    accion((*p)->info, (*p)->tamInfo, n);
    recorrerEnOrdenArbolBinBusq(&(*p)->der, n + 1, accion);
}

void recorrerPreOrdenArbolBinBusq(const tArbolBinBusq *p, unsigned n,
                                  void (*accion)(void *, unsigned, unsigned))
{
    if(*p == NULL)
    {
        return;
    }
    accion((*p)->info, (*p)->tamInfo, n);
    recorrerPreOrdenArbolBinBusq(&(*p)->izq, n + 1, accion);
    recorrerPreOrdenArbolBinBusq(&(*p)->der, n + 1, accion);
}

void recorrerPosOrdenArbolBinBusq(const tArbolBinBusq *p, unsigned n,
                                  void (*accion)(void *, unsigned, unsigned))
{
    if(*p == NULL)
    {
        return;
    }
    recorrerPosOrdenArbolBinBusq(&(*p)->izq, n + 1, accion);
    recorrerPosOrdenArbolBinBusq(&(*p)->der, n + 1, accion);
    accion((*p)->info, (*p)->tamInfo, n);
}

void recorrerEnOrdenInversoArbolBinBusq(const tArbolBinBusq *p, unsigned n,
                                        void (*accion)(void *, unsigned, unsigned))
{
    if(*p == NULL)
    {
        return;
    }
    recorrerEnOrdenInversoArbolBinBusq(&(*p)->der, n + 1, accion);
    accion((*p)->info, (*p)->tamInfo, n);
    recorrerEnOrdenInversoArbolBinBusq(&(*p)->izq, n + 1, accion);
}

/* pos orden: primero se liberan los hijos, después el padre */
void vaciarArbolBinBusq(tArbolBinBusq *p)
{
    if(*p == NULL)
    {
        return;
    }
    vaciarArbolBinBusq(&(*p)->izq);
    vaciarArbolBinBusq(&(*p)->der);
    free((*p)->info);
    free(*p);
    *p = NULL;
}
