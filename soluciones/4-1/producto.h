/* ------------------------------------------------------------------------
 *  producto.h     tipo de dato de la información y sus funciones
 * ------------------------------------------------------------------------ */
#ifndef PRODUCTO_H_
#define PRODUCTO_H_

#define TAM_COD     8
#define TAM_DESC    16

typedef struct
{
    char    codigo[TAM_COD];
    char    descripcion[TAM_DESC];
} tProducto;

/* Carga el siguiente producto del lote de prueba. Devuelve 0 cuando no hay más. */
int ingresarProducto(tProducto *prod);

/* Muestra un producto. Con NULL muestra el encabezado. */
void mostrarProducto(const tProducto *prod);

/* Compara por código (para insertar en orden y ordenar). */
int compararProductos(const void *a, const void *b);

/* Adaptador con la firma genérica que pide mostrarLista. */
void mostrarProductoGen(const void *prod);

#endif
