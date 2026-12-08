/* ------------------------------------------------------------------------
 *  nodo.h     NODO genérico: la información, su tamaño y el enlace al siguiente
 *
 *        tNodo *n                 n->info (void *)
 *      +---------+          +-----------------------+
 *      |    *----+--------> | info | tamInfo | sig  |
 *      +---------+          +--+---+---------+--+---+
 *                              |                |
 *                              v                v
 *                       [ bytes del dato ]    otro nodo (o NULL)
 * ------------------------------------------------------------------------ */
#ifndef NODO_H_
#define NODO_H_

#include <stdlib.h>
#include <string.h>

#define minimo( X , Y )     ( ( X ) <= ( Y ) ? ( X ) : ( Y ) )

typedef struct sNodo
{
    void           *info;       /* puntero a una copia del dato (cualquier tipo) */
    unsigned        tamInfo;    /* cuántos bytes ocupa ese dato                 */
    struct sNodo   *sig;        /* dirección del próximo nodo                    */
} tNodo;

tNodo *crearNodo(const void *d, unsigned cantBytes);
void destruirNodo(tNodo *nodo, void *d, unsigned cantBytes);

#endif
