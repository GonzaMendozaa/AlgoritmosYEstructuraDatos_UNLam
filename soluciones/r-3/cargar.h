/* ------------------------------------------------------------------------
 *  cargar.h     carga de un TDA VECTOR desde un archivo de texto:
 *               primera línea la cantidad, después un número por línea.
 * ------------------------------------------------------------------------ */
#ifndef CARGAR_H_
#define CARGAR_H_

#include "vector.h"

#define TAM_LINEA           50
#define CARGA_OK            0
#define ERR_ARCHIVO         1
#define ERR_CANTIDAD        2
#define ERR_MEMORIA         3
#define ERR_REGISTRO        4
#define ERR_FALTAN          5
#define AVISO_SOBRAN        6

int cargarVectorDeTexto(tVector *v, const char *nomArch);
const char *mensajeCarga(int codigo);

#endif
