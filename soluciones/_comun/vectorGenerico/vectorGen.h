/* ------------------------------------------------------------------------
 *  vectorGen.h     TDA VECTOR GENÉRICO ordenado (memoria dinámica)
 *  Guarda elementos de cualquier tipo: hace falta su tamaño en bytes y una
 *  función de comparación para insertar en orden.
 * ------------------------------------------------------------------------ */
#ifndef VECTORGEN_H_
#define VECTORGEN_H_

#define VERDADERO   1
#define FALSO       0
#define ERROR       -1

typedef struct
{
    void       *datos;
    unsigned    tamElem;
    int         capacidad;
    int         cantElem;
} tVectorGen;

typedef int (*tComparar)(const void *, const void *);

int crearVectorGen(tVectorGen *v, int capacidad, unsigned tamElem);
int vectorGenLleno(const tVectorGen *v);
int vectorGenVacio(const tVectorGen *v);
int insertarEnOrdenGen(tVectorGen *v, const void *elem, tComparar cmp);
int verElementoGen(const tVectorGen *v, int pos, void *elem);
int eliminarElementoGen(tVectorGen *v, int pos, void *elem);
int cantidadElementosGen(const tVectorGen *v);
void recorrerVectorGen(const tVectorGen *v, void (*accion)(const void *));
void destruirVectorGen(tVectorGen *v);

#endif
