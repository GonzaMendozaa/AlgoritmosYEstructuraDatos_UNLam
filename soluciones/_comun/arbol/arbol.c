/* ------------------------------------------------------------------------
 *  arbol.c     TDA ÁRBOL BINARIO DE BÚSQUEDA
 *  Igual que en la lista, casi todo trabaja con un tArbolBinBusq *p que
 *  avanza por los campos izq y der: el mismo código sirve para la raíz y
 *  para cualquier subárbol.
 * ------------------------------------------------------------------------ */
#include "arbol.h"

#define MINIMO( X , Y )     ( ( X ) < ( Y ) ? ( X ) : ( Y ) )

static tNodoArbol *crearNodoArbol(const void *d, unsigned tam);
static void recorrerEnOrdenRec(const tArbolBinBusq *p, unsigned n, void *params, tAccionArbol accion);
static void recorrerEnOrdenInversoRec(const tArbolBinBusq *p, unsigned n, void *params, tAccionArbol accion);
static void recorrerPreOrdenRec(const tArbolBinBusq *p, unsigned n, void *params, tAccionArbol accion);
static void recorrerPosOrdenRec(const tArbolBinBusq *p, unsigned n, void *params, tAccionArbol accion);
static tNodoArbol **buscarNodoArbolBinBusq(const tArbolBinBusq *p, const void *d, tCmpArbol cmp);
static tNodoArbol **mayorNodoArbolBinBusq(const tArbolBinBusq *p);
static tNodoArbol **menorNodoArbolBinBusq(const tArbolBinBusq *p);
static int cargarDesdeDatosOrdenadosRec(tArbolBinBusq *p, void *ds, tLeerArbol leer, int li, int ls, void *params);
static unsigned leerDesdeArchivoBin(void **d, void *pf, unsigned pos, void *params);
static int esCompletoHastaNivelArbolBin(const tArbolBinBusq *p, int n);

void crearArbolBinBusq(tArbolBinBusq *p)
{
    *p = NULL;
}

static tNodoArbol *crearNodoArbol(const void *d, unsigned tam)
{
    tNodoArbol  *nue;

    if((nue = (tNodoArbol *)malloc(sizeof(tNodoArbol))) == NULL ||
       (nue->info = malloc(tam)) == NULL)
    {
        free(nue);
        return NULL;
    }
    memcpy(nue->info, d, tam);
    nue->tamInfo = tam;
    nue->izq = NULL;
    nue->der = NULL;
    return nue;
}

/* Versión iterativa: baja hasta un puntero NULL y engancha ahí el nodo nuevo */
int insertarArbolBinBusq(tArbolBinBusq *p, const void *d, unsigned tam, tCmpArbol cmp)
{
    int     rc;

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
    if((*p = crearNodoArbol(d, tam)) == NULL)
    {
        return SIN_MEM;
    }
    return TODO_BIEN;
}

/* Versión recursiva: la búsqueda del lugar se hace llamándose con izq o der */
int insertarRecArbolBinBusq(tArbolBinBusq *p, const void *d, unsigned tam, tCmpArbol cmp)
{
    int     rc;

    if(*p)
    {
        if((rc = cmp(d, (*p)->info)) < 0)
        {
            return insertarRecArbolBinBusq(&(*p)->izq, d, tam, cmp);
        }
        if(rc > 0)
        {
            return insertarRecArbolBinBusq(&(*p)->der, d, tam, cmp);
        }
        return CLA_DUP;
    }
    if((*p = crearNodoArbol(d, tam)) == NULL)
    {
        return SIN_MEM;
    }
    return TODO_BIEN;
}

/* Los recorridos le pasan a la acción el nivel del nodo (0 = raíz) */
static void recorrerEnOrdenRec(const tArbolBinBusq *p, unsigned n, void *params, tAccionArbol accion)
{
    if(!*p)
    {
        return;
    }
    recorrerEnOrdenRec(&(*p)->izq, n + 1, params, accion);
    accion((*p)->info, (*p)->tamInfo, n, params);
    recorrerEnOrdenRec(&(*p)->der, n + 1, params, accion);
}

void recorrerEnOrdenArbolBinBusq(const tArbolBinBusq *p, void *params, tAccionArbol accion)
{
    recorrerEnOrdenRec(p, 0, params, accion);
}

static void recorrerEnOrdenInversoRec(const tArbolBinBusq *p, unsigned n, void *params, tAccionArbol accion)
{
    if(!*p)
    {
        return;
    }
    recorrerEnOrdenInversoRec(&(*p)->der, n + 1, params, accion);
    accion((*p)->info, (*p)->tamInfo, n, params);
    recorrerEnOrdenInversoRec(&(*p)->izq, n + 1, params, accion);
}

