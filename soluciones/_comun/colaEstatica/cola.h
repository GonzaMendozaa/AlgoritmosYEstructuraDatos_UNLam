/* ------------------------------------------------------------------------
 *  cola.h     TDA COLA con asignación estática de memoria (vector circular)
 * ------------------------------------------------------------------------ */
#ifndef COLA_H_
#define COLA_H_

#include <string.h>
#include <stdlib.h>

#ifndef TAM_COLA
    #define TAM_COLA        1000
#endif

typedef struct
{
    char        cola[TAM_COLA];
    unsigned    pri,
                ult,
                tamDisp;
} tCola;

void crearCola(tCola *p);
int colaLlena(const tCola *p, unsigned cantBytes);
int ponerEnCola(tCola *p, const void *d, unsigned cantBytes);
int verPrimeroCola(const tCola *p, void *d, unsigned cantBytes);
int colaVacia(const tCola *p);
int sacarDeCola(tCola *p, void *d, unsigned cantBytes);
void vaciarCola(tCola *p);

#endif
