/* ------------------------------------------------------------------------
 *  main.c     Ejercicio 4.1 - prueba de las primitivas de la LISTA DINÁMICA
 *             El tipo de la información (tProducto) está en producto.h.
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include "lista.h"
#include "producto.h"

void probarPonerAlComienzoYAlFinal(tLista *lista);
void probarVerYSacar(tLista *lista);
void probarInsertarEnOrden(tLista *lista);
void probarOrdenar(tLista *lista);

int main(void)
{
    tLista  lista;
    int     cant;

    crearLista(&lista);
    printf("Lista creada. listaVacia: %d\n\n", listaVacia(&lista));
    probarPonerAlComienzoYAlFinal(&lista);
    probarVerYSacar(&lista);
    cant = vaciarLista(&lista);
    printf("== vaciarLista: se liberaron %d nodos. listaVacia: %d ==\n\n", cant, listaVacia(&lista));
    probarInsertarEnOrden(&lista);
    vaciarLista(&lista);
    probarOrdenar(&lista);
    vaciarLista(&lista);
    return 0;
}

/* alterna: los de posición par van al comienzo y los impares al final */
void probarPonerAlComienzoYAlFinal(tLista *lista)
{
    tProducto   prod;
    int         i = 0;

    puts("== ponerAlComienzo (pares) y ponerAlFinal (impares) ==");
    while(!listaLlena(lista, sizeof(prod)) && ingresarProducto(&prod))
    {
        if(i % 2 == 0 ? !ponerAlComienzo(lista, &prod, sizeof(prod)) : !ponerAlFinal(lista, &prod, sizeof(prod)))
        {
            fprintf(stderr, "ERROR - sin memoria.\n");
        }
        printf("%s %s\n", i % 2 == 0 ? "comienzo:" : "final:   ", prod.codigo);
        i++;
    }
    printf("mostrarLista mostro %d nodos.\n", mostrarLista(lista, mostrarProductoGen));
    puts("");
}

void probarVerYSacar(tLista *lista)
{
    tProducto   prod;

    if(verPrimeroLista(lista, &prod, sizeof(prod)))
    {
        printf("verPrimeroLista: %s\n", prod.codigo);
    }
    if(verUltimoLista(lista, &prod, sizeof(prod)))
    {
        printf("verUltimoLista:  %s\n", prod.codigo);
    }
    if(sacarPrimeroLista(lista, &prod, sizeof(prod)))
    {
        printf("sacarPrimeroLista: %s\n", prod.codigo);
    }
    if(sacarUltimoLista(lista, &prod, sizeof(prod)))
    {
        printf("sacarUltimoLista:  %s\n", prod.codigo);
    }
    printf("Quedan %d nodos.\n\n", mostrarLista(lista, mostrarProductoGen));
}

void probarInsertarEnOrden(tLista *lista)
{
    tProducto   prod;
    int         rc;

    puts("== insertarEnOrden por codigo (el lote se carga dos veces) ==");
    while(ingresarProducto(&prod))
    {
        insertarEnOrden(lista, &prod, sizeof(prod), compararProductos, NULL);
    }
    while(ingresarProducto(&prod))
    {
        rc = insertarEnOrden(lista, &prod, sizeof(prod), compararProductos, NULL);
        if(rc == CLA_DUP)
        {
            printf("%s: CLA_DUP, no se inserta de nuevo\n", prod.codigo);
        }
    }
    mostrarLista(lista, mostrarProductoGen);
    puts("");
}

void probarOrdenar(tLista *lista)
{
    tProducto   prod;

    puts("== ponerAlComienzo y despues ordenarLista ==");
    while(ingresarProducto(&prod))
    {
        ponerAlComienzo(lista, &prod, sizeof(prod));
    }
    puts("Antes:");
    mostrarLista(lista, mostrarProductoGen);
    ordenarLista(lista, compararProductos);
    puts("Despues:");
    mostrarLista(lista, mostrarProductoGen);
    sacarUltimoLista(lista, &prod, sizeof(prod));
    sacarUltimoLista(lista, &prod, sizeof(prod));
    sacarUltimoLista(lista, &prod, sizeof(prod));
    sacarUltimoLista(lista, &prod, sizeof(prod));
    printf("Con sacarUltimoLista hasta dejar uno: quedan %d\n", mostrarLista(lista, mostrarProductoGen));
    sacarUltimoLista(lista, &prod, sizeof(prod));
    printf("Y sacando el ultimo: listaVacia %d\n", listaVacia(lista));
    printf("sacarUltimoLista con la lista vacia devuelve %d\n", sacarUltimoLista(lista, &prod, sizeof(prod)));
}
