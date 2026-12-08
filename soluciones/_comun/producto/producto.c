/* ------------------------------------------------------------------------
 *  producto.c
 * ------------------------------------------------------------------------ */
#include <string.h>
#include "producto.h"

static void quitarFinDeLinea(char *linea)
{
    char    *fin = strchr(linea, '\n');

    if(fin != NULL)
    {
        *fin = '\0';
    }
}

/* Copia el próximo campo separado por '|' y avanza. Devuelve 0 si el campo no entra. */
static int tomarCampo(char **cursor, char *destino, unsigned tamDestino)
{
    char        *separador = strchr(*cursor, '|');
    unsigned    largo = separador != NULL ? (unsigned)(separador - *cursor) : (unsigned)strlen(*cursor);

    if(largo == 0 || largo >= tamDestino)
    {
        return 0;
    }
    memcpy(destino, *cursor, largo);
    destino[largo] = '\0';
    *cursor += largo + (separador != NULL ? 1 : 0);
    return 1;
}

int ingresarProducto(FILE *entrada, tProducto *prod)
{
    char    linea[TAM_LINEA];
    char    campo[TAM_LINEA];
    char    *cursor;

    if(fgets(linea, sizeof(linea), entrada) == NULL)
    {
        return PROD_FIN;
    }
    quitarFinDeLinea(linea);
    if(linea[0] == '\0')
    {
        return PROD_FIN;
    }
    cursor = linea;
    if(!tomarCampo(&cursor, prod->codigo, sizeof(prod->codigo)) ||
       !tomarCampo(&cursor, prod->descripcion, sizeof(prod->descripcion)) ||
       !tomarCampo(&cursor, prod->proveedor, sizeof(prod->proveedor)) ||
       !tomarCampo(&cursor, campo, sizeof(campo)) || !leerFecha(campo, &prod->fechaCompra) ||
       !tomarCampo(&cursor, campo, sizeof(campo)) || !leerFecha(campo, &prod->fechaVencimiento) ||
       sscanf(cursor, "%d|%f|%f", &prod->cantidad, &prod->precioCompra, &prod->precioVenta) != 3)
    {
        return PROD_INVALIDO;
    }
    return esProductoValido(prod) ? PROD_OK : PROD_INVALIDO;
}

int esProductoValido(const tProducto *prod)
{
    return compararFechas(&prod->fechaVencimiento, &prod->fechaCompra) >= 0 &&
           prod->cantidad >= 0 &&
           prod->precioCompra > 0 &&
           prod->precioVenta > 0;
}

void mostrarProducto(const tProducto *prod)
{
    if(prod == NULL)
    {
        printf("%-7s %-15s %-15s %-10s %-10s %5s %9s %9s\n",
               "Codigo", "Descripcion", "Proveedor", "Compra", "Vence", "Cant.", "P.Compra", "P.Venta");
        return;
    }
    printf("%-7s %-15s %-15s %02d/%02d/%04d %02d/%02d/%04d %5d %9.2f %9.2f\n",
           prod->codigo, prod->descripcion, prod->proveedor,
           prod->fechaCompra.dia, prod->fechaCompra.mes, prod->fechaCompra.anio,
           prod->fechaVencimiento.dia, prod->fechaVencimiento.mes, prod->fechaVencimiento.anio,
           prod->cantidad, prod->precioCompra, prod->precioVenta);
}

int compararProductos(const tProducto *p1, const tProducto *p2)
{
    return strcmp(p1->codigo, p2->codigo);
}
