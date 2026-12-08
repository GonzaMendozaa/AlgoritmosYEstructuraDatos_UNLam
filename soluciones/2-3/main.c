/* ------------------------------------------------------------------------
 *  main.c     Ejercicio 2.3 - información de producto en una pila
 *             Lee productos de la entrada estándar (uno por línea),
 *             los valida, los apila y los muestra al desapilar.
 *             Funciona igual con pilaEstatica o pilaDinamica.
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include "pila.h"
#include "producto.h"

int cargarProductos(tPila *pila);
int mostrarYVaciar(tPila *pila);

int main(void)
{
    tPila   pila;
    int     cargados;
    int     mostrados;

    crearPila(&pila);
    puts("Ingrese productos, uno por linea (linea vacia para terminar):");
    puts("codigo|descripcion|proveedor|dd/mm/aaaa|dd/mm/aaaa|cantidad|precioCompra|precioVenta");
    cargados = cargarProductos(&pila);
    printf("\nSe apilaron %d productos validos.\n\n", cargados);
    mostrados = mostrarYVaciar(&pila);
    printf("\nSe desapilaron %d productos (en orden inverso al de carga).\n", mostrados);
    return 0;
}

int cargarProductos(tPila *pila)
{
    tProducto   prod;
    int         resultado;
    int         linea = 0;
    int         cargados = 0;

    while((resultado = ingresarProducto(stdin, &prod)) != PROD_FIN)
    {
        linea++;
        if(resultado == PROD_INVALIDO)
        {
            fprintf(stderr, "Linea %d: producto invalido, se descarta.\n", linea);
        }
        else if(pilaLlena(pila, sizeof(prod)) || !ponerEnPila(pila, &prod, sizeof(prod)))
        {
            fprintf(stderr, "Linea %d: la pila esta llena.\n", linea);
        }
        else
        {
            cargados++;
        }
    }
    return cargados;
}

int mostrarYVaciar(tPila *pila)
{
    tProducto   prod;
    int         mostrados = 0;

    mostrarProducto(NULL);
    while(sacarDePila(pila, &prod, sizeof(prod)))
    {
        mostrarProducto(&prod);
        mostrados++;
    }
    return mostrados;
}