void recorrerEnOrdenInversoArbolBinBusq(const tArbolBinBusq *p, void *params, tAccionArbol accion)
{
    recorrerEnOrdenInversoRec(p, 0, params, accion);
}

static void recorrerPreOrdenRec(const tArbolBinBusq *p, unsigned n, void *params, tAccionArbol accion)
{
    if(!*p)
    {
        return;
    }
    accion((*p)->info, (*p)->tamInfo, n, params);
    recorrerPreOrdenRec(&(*p)->izq, n + 1, params, accion);
    recorrerPreOrdenRec(&(*p)->der, n + 1, params, accion);
}

void recorrerPreOrdenArbolBinBusq(const tArbolBinBusq *p, void *params, tAccionArbol accion)
{
    recorrerPreOrdenRec(p, 0, params, accion);
}

static void recorrerPosOrdenRec(const tArbolBinBusq *p, unsigned n, void *params, tAccionArbol accion)
{
    if(!*p)
    {
        return;
    }
    recorrerPosOrdenRec(&(*p)->izq, n + 1, params, accion);
    recorrerPosOrdenRec(&(*p)->der, n + 1, params, accion);
    accion((*p)->info, (*p)->tamInfo, n, params);
}

void recorrerPosOrdenArbolBinBusq(const tArbolBinBusq *p, void *params, tAccionArbol accion)
{
    recorrerPosOrdenRec(p, 0, params, accion);
}

static tNodoArbol **buscarNodoArbolBinBusq(const tArbolBinBusq *p, const void *d, tCmpArbol cmp)
{
    int     rc;

    while(*p && (rc = cmp(d, (*p)->info)) != 0)
    {
        if(rc < 0)
        {
            p = &(*p)->izq;
        }
        else
        {
            p = &(*p)->der;
        }
    }
    if(!*p)
    {
        return NULL;
    }
    return (tNodoArbol **)p;
}

int buscarElemArbolBinBusq(const tArbolBinBusq *p, void *d, unsigned tam, tCmpArbol cmp)
{
    if((p = buscarNodoArbolBinBusq(p, d, cmp)) == NULL)
    {
        return 0;
    }
    memcpy(d, (*p)->info, MINIMO(tam, (*p)->tamInfo));
    return 1;
}

static tNodoArbol **mayorNodoArbolBinBusq(const tArbolBinBusq *p)
{
    if(!*p)
    {
        return NULL;
    }
    while((*p)->der)
    {
        p = &(*p)->der;
    }
    return (tNodoArbol **)p;
}

static tNodoArbol **menorNodoArbolBinBusq(const tArbolBinBusq *p)
{
    if(!*p)
    {
        return NULL;
    }
    while((*p)->izq)
    {
        p = &(*p)->izq;
    }
    return (tNodoArbol **)p;
}

/* El reemplazo sale de la rama más alta: el mayor de la izquierda o el menor
   de la derecha. Su información sube a la raíz y su nodo (que tiene a lo sumo
   un hijo) se desengancha y se libera. */
int eliminarRaizArbolBinBusq(tArbolBinBusq *p)
{
    tNodoArbol  **remp,
                 *elim;

    if(!*p)
    {
        return 0;
    }
    free((*p)->info);
    if(!(*p)->izq && !(*p)->der)
    {
        free(*p);
        *p = NULL;
        return 1;
    }
    remp = alturaArbolBin(&(*p)->izq) > alturaArbolBin(&(*p)->der) ?
           mayorNodoArbolBinBusq(&(*p)->izq) :
           menorNodoArbolBinBusq(&(*p)->der);
    elim = *remp;
    (*p)->info = elim->info;
    (*p)->tamInfo = elim->tamInfo;
    *remp = elim->izq ? elim->izq : elim->der;
    free(elim);
    return 1;
}

int eliminarElemArbolBinBusq(tArbolBinBusq *p, void *d, unsigned tam, tCmpArbol cmp)
{
    if((p = buscarNodoArbolBinBusq(p, d, cmp)) == NULL)
    {
        return 0;
    }
    memcpy(d, (*p)->info, MINIMO(tam, (*p)->tamInfo));
    return eliminarRaizArbolBinBusq(p);
}

/* En posorden: primero los hijos, después el padre. Devuelve cuántos liberó. */
int vaciarArbolBin(tArbolBinBusq *p)
{
    int     cant;

    if(!*p)
    {
        return 0;
    }
    cant = vaciarArbolBin(&(*p)->izq) + vaciarArbolBin(&(*p)->der) + 1;
    free((*p)->info);
    free(*p);
    *p = NULL;
    return cant;
}

/* El del medio es la raíz; los menores van a la izquierda y los mayores a la
   derecha, con la misma regla: queda lo más balanceado posible. */
