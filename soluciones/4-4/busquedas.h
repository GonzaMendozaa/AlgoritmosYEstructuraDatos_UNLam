/* ------------------------------------------------------------------------
 *  busquedas.h     Ejercicio 4.4 - buscar y contar por clave en una lista
 *  Todas reciben si la lista está ordenada por esa clave: en ese caso se
 *  deja de buscar al pasar el lugar donde debería estar.
 *  En buscar, d trae la clave a buscar y vuelve con la información completa.
 * ------------------------------------------------------------------------ */
#ifndef BUSQUEDAS_H_
#define BUSQUEDAS_H_

#include "lista.h"

#define NO_ELIMINAR 0
#define ELIMINAR    1
#define NO_ORDENADA 0
#define ORDENADA    1

int buscarClave(tLista *p, void *d, unsigned cantBytes, tCmp cmp, int ordenada, int eliminar);
int buscarClaveRec(tLista *p, void *d, unsigned cantBytes, tCmp cmp, int ordenada, int eliminar);
int contarClave(tLista *p, const void *clave, tCmp cmp, int ordenada, int eliminar);
int contarClaveRec(tLista *p, const void *clave, tCmp cmp, int ordenada, int eliminar);
int buscarClaveN(const tLista *p, void *d, unsigned cantBytes, tCmp cmp, int ordenada, int n);
int buscarClaveNRec(const tLista *p, void *d, unsigned cantBytes, tCmp cmp, int ordenada, int n);

#endif
