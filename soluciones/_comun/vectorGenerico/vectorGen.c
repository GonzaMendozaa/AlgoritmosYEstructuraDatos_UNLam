/* ------------------------------------------------------------------------
 *  vectorGen.c     la posición i está en (char *)v->datos + i * v->tamElem:
 *                  sin conocer el tipo, se mueve todo de a bytes con memcpy/memmove.
 * ------------------------------------------------------------------------ */
#include <stdlib.h>
#include <string.h>
#include "vectorGen.h"

#define POS(V, I)   ((char *)(V)->datos + (I) * (V)->tamElem)

int crearVectorGen(tVectorGen *v, int capacidad, unsigned tamElem)
{
    v->cantElem = 0;
    v->capacidad = 0;
    v->tamElem = tamElem;
    v->datos = NULL;
    if(capacidad <= 0 || tamElem == 0 || (v->datos = malloc(capacidad * tamElem)) == NULL)
    {
        return FALSO;
    }
    v->capacidad = capacidad;
    return VERDADERO;
}

int vectorGenLleno(const tVectorGen *v)
{
    return v->cantElem == v->capacidad;
}

int vectorGenVacio(const tVectorGen *v)
{
    return v->cantElem == 0;
}

int insertarEnOrdenGen(tVectorGen *v, const void *elem, tComparar cmp)
{
    int i;

    if(vectorGenLleno(v))
    {
        return FALSO;
    }
    i = 0;
    while(i < v->cantElem && cmp(POS(v, i), elem) < 0)
    {
        i++;
    }
    memmove(POS(v, i + 1), POS(v, i), (v->cantElem - i) * v->tamElem);
    memcpy(POS(v, i), elem, v->tamElem);
    v->cantElem++;
    return VERDADERO;
}

int verElementoGen(const tVectorGen *v, int pos, void *elem)
{
    if(pos < 0 || pos >= v->cantElem)
    {
        return ERROR;
    }
    memcpy(elem, POS(v, pos), v->tamElem);
    return VERDADERO;
}

int eliminarElementoGen(tVectorGen *v, int pos, void *elem)
{
    if(pos < 0 || pos >= v->cantElem)
    {
        return ERROR;
    }
    memcpy(elem, POS(v, pos), v->tamElem);
    memmove(POS(v, pos), POS(v, pos + 1), (v->cantElem - pos - 1) * v->tamElem);
    v->cantElem--;
    return VERDADERO;
}

int cantidadElementosGen(const tVectorGen *v)
{
    return v->cantElem;
}

void recorrerVectorGen(const tVectorGen *v, void (*accion)(const void *))
{
    int i;

    for(i = 0; i < v->cantElem; i++)
    {
        accion(POS(v, i));
    }
}

void destruirVectorGen(tVectorGen *v)
{
    free(v->datos);
    v->datos = NULL;
    v->capacidad = 0;
    v->cantElem = 0;
}
