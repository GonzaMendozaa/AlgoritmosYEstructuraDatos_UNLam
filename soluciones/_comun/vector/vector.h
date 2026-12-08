/* ------------------------------------------------------------------------
 *  vector.h     TDA VECTOR de enteros ordenado
 *               Dos implementaciones con la MISMA interfaz:
 *                 - vectorEstatico.c  (arreglo de TAM_VECTOR elementos)
 *                 - vectorDinamico.c  (malloc de la capacidad pedida)
 *               Comentá la línea de VECTOR_DINAMICO para usar la estática:
 *               main.c y vector.c no cambian.
 * ------------------------------------------------------------------------ */
#ifndef VECTOR_H_
#define VECTOR_H_

#define VECTOR_DINAMICO

#define TAM_VECTOR  10
#define VERDADERO   1
#define FALSO       0
#define ERROR       -1

#ifdef VECTOR_DINAMICO
typedef struct
{
    int    *datos;
    int     capacidad;
    int     cantElem;
} tVector;
#else
typedef struct
{
    int     datos[TAM_VECTOR];
    int     capacidad;
    int     cantElem;
} tVector;
#endif

/* distintas según la implementación */
int crearVector(tVector *v, int capacidad);
void destruirVector(tVector *v);

/* iguales en las dos (vector.c) */
int vectorLleno(const tVector *v);
int vectorVacio(const tVector *v);
int insertarEnOrden(tVector *v, int elem);
int verElemento(const tVector *v, int pos, int *elem);
int eliminarElemento(tVector *v, int pos, int *elem);
int cantidadElementos(const tVector *v);

#endif
