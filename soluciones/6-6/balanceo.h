/* ------------------------------------------------------------------------
 *  balanceo.h     árbol lo más balanceado posible desde un archivo ordenado
 * ------------------------------------------------------------------------ */
#ifndef BALANCEO_H_
#define BALANCEO_H_

#include <stdio.h>
#include "arbol.h"

#define BAL_OK              0
#define BAL_ERR_ARCHIVO     1
#define BAL_ERR_NO_VACIO    2
#define BAL_ARCHIVO_VACIO   3
#define BAL_ERR_MEMORIA     4
#define BAL_ERR_DESORDEN    5

int crearArbolBalanceado(FILE *pf, tArbolBinBusq *p);

#endif
