/* ------------------------------------------------------------------------
 *  vectorPersona.h   el TDA VECTOR del repaso 1, pero de tPersona
 *                    (ordenado por dni, memoria dinámica)
 * ------------------------------------------------------------------------ */
#ifndef VECTORPERSONA_H_
#define VECTORPERSONA_H_

#include "persona.h"

#define VERDADERO   1
#define FALSO       0
#define ERROR       -1

typedef struct
{
    tPersona   *datos;
    int         capacidad;
    int         cantElem;
} tVectorPersona;

int crearVectorPer(tVectorPersona *v, int capacidad);
int vectorPerLleno(const tVectorPersona *v);
int insertarEnOrdenPer(tVectorPersona *v, const tPersona *per);
int verElementoPer(const tVectorPersona *v, int pos, tPersona *per);
int cantidadElementosPer(const tVectorPersona *v);
void destruirVectorPer(tVectorPersona *v);

#endif
