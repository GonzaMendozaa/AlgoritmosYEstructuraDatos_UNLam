/* ------------------------------------------------------------------------
 *  vector.c     primitivas comunes: v->datos[i] se escribe igual con un
 *               arreglo que con un puntero a memoria reservada.
 * ------------------------------------------------------------------------ */
#include "vector.h"

int vectorLleno(const tVector *v)
{
    return v->cantElem == v->capacidad;
}

int vectorVacio(const tVector *v)
{
    return v->cantElem == 0;
}

int insertarEnOrden(tVector *v, int elem)
{
    int i;
    int j;

    if(vectorLleno(v))
    {
        return FALSO;
    }
    i = 0;
    while(i < v->cantElem && v->datos[i] < elem)
    {
        i++;
    }
    for(j = v->cantElem; j > i; j--)
    {
        v->datos[j] = v->datos[j - 1];
    }
    v->datos[i] = elem;
    v->cantElem++;
    return VERDADERO;
}

int verElemento(const tVector *v, int pos, int *elem)
{
    if(pos < 0 || pos >= v->cantElem)
    {
        return ERROR;
    }
    *elem = v->datos[pos];
    return VERDADERO;
}

int eliminarElemento(tVector *v, int pos, int *elem)
{
    int i;

    if(pos < 0 || pos >= v->cantElem)
    {
        return ERROR;
    }
    *elem = v->datos[pos];
    for(i = pos; i < v->cantElem - 1; i++)
    {
        v->datos[i] = v->datos[i + 1];
    }
    v->cantElem--;
    return VERDADERO;
}

int cantidadElementos(const tVector *v)
{
    return v->cantElem;
}
