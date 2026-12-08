/* ------------------------------------------------------------------------
 *  producto.c     ingreso sintético (lote de prueba) y muestra de productos
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include <string.h>
#include "producto.h"

int ingresarProducto(tProducto *prod)
{
    static const tProducto lote[] = {
        { "TOR-001", "Tornillo 3/4" },
        { "CLA-010", "Clavo 2 pulg" },
        { "MAR-003", "Martillo 1 kg" },
        { "DES-020", "Destornillador" },
        { "PIN-007", "Pinza" }
    };
    static int  posicion = 0;

    if(posicion == (int)(sizeof(lote) / sizeof(lote[0])))
    {
        posicion = 0;
        return 0;
    }
    *prod = lote[posicion];
    posicion++;
    return 1;
}

void mostrarProducto(const tProducto *prod)
{
    if(prod == NULL)
    {
        printf("%-*s %-*s\n", TAM_COD - 1, "Codigo", TAM_DESC - 1, "Descripcion");
    }
    else
    {
        printf("%-*s %-*s\n", TAM_COD - 1, prod->codigo, TAM_DESC - 1, prod->descripcion);
    }
}

int compararProductos(const void *a, const void *b)
{
    return strcmp(((const tProducto *)a)->codigo, ((const tProducto *)b)->codigo);
}

void mostrarProductoGen(const void *prod)
{
    mostrarProducto((const tProducto *)prod);
}
