/* ------------------------------------------------------------------------
 *  circular.c     las dos estructuras comparten casi todo: lo único que
 *                 cambia es si el nuevo pasa a ser el último (cola) o no (pila).
 * ------------------------------------------------------------------------ */
#include "circular.h"

static int engancharDespuesDelUltimo(tNodo **p, const void *d, unsigned cantBytes, int esNuevoUltimo);
static int sacarPrimero(tNodo **p, void *d, unsigned cantBytes);
static int verPrimero(tNodo *const *p, void *d, unsigned cantBytes);
static int hayMemoria(unsigned cantBytes);
static void vaciar(tNodo **p);

static int engancharDespuesDelUltimo(tNodo **p, const void *d, unsigned cantBytes, int esNuevoUltimo)
{
    tNodo   *nue;

    if((nue = (tNodo *)malloc(sizeof(tNodo))) == NULL ||
       (nue->info = malloc(cantBytes)) == NULL)
    {
        free(nue);
        return 0;
    }
    memcpy(nue->info, d, cantBytes);
    nue->tamInfo = cantBytes;
    if(*p == NULL)
    {
        nue->sig = nue;         /* un solo nodo: es su propio siguiente */
        *p = nue;
    }
    else
    {
        nue->sig = (*p)->sig;   /* el nuevo apunta al que era primero */
        (*p)->sig = nue;        /* y el último al nuevo: el nuevo queda primero */
        if(esNuevoUltimo)
        {
            *p = nue;           /* en la cola, además, pasa a ser el último */
        }
    }
    return 1;
}

static int sacarPrimero(tNodo **p, void *d, unsigned cantBytes)
{
    tNodo   *pri;

    if(*p == NULL)
    {
        return 0;
    }
    pri = (*p)->sig;
    memcpy(d, pri->info, minimo(cantBytes, pri->tamInfo));
    if(pri == *p)
    {
        *p = NULL;              /* era el único */
    }
    else
    {
        (*p)->sig = pri->sig;
    }
    free(pri->info);
    free(pri);
    return 1;
}

static int verPrimero(tNodo *const *p, void *d, unsigned cantBytes)
{
    if(*p == NULL)
    {
        return 0;
    }
    memcpy(d, (*p)->sig->info, minimo(cantBytes, (*p)->sig->tamInfo));
    return 1;
}

static int hayMemoria(unsigned cantBytes)
{
    tNodo   *aux = (tNodo *)malloc(sizeof(tNodo));
    void    *info = malloc(cantBytes);

    free(aux);
    free(info);
    return aux != NULL && info != NULL;
}

static void vaciar(tNodo **p)
{
    tNodo   *aux;

    if(*p == NULL)
    {
        return;
    }
    aux = (*p)->sig;
    (*p)->sig = NULL;           /* se corta el círculo: queda una lista común */
    *p = aux;
    while(*p)
    {
        aux = *p;
        *p = aux->sig;
        free(aux->info);
        free(aux);
    }
}

/* ----------------------------- PILA ----------------------------- */
void crearPila(tPila *p)
{
    *p = NULL;
}

int pilaLlena(const tPila *p, unsigned cantBytes)
{
    return !hayMemoria(cantBytes);
}

int ponerEnPila(tPila *p, const void *d, unsigned cantBytes)
{
    return engancharDespuesDelUltimo(p, d, cantBytes, 0);
}

int verTope(const tPila *p, void *d, unsigned cantBytes)
{
    return verPrimero(p, d, cantBytes);
}

int pilaVacia(const tPila *p)
{
    return *p == NULL;
}

int sacarDePila(tPila *p, void *d, unsigned cantBytes)
{
    return sacarPrimero(p, d, cantBytes);
}

void vaciarPila(tPila *p)
{
    vaciar(p);
}

/* ----------------------------- COLA ----------------------------- */
void crearCola(tCola *p)
{
    *p = NULL;
}

int colaLlena(const tCola *p, unsigned cantBytes)
{
    return !hayMemoria(cantBytes);
}

int ponerEnCola(tCola *p, const void *d, unsigned cantBytes)
{
    return engancharDespuesDelUltimo(p, d, cantBytes, 1);
}

int verPrimeroCola(const tCola *p, void *d, unsigned cantBytes)
{
    return verPrimero(p, d, cantBytes);
}

int colaVacia(const tCola *p)
{
    return *p == NULL;
}

int sacarDeCola(tCola *p, void *d, unsigned cantBytes)
{
    return sacarPrimero(p, d, cantBytes);
}

void vaciarCola(tCola *p)
{
    vaciar(p);
}