static int cargarDesdeDatosOrdenadosRec(tArbolBinBusq *p, void *ds, tLeerArbol leer, int li, int ls, void *params)
{
    int     m = (li + ls) / 2,
            r;

    if(li > ls)
    {
        return TODO_BIEN;
    }
    *p = (tNodoArbol *)malloc(sizeof(tNodoArbol));
    if(!*p || ((*p)->tamInfo = leer(&(*p)->info, ds, m, params)) == 0)
    {
        free(*p);
        *p = NULL;
        return SIN_MEM;
    }
    (*p)->izq = NULL;
    (*p)->der = NULL;
    if((r = cargarDesdeDatosOrdenadosRec(&(*p)->izq, ds, leer, li, m - 1, params)) != TODO_BIEN)
    {
        return r;
    }
    return cargarDesdeDatosOrdenadosRec(&(*p)->der, ds, leer, m + 1, ls, params);
}

int cargarDesdeDatosOrdenadosArbolBinBusq(tArbolBinBusq *p, void *ds, unsigned cantReg,
                                          tLeerArbol leer, void *params)
{
    if(*p)
    {
        return SIN_INICIALIZAR;
    }
    if(!ds)
    {
        return ERROR_ARCH;
    }
    return cargarDesdeDatosOrdenadosRec(p, ds, leer, 0, (int)cantReg - 1, params);
}

static unsigned leerDesdeArchivoBin(void **d, void *pf, unsigned pos, void *params)
{
    unsigned    tam = *(unsigned *)params;

    if((*d = malloc(tam)) == NULL)
    {
        return 0;
    }
    fseek((FILE *)pf, (long)pos * tam, SEEK_SET);
    if(fread(*d, tam, 1, (FILE *)pf) != 1)
    {
        free(*d);
        return 0;
    }
    return tam;
}

int cargarArchivoBinOrdenadoAbiertoArbolBinBusq(tArbolBinBusq *p, FILE *pf, unsigned tamInfo)
{
    long    cantReg;

    if(*p)
    {
        return SIN_INICIALIZAR;
    }
    if(!pf)
    {
        return ERROR_ARCH;
    }
    fseek(pf, 0L, SEEK_END);
    cantReg = ftell(pf) / (long)tamInfo;
    return cargarDesdeDatosOrdenadosRec(p, pf, leerDesdeArchivoBin, 0, (int)cantReg - 1, &tamInfo);
}

unsigned alturaArbolBin(const tArbolBinBusq *p)
{
    unsigned    hi,
                hd;

    if(!*p)
    {
        return 0;
    }
    hi = alturaArbolBin(&(*p)->izq);
    hd = alturaArbolBin(&(*p)->der);
    return (hi > hd ? hi : hd) + 1;
}

unsigned cantNodosArbolBin(const tArbolBinBusq *p)
{
    if(!*p)
    {
        return 0;
    }
    return cantNodosArbolBin(&(*p)->izq) + cantNodosArbolBin(&(*p)->der) + 1;
}

int mayorElemArbolBinBusq(const tArbolBinBusq *p, void *d, unsigned tam)
{
    if((p = mayorNodoArbolBinBusq(p)) == NULL)
    {
        return 0;
    }
    memcpy(d, (*p)->info, MINIMO(tam, (*p)->tamInfo));
    return 1;
}

int menorElemArbolBinBusq(const tArbolBinBusq *p, void *d, unsigned tam)
{
    if((p = menorNodoArbolBinBusq(p)) == NULL)
    {
        return 0;
    }
    memcpy(d, (*p)->info, MINIMO(tam, (*p)->tamInfo));
    return 1;
}

/* ¿Hay nodo en todas las posiciones hasta el nivel n? */
static int esCompletoHastaNivelArbolBin(const tArbolBinBusq *p, int n)
{
    if(!*p)
    {
        return n < 0;
    }
    if(n == 0)
    {
        return 1;
    }
    return esCompletoHastaNivelArbolBin(&(*p)->izq, n - 1) &&
           esCompletoHastaNivelArbolBin(&(*p)->der, n - 1);
}

int esCompletoArbolBin(const tArbolBinBusq *p)
{
    return esCompletoHastaNivelArbolBin(p, (int)alturaArbolBin(p) - 1);
}

int esBalanceadoArbolBin(const tArbolBinBusq *p)
{
    return esCompletoHastaNivelArbolBin(p, (int)alturaArbolBin(p) - 2);
}

int esAVLArbolBin(const tArbolBinBusq *p)
{
    int     hi,
            hd;

    if(!*p)
    {
        return 1;
    }
    hi = (int)alturaArbolBin(&(*p)->izq);
    hd = (int)alturaArbolBin(&(*p)->der);
    if(abs(hi - hd) > 1)
    {
        return 0;
    }
    return esAVLArbolBin(&(*p)->izq) && esAVLArbolBin(&(*p)->der);
}
