/* ------------------------------------------------------------------------
 *  vectorDinamico.c   crear y destruir con memoria dinámica
 * ------------------------------------------------------------------------ */
#include <stdlib.h>
#include "vector.h"

#ifdef VECTOR_DINAMICO

int crearVector(tVector *v, int capacidad)
{
    v->cantElem = 0;
    v->capacidad = 0;
    v->datos = NULL;
    if(capacidad <= 0 || (v->datos = (int *)malloc(capacidad * sizeof(int))) == NULL)
    {
        return FALSO;
    }
    v->capacidad = capacidad;
    return VERDADERO;
}

/* hay que liberar lo reservado en crearVector */
void destruirVector(tVector *v)
{
    free(v->datos);
    v->datos = NULL;
    v->capacidad = 0;
    v->cantElem = 0;
}

#endif
