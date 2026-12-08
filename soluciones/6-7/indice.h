/* ------------------------------------------------------------------------
 *  indice.h     índice (DNI, número de registro) sobre un ABB
 * ------------------------------------------------------------------------ */
#ifndef INDICE_H_
#define INDICE_H_

#include <stdio.h>
#include "arbol.h"
#include "persona.h"

#define IDX_OK              0
#define IDX_ERR_ARCHIVO     1
#define IDX_ERR_MEMORIA     2
#define IDX_ERR_DUPLICADO   3
#define IDX_NO_ESTA         4

typedef struct
{
    long        dni;
    unsigned    nroReg;
} tIndice;

int compararIndices(const void *a, const void *b);
int indexarArchivo(const char *nomArch, tArbolBinBusq *indice);
int buscarPorIndice(FILE *pf, const tArbolBinBusq *indice, long dni, tPersona *per);
int guardarIndice(const tArbolBinBusq *indice, const char *nomIdx);
int cargarIndiceBalanceado(const char *nomIdx, tArbolBinBusq *indice);

#endif
