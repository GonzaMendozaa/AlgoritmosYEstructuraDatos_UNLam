/* ------------------------------------------------------------------------
 *  main.c     Ejercicio 4.8 (lista doble) - prueba de las primitivas
 * ------------------------------------------------------------------------ */
#include "listaDoble.h"

#define TAM_DESC    16

typedef struct
{
    int     codigo;
    char    descripcion[TAM_DESC];
    int     cantidad;
} tProducto;

int compararCodigo(const void *a, const void *b);
int acumularCantidad(void **info, unsigned *tam, const void *d, unsigned tamD);
void mostrarProducto(const void *d);

int main(void)
{
    static const tProducto lote[] = { {30, "Tuerca", 10}, {10, "Arandela", 5}, {50, "Bulon", 7},
                                      {20, "Clavo", 100}, {40, "Tornillo", 12}, {10, "Arandela", 3} };
    tLista      lista;
    tProducto   prod;
    int         i;
    int         rc;

    crearLista(&lista);
    puts("== insertarAlFinal / insertarAlComienzo (alternando) ==");
    for(i = 0; i < 5; i++)
    {
        if(i % 2 == 0)
        {
            insertarAlFinal(&lista, &lote[i], sizeof(lote[i]));
        }
        else
        {
            insertarAlComienzo(&lista, &lote[i], sizeof(lote[i]));
        }
    }
    mostrarDeIzqADer(&lista, mostrarProducto);
    puts("De derecha a izquierda:");
    mostrarDeDerAIzq(&lista, mostrarProducto);

    puts("\n== ordenarLista por codigo ==");
    ordenarLista(&lista, compararCodigo);
    mostrarDeIzqADer(&lista, mostrarProducto);
    printf("vaciarLista: %d nodos\n", vaciarLista(&lista));

    puts("\n== insertarEnOrden (el repetido acumula la cantidad) ==");
    for(i = 0; i < (int)(sizeof(lote) / sizeof(lote[0])); i++)
    {
        rc = insertarEnOrden(&lista, &lote[i], sizeof(lote[i]), compararCodigo, acumularCantidad);
        if(rc == CLA_DUP)
        {
            printf("codigo %d repetido: se acumula\n", lote[i].codigo);
        }
    }
    mostrarDeIzqADer(&lista, mostrarProducto);

    puts("\n== buscarPorClave (la lista apunta al ultimo tratado) ==");
    prod.codigo = 40;
    if(buscarPorClave(&lista, &prod, sizeof(prod), compararCodigo, NO_ELIMINAR))
    {
        printf("40 -> %s, %d\n", prod.descripcion, prod.cantidad);
    }
    prod.codigo = 10;
    if(buscarPorClave(&lista, &prod, sizeof(prod), compararCodigo, NO_ELIMINAR))
    {
        printf("10 (buscando hacia atras desde el 40) -> %s, %d\n", prod.descripcion, prod.cantidad);
    }
    prod.codigo = 35;
    printf("35 -> %d (no esta)\n", buscarPorClave(&lista, &prod, sizeof(prod), compararCodigo, NO_ELIMINAR));

    puts("\n== eliminarPorClave ==");
    prod.codigo = 30;
    printf("eliminar 30: %d", eliminarPorClave(&lista, &prod, sizeof(prod), compararCodigo));
    printf(" (%s)\n", prod.descripcion);
    prod.codigo = 50;
    printf("eliminar 50 (el ultimo): %d\n", eliminarPorClave(&lista, &prod, sizeof(prod), compararCodigo));
    prod.codigo = 10;
    printf("eliminar 10 (el primero): %d\n", eliminarPorClave(&lista, &prod, sizeof(prod), compararCodigo));
    mostrarDeIzqADer(&lista, mostrarProducto);
    mostrarDeDerAIzq(&lista, mostrarProducto);
    rc = vaciarLista(&lista);
    printf("vaciarLista: %d nodos, listaVacia %d\n", rc, listaVacia(&lista));
    return 0;
}

int compararCodigo(const void *a, const void *b)
{
    return ((const tProducto *)a)->codigo - ((const tProducto *)b)->codigo;
}

int acumularCantidad(void **info, unsigned *tam, const void *d, unsigned tamD)
{
    ((tProducto *)*info)->cantidad += ((const tProducto *)d)->cantidad;
    return 1;
}

void mostrarProducto(const void *d)
{
    const tProducto *prod = (const tProducto *)d;

    if(prod == NULL)
    {
        printf("Codigo Descripcion     Cant.\n");
        return;
    }
    printf("%6d %-15s %5d\n", prod->codigo, prod->descripcion, prod->cantidad);
}
