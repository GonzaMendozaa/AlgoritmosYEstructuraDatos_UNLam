/* ------------------------------------------------------------------------
 *  lista.c     TDA LISTA simplemente enlazada con asignación dinámica
 *  Casi todas trabajan con un tLista *p que avanza por los campos sig:
 *  así el mismo código sirve para el primero (la lista) y para el resto.
 * ------------------------------------------------------------------------ */
#include "lista.h"

static tNodo *crearNodo(const void *d, unsigned cantBytes);

void crearLista(tLista *p)
{
    *p = NULL;
}

int listaVacia(const tLista *p)
{
    return *p == NULL;
}

int listaLlena(const tLista *p, unsigned cantBytes)
{
    tNodo   *aux = (tNodo *)malloc(sizeof(tNodo));
    void    *info = malloc(cantBytes);

    free(aux);
    free(info);
    return aux == NULL || info == NULL;
}

int vaciarLista(tLista *p)
{
    tNodo   *aux;
    int      cant = 0;

    while(*p)
    {
        aux = *p;
        *p = aux->sig;
        free(aux->info);
        free(aux);
        cant++;
    }
    return cant;
}

static tNodo *crearNodo(const void *d, unsigned cantBytes)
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
    nue->sig = NULL;
    return nue;
}

int ponerAlComienzo(tLista *p, const void *d, unsigned cantBytes)
{
    tNodo   *nue;

    if((nue = crearNodo(d, cantBytes)) == NULL)
    {
        return 0;
    }
    nue->sig = *p;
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

int verPrimeroLista(const tLista *p, void *d, unsigned cantBytes)
{
    if(*p == NULL)
    {
        return 0;
    }
    memcpy(d, (*p)->info, minimo(cantBytes, (*p)->tamInfo));
    return 1;
}

int ponerAlFinal(tLista *p, const void *d, unsigned cantBytes)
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

int sacarUltimoLista(tLista *p, void *d, unsigned cantBytes)
{
    if(*p == NULL)
    {
        return 0;
    }
    while((*p)->sig)
    {
        p = &(*p)->sig;
    }
    memcpy(d, (*p)->info, minimo(cantBytes, (*p)->tamInfo));
    free((*p)->info);
    free(*p);
    *p = NULL;
    return 1;
}

int verUltimoLista(const tLista *p, void *d, unsigned cantBytes)
{
    if(*p == NULL)
    {
        return 0;
    }
    while((*p)->sig)
    {
        p = &(*p)->sig;
    }
    memcpy(d, (*p)->info, minimo(cantBytes, (*p)->tamInfo));
    return 1;
}

/* Avanza mientras el nodo sea menor. Si encuentra la clave: acumula (si hay
   función) y devuelve CLA_DUP; si no, engancha un nodo nuevo en ese lugar. */
int insertarEnOrden(tLista *p, const void *d, unsigned cantBytes, tCmp cmp, tAcumular acumular)
{
    tNodo   *nue;
    int      rc = 1;

    while(*p && (rc = cmp((*p)->info, d)) < 0)
    {
        p = &(*p)->sig;
    }
    if(*p && rc == 0)
    {
        if(acumular && !acumular(&(*p)->info, &(*p)->tamInfo, d, cantBytes))
        {
            return SIN_MEM;
        }
        return CLA_DUP;
    }
    if((nue = crearNodo(d, cantBytes)) == NULL)
    {
        return SIN_MEM;
    }
    nue->sig = *p;
    *p = nue;
    return TODO_BIEN;
}

/* Ordenamiento por selección moviendo NODOS (no la información): se busca el
   menor de lo que falta ordenar, se lo desengancha y se lo engancha al frente
   de la parte no ordenada. */
void ordenarLista(tLista *p, tCmp cmp)
{
    tLista  *menor;
    tLista  *q;
    tNodo   *aux;

    while(*p)
    {
        menor = p;
        q = &(*p)->sig;
        while(*q)
        {
            if(cmp((*q)->info, (*menor)->info) < 0)
            {
                menor = q;
            }
            q = &(*q)->sig;
        }
        if(menor != p)
        {
            aux = *menor;
            *menor = aux->sig;
            aux->sig = *p;
            *p = aux;
        }
        p = &(*p)->sig;
    }
}

/* mostrar(NULL) muestra el encabezado, como en el apunte. Devuelve la cantidad. */
int mostrarLista(const tLista *p, void (*mostrar)(const void *))
{
    int cant = 0;

    if(*p)
    {
        mostrar(NULL);
    }
    while(*p)
    {
        mostrar((*p)->info);
        p = &(*p)->sig;
        cant++;
    }
    return cant;
}

void recorrerLista(tLista *p, void (*accion)(void *, void *), void *params)
{
    while(*p)
    {
        accion((*p)->info, params);
        p = &(*p)->sig;
    }
}
