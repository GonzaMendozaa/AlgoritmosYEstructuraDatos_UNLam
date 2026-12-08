/* ------------------------------------------------------------------------
 *  vectorEstatico.c   crear y destruir sobre un arreglo fijo
 * ------------------------------------------------------------------------ */
#include "vector.h"

#ifndef VECTOR_DINAMICO

/* la capacidad no puede superar el arreglo reservado en tiempo de compilación */
int crearVector(tVector *v, int capacidad)
{
    v->cantElem = 0;
    if(capacidad <= 0 || capacidad > TAM_VECTOR)
    {
        v->capacidad = 0;
        return FALSO;
    }
    v->capacidad = capacidad;
    return VERDADERO;
}

/* no hay memoria que liberar: alcanza con dejarlo sin elementos */
void destruirVector(tVector *v)
{
    v->cantElem = 0;
}

#endif
