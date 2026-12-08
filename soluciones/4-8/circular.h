/* ------------------------------------------------------------------------
 *  circular.h     PILA y COLA sobre una lista circular dinámica
 *  En las dos, el puntero apunta al ÚLTIMO nodo del círculo y el siguiente
 *  del último, (*p)->sig, es el primero. Un solo puntero alcanza para llegar
 *  a los dos extremos.
 *    pila: se pone y se saca del primero    ((*p)->sig es el tope)
 *    cola: se pone después del último (y pasa a ser el último) y se saca del primero
 * ------------------------------------------------------------------------ */
#ifndef CIRCULAR_H_
#define CIRCULAR_H_

#include <stdlib.h>
#include <string.h>

#define minimo( X , Y )     ( ( X ) <= ( Y ) ? ( X ) : ( Y ) )

typedef struct sNodo
{
    void           *info;
    unsigned        tamInfo;
    struct sNodo   *sig;
} tNodo;
typedef tNodo *tPila;
typedef tNodo *tCola;

void crearPila(tPila *p);
int pilaLlena(const tPila *p, unsigned cantBytes);
int ponerEnPila(tPila *p, const void *d, unsigned cantBytes);
int verTope(const tPila *p, void *d, unsigned cantBytes);
int pilaVacia(const tPila *p);
int sacarDePila(tPila *p, void *d, unsigned cantBytes);
void vaciarPila(tPila *p);

void crearCola(tCola *p);
int colaLlena(const tCola *p, unsigned cantBytes);
int ponerEnCola(tCola *p, const void *d, unsigned cantBytes);
int verPrimeroCola(const tCola *p, void *d, unsigned cantBytes);
int colaVacia(const tCola *p);
int sacarDeCola(tCola *p, void *d, unsigned cantBytes);
void vaciarCola(tCola *p);

#endif
