/* ------------------------------------------------------------------------
 *  arbol.h     ÁRBOL BINARIO DE BÚSQUEDA armado con nodos de DOS enlaces
 *
 *                   +------+------+------+
 *                   | izq  | info | der  |
 *                   +--+---+------+---+--+
 *                      |              |
 *              menores v              v mayores
 *
 *  El nodo del 1.3 (un solo 'sig') no alcanza: cada nodo del árbol
 *  necesita un enlace al subárbol izquierdo y otro al derecho.
 * ------------------------------------------------------------------------ */
#ifndef ARBOL_H_
#define ARBOL_H_

#include <stdlib.h>
#include <string.h>

#define TODO_BIEN   0
#define CLA_DUP     1
#define SIN_MEM     2

typedef struct sNodoArbol
{
    void               *info;
    unsigned            tamInfo;
    struct sNodoArbol  *izq;
    struct sNodoArbol  *der;
} tNodoArbol;
typedef tNodoArbol *tArbolBinBusq;

void crearArbolBinBusq(tArbolBinBusq *p);
int insertarArbolBinBusq(tArbolBinBusq *p, const void *d, unsigned tam,
                         int (*cmp)(const void *, const void *));
void recorrerEnOrdenArbolBinBusq(const tArbolBinBusq *p, unsigned n,
                                 void (*accion)(void *, unsigned, unsigned));
void recorrerPreOrdenArbolBinBusq(const tArbolBinBusq *p, unsigned n,
                                  void (*accion)(void *, unsigned, unsigned));
void recorrerPosOrdenArbolBinBusq(const tArbolBinBusq *p, unsigned n,
                                  void (*accion)(void *, unsigned, unsigned));
void recorrerEnOrdenInversoArbolBinBusq(const tArbolBinBusq *p, unsigned n,
                                        void (*accion)(void *, unsigned, unsigned));
void vaciarArbolBinBusq(tArbolBinBusq *p);

#endif
