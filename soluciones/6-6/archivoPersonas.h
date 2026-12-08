/* ------------------------------------------------------------------------
 *  archivoPersonas.h     archivo binario de tPersona (clave: DNI)
 * ------------------------------------------------------------------------ */
#ifndef ARCHIVO_PERSONAS_H_
#define ARCHIVO_PERSONAS_H_

#include <stdio.h>
#include "persona.h"

#define ARCH_OK         0
#define ARCH_ERR_ABRIR  1
#define ARCH_FIN_LOTE   2

int grabarPersonasDesdeTexto(FILE *texto, const char *nomArch, int *cant);
int compararDni(const void *a, const void *b);
long contarRegistros(FILE *pf, unsigned tamReg);

#endif
