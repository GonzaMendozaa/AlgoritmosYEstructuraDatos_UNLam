/* ------------------------------------------------------------------------
 *  lista.c     primitivas resueltas en forma RECURSIVA, siguiendo la
 *              definición del tipo: caso base lista vacía, si no, "el
 *              primero y el resto" (el resto es &(*p)->sig).
 * ------------------------------------------------------------------------ */
#include "lista.h"

void crearLista(tLista *p)
{
    *p = NULL;
}

int listaVacia(const tLista *p)
{
    return *p == NULL;
}

int ponerAlFinal(tLista *p, const void *d, unsigned cantBytes)
{
    tNodo   *nue;

    if(*p)
    {
        return ponerAlFinal(&(*p)->sig, d, cantBytes);
    }
    if((nue = (tNodo *)malloc(sizeof(tNodo))) == NULL ||
       (nue->info = malloc(cantBytes)) == NULL)
    {
        free(nue);
        return 0;
    }
    memcpy(nue->info, d, cantBytes);
    nue->tamInfo = cantBytes;
    nue->sig = NULL;
    *p = nue;
    return 1;
}

int sacarPrimeroLista(tLista *p, void *d, unsigned cantBytes)
{
    tNodo   *aux = *p;

    if(aux == NULL)
    {
        return 0;
    }
    *p = aux->sig;
    memcpy(d, aux->info, minimo(cantBytes, aux->tamInfo));
    free(aux->info);
    free(aux);
    return 1;
}

unsigned contarNodos(const tLista *p)
{
    if(*p == NULL)
    {
        return 0;
    }
    return 1 + contarNodos(&(*p)->sig);
}

void mostrarLista(const tLista *p, void (*mostrar)(const void *))
{
    if(*p == NULL)
    {
        return;
    }
    mostrar((*p)->info);
    mostrarLista(&(*p)->sig, mostrar);
}

/* la misma función con la llamada antes de mostrar: sale del último al primero */
void mostrarListaAlReves(const tLista *p, void (*mostrar)(const void *))
{
    if(*p == NULL)
    {
        return;
    }
    mostrarListaAlReves(&(*p)->sig, mostrar);
    mostrar((*p)->info);
}

void vaciarLista(tLista *p)
{
    if(*p == NULL)
    {
        return;
    }
    vaciarLista(&(*p)->sig);
    free((*p)->info);
    free(*p);
    *p = NULL;
}
