/* ------------------------------------------------------------------------
 *  vectorPersona.c   cambia el tipo del elemento y la comparación:
 *                    '<' no sirve con estructuras, se usa compararPorDni.
 * ------------------------------------------------------------------------ */
#include <stdlib.h>
#include "vectorPersona.h"

int crearVectorPer(tVectorPersona *v, int capacidad)
{
    v->cantElem = 0;
    v->capacidad = 0;
    v->datos = NULL;
    if(capacidad <= 0 || (v->datos = (tPersona *)malloc(capacidad * sizeof(tPersona))) == NULL)
    {
        return FALSO;
    }
    v->capacidad = capacidad;
    return VERDADERO;
}

int vectorPerLleno(const tVectorPersona *v)
{
    return v->cantElem == v->capacidad;
}

int insertarEnOrdenPer(tVectorPersona *v, const tPersona *per)
{
    int i;
    int j;

    if(vectorPerLleno(v))
    {
        return FALSO;
    }
    i = 0;
    while(i < v->cantElem && compararPorDni(&v->datos[i], per) < 0)
    {
        i++;
    }
    for(j = v->cantElem; j > i; j--)
    {
        v->datos[j] = v->datos[j - 1];      /* asignar structs copia todos sus campos */
    }
    v->datos[i] = *per;
    v->cantElem++;
    return VERDADERO;
}

int verElementoPer(const tVectorPersona *v, int pos, tPersona *per)
{
    if(pos < 0 || pos >= v->cantElem)
    {
        return ERROR;
    }
    *per = v->datos[pos];
    return VERDADERO;
}

int cantidadElementosPer(const tVectorPersona *v)
{
    return v->cantElem;
}

void destruirVectorPer(tVectorPersona *v)
{
    free(v->datos);
    v->datos = NULL;
    v->capacidad = 0;
    v->cantElem = 0;
}
