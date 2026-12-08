/* ------------------------------------------------------------------------
 *  producto.h     información de los ejercicios 2.3 a 2.6
 * ------------------------------------------------------------------------ */
#ifndef PRODUCTO_H_
#define PRODUCTO_H_

#include <stdio.h>
#include "fecha.h"

#define TAM_CODIGO          8       /* 7 caracteres + '\0' */
#define TAM_DESCRIPCION     16      /* 15 caracteres + '\0' */
#define TAM_PROVEEDOR       16      /* 15 caracteres + '\0' */
#define TAM_LINEA           200

/* Códigos de retorno de ingresarProducto */
#define PROD_OK             1
#define PROD_FIN            0
#define PROD_INVALIDO       -1

typedef struct
{
    char    codigo[TAM_CODIGO];
    char    descripcion[TAM_DESCRIPCION];
    char    proveedor[TAM_PROVEEDOR];
    tFecha  fechaCompra;
    tFecha  fechaVencimiento;
    int     cantidad;
    float   precioCompra;
    float   precioVenta;
} tProducto;

/*
 * Lee un producto de una línea con el formato:
 * codigo|descripcion|proveedor|dd/mm/aaaa|dd/mm/aaaa|cantidad|precioCompra|precioVenta
 * Devuelve PROD_OK, PROD_FIN (línea vacía o fin de archivo) o PROD_INVALIDO.
 */
int ingresarProducto(FILE *entrada, tProducto *prod);

int esProductoValido(const tProducto *prod);

/* Con NULL muestra el encabezado. */
void mostrarProducto(const tProducto *prod);

/* Compara por código (para ordenar). */
int compararProductos(const tProducto *p1, const tProducto *p2);

#endif
