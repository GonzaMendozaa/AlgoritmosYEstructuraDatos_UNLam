/* ------------------------------------------------------------------------
 *  arbol.h     TDA ÁRBOL BINARIO DE BÚSQUEDA (biblioteca de la cátedra,
 *              arbol_bin_busq.h, con las buenas prácticas del curso).
 *  Cambios respecto del apunte: llaves siempre, sin la macro con typeof
 *  (no es C estándar) y un código distinto para cada resultado.
 * ------------------------------------------------------------------------ */
#ifndef ARBOL_H_
#define ARBOL_H_

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef SIN_MEM
#define SIN_MEM         0
#endif
#ifndef TODO_BIEN
#define TODO_BIEN       1
#endif
#ifndef CLA_DUP
#define CLA_DUP         2
#endif
#define SIN_INICIALIZAR 3
#define ERROR_ARCH      4

typedef struct sNodoArbol
{
    void               *info;
    unsigned            tamInfo;
    struct sNodoArbol  *izq,
                       *der;
} tNodoArbol;
typedef tNodoArbol *tArbolBinBusq;

typedef int (*tCmpArbol)(const void *, const void *);
/* accion(info, tamInfo, nivel, params) */
typedef void (*tAccionArbol)(void *, unsigned, unsigned, void *);
/* leer(&info, datos, posicion, params): reserva y copia; devuelve el tamaño o 0 */
typedef unsigned (*tLeerArbol)(void **, void *, unsigned, void *);

void crearArbolBinBusq(tArbolBinBusq *p);
int insertarArbolBinBusq(tArbolBinBusq *p, const void *d, unsigned tam, tCmpArbol cmp);
int insertarRecArbolBinBusq(tArbolBinBusq *p, const void *d, unsigned tam, tCmpArbol cmp);

void recorrerEnOrdenArbolBinBusq(const tArbolBinBusq *p, void *params, tAccionArbol accion);
void recorrerEnOrdenInversoArbolBinBusq(const tArbolBinBusq *p, void *params, tAccionArbol accion);
void recorrerPreOrdenArbolBinBusq(const tArbolBinBusq *p, void *params, tAccionArbol accion);
void recorrerPosOrdenArbolBinBusq(const tArbolBinBusq *p, void *params, tAccionArbol accion);

int buscarElemArbolBinBusq(const tArbolBinBusq *p, void *d, unsigned tam, tCmpArbol cmp);
int eliminarRaizArbolBinBusq(tArbolBinBusq *p);
int eliminarElemArbolBinBusq(tArbolBinBusq *p, void *d, unsigned tam, tCmpArbol cmp);
int vaciarArbolBin(tArbolBinBusq *p);

int cargarDesdeDatosOrdenadosArbolBinBusq(tArbolBinBusq *p, void *ds, unsigned cantReg,
                                          tLeerArbol leer, void *params);
int cargarArchivoBinOrdenadoAbiertoArbolBinBusq(tArbolBinBusq *p, FILE *pf, unsigned tamInfo);

unsigned alturaArbolBin(const tArbolBinBusq *p);
unsigned cantNodosArbolBin(const tArbolBinBusq *p);
int mayorElemArbolBinBusq(const tArbolBinBusq *p, void *d, unsigned tam);
int menorElemArbolBinBusq(const tArbolBinBusq *p, void *d, unsigned tam);
int esCompletoArbolBin(const tArbolBinBusq *p);
int esBalanceadoArbolBin(const tArbolBinBusq *p);
int esAVLArbolBin(const tArbolBinBusq *p);

#endif
