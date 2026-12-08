/* ------------------------------------------------------------------------
 *  lista.h     una LISTA como tipo recursivo de datos:
 *              una lista es NULL (vacía) o un nodo cuyo 'sig' es otra lista.
 * ------------------------------------------------------------------------ */
#ifndef LISTA_H_
#define LISTA_H_

#include <stdlib.h>
#include <string.h>

#define minimo( X , Y )     ( ( X ) <= ( Y ) ? ( X ) : ( Y ) )

typedef struct sNodo
{
    void           *info;
    unsigned        tamInfo;
    struct sNodo   *sig;    /* el tipo se usa dentro de su propia definición */
} tNodo;
typedef tNodo *tLista;

void crearLista(tLista *p);
int listaVacia(const tLista *p);
int ponerAlFinal(tLista *p, const void *d, unsigned cantBytes);
int sacarPrimeroLista(tLista *p, void *d, unsigned cantBytes);
unsigned contarNodos(const tLista *p);
void mostrarLista(const tLista *p, void (*mostrar)(const void *));
void mostrarListaAlReves(const tLista *p, void (*mostrar)(const void *));
void vaciarLista(tLista *p);

#endif
