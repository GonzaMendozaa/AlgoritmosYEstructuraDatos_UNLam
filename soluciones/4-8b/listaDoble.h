/* ------------------------------------------------------------------------
 *  listaDoble.h     TDA LISTA DOBLEMENTE ENLAZADA (como el apunte de la cátedra)
 *  La lista es un puntero a CUALQUIER nodo (el último tratado): desde ahí se
 *  puede ir hacia adelante (sig) o hacia atrás (ant).
 * ------------------------------------------------------------------------ */
#ifndef LISTADOBLE_H_
#define LISTADOBLE_H_

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIN_MEM     0
#define TODO_BIEN   1
#define CLA_DUP     2

#define NO_ELIMINAR 0
#define ELIMINAR    1

#define minimo( X , Y )     ( ( X ) <= ( Y ) ? ( X ) : ( Y ) )

typedef struct sNodo
{
    void           *info;
    unsigned        tamInfo;
    struct sNodo   *sig,
                   *ant;
} tNodo;

typedef tNodo *tLista;

void crearLista(tLista *p);
int vaciarLista(tLista *p);
int listaVacia(const tLista *p);
int listaLlena(const tLista *p, unsigned cantBytes);
int insertarAlFinal(tLista *p, const void *d, unsigned cantBytes);
int insertarAlComienzo(tLista *p, const void *d, unsigned cantBytes);
int mostrarDeIzqADer(const tLista *p, void (*mostrar)(const void *));
int mostrarDeDerAIzq(const tLista *p, void (*mostrar)(const void *));
int insertarEnOrden(tLista *p, const void *d, unsigned cantBytes,
                    int (*comparar)(const void *, const void *),
                    int (*acumular)(void **, unsigned *, const void *, unsigned));
void ordenarLista(tLista *p, int (*comparar)(const void *, const void *));
int buscarPorClave(tLista *p, void *d, unsigned cantBytes,
                   int (*comparar)(const void *, const void *), int eliminar);
int eliminarPorClave(tLista *p, void *d, unsigned cantBytes,
                     int (*comparar)(const void *, const void *));

#endif
