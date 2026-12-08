/* ------------------------------------------------------------------------
 *  lista.h     TDA LISTA simplemente enlazada con asignación dinámica
 * ------------------------------------------------------------------------ */
#ifndef LISTA_H_
#define LISTA_H_

#include <stdlib.h>
#include <string.h>

#define minimo( X , Y )     ( ( X ) <= ( Y ) ? ( X ) : ( Y ) )

#define SIN_MEM     0
#define TODO_BIEN   1
#define CLA_DUP     2

typedef struct sNodo
{
    void           *info;
    unsigned        tamInfo;
    struct sNodo   *sig;
} tNodo;
typedef tNodo *tLista;

typedef int (*tCmp)(const void *, const void *);
/* acumular(&infoDelNodo, &tamDelNodo, dato, tamDato): devuelve 0 si no hay memoria */
typedef int (*tAcumular)(void **, unsigned *, const void *, unsigned);

void crearLista(tLista *p);
int listaVacia(const tLista *p);
int listaLlena(const tLista *p, unsigned cantBytes);
int vaciarLista(tLista *p);

int ponerAlComienzo(tLista *p, const void *d, unsigned cantBytes);
int sacarPrimeroLista(tLista *p, void *d, unsigned cantBytes);
int verPrimeroLista(const tLista *p, void *d, unsigned cantBytes);
int ponerAlFinal(tLista *p, const void *d, unsigned cantBytes);
int sacarUltimoLista(tLista *p, void *d, unsigned cantBytes);
int verUltimoLista(const tLista *p, void *d, unsigned cantBytes);

int insertarEnOrden(tLista *p, const void *d, unsigned cantBytes, tCmp cmp, tAcumular acumular);
void ordenarLista(tLista *p, tCmp cmp);
int mostrarLista(const tLista *p, void (*mostrar)(const void *));
void recorrerLista(tLista *p, void (*accion)(void *, void *), void *params);

#endif
