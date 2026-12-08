/* ------------------------------------------------------------------------
 *  main.c     Ejercicio 4.3 - cargar "datos" en una lista sin el proveedor,
 *             acumular repetidos y depurar las claves con distinta descripción.
 *    a) al final de la lista (acumulando si coinciden clave y descripción),
 *       se eliminan las claves repetidas (a "errores2"), se ordena y se graba
 *       "depurado".
 *    b) insertando en orden por clave y descripción (acumulando), se eliminan
 *       las claves repetidas (a "errores2") y se graba "depurado2".
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include <string.h>
#include "lista.h"
#include "producto.h"

#define TODO_OK         0
#define ERR_ARCHIVO     1
#define ERR_MEMORIA     2

typedef struct
{
    char    codigo[TAM_CODIGO];
    char    descripcion[TAM_DESCRIPCION];
    tFecha  fechaCompra;
    tFecha  fechaVencimiento;
    int     cantidad;
    float   precioCompra;
    float   precioVenta;
} tItem;

int crearLote(const char *nombre);
int cargarAlFinal(const char *nombre, tLista *lista);
int cargarEnOrden(const char *nombre, tLista *lista);
void aItem(const tProducto *prod, tItem *item);
int acumular(void **info, unsigned *tam, const void *d, unsigned tamD);
void acumularItem(tItem *destino, const tItem *nuevo);
int compararClave(const void *a, const void *b);
int compararClaveDesc(const void *a, const void *b);
int eliminarClavesRepetidas(tLista *lista, const char *nomErrores);
int grabarBinario(const char *nombre, tLista *lista);
void mostrarItem(const void *d);

int main(void)
{
    tLista  lista;
    int     rc;

    if((rc = crearLote("datos")) != TODO_OK)
    {
        return rc;
    }
    crearLista(&lista);
    puts("===== a) al final, acumulando =====");
    if((rc = cargarAlFinal("datos", &lista)) == TODO_OK)
    {
        mostrarLista(&lista, mostrarItem);
        rc = eliminarClavesRepetidas(&lista, "errores2");
    }
    if(rc == TODO_OK)
    {
        ordenarLista(&lista, compararClave);
        puts("Se graba \"depurado\" (ordenado por clave):");
        rc = grabarBinario("depurado", &lista);
    }
    vaciarLista(&lista);
    if(rc != TODO_OK)
    {
        return rc;
    }
    puts("\n===== b) en orden por clave y descripcion, acumulando =====");
    if((rc = cargarEnOrden("datos", &lista)) == TODO_OK)
    {
        mostrarLista(&lista, mostrarItem);
        rc = eliminarClavesRepetidas(&lista, "errores2");
    }
    if(rc == TODO_OK)
    {
        puts("Se graba \"depurado2\":");
        rc = grabarBinario("depurado2", &lista);
    }
    vaciarLista(&lista);
    return rc;
}

void aItem(const tProducto *prod, tItem *item)
{
    strcpy(item->codigo, prod->codigo);
    strcpy(item->descripcion, prod->descripcion);
    item->fechaCompra = prod->fechaCompra;
    item->fechaVencimiento = prod->fechaVencimiento;
    item->cantidad = prod->cantidad;
    item->precioCompra = prod->precioCompra;
    item->precioVenta = prod->precioVenta;
}

/* cantidad acumulada, última fecha de compra, vencimiento más viejo, mayores precios */
void acumularItem(tItem *destino, const tItem *nuevo)
{
    destino->cantidad += nuevo->cantidad;
    if(compararFechas(&nuevo->fechaCompra, &destino->fechaCompra) > 0)
    {
        destino->fechaCompra = nuevo->fechaCompra;
    }
    if(compararFechas(&nuevo->fechaVencimiento, &destino->fechaVencimiento) < 0)
    {
        destino->fechaVencimiento = nuevo->fechaVencimiento;
    }
    if(nuevo->precioCompra > destino->precioCompra)
    {
        destino->precioCompra = nuevo->precioCompra;
    }
    if(nuevo->precioVenta > destino->precioVenta)
    {
        destino->precioVenta = nuevo->precioVenta;
    }
}

/* con la firma que pide insertarEnOrden */
int acumular(void **info, unsigned *tam, const void *d, unsigned tamD)
{
    acumularItem((tItem *)*info, (const tItem *)d);
    return 1;
}

int compararClave(const void *a, const void *b)
{
    return strcmp(((const tItem *)a)->codigo, ((const tItem *)b)->codigo);
}

int compararClaveDesc(const void *a, const void *b)
{
    int rc = compararClave(a, b);

    return rc != 0 ? rc : strcmp(((const tItem *)a)->descripcion, ((const tItem *)b)->descripcion);
}

int cargarAlFinal(const char *nombre, tLista *lista)
{
    FILE        *pf;
    tProducto    prod;
    tItem        item;
    tLista      *p;

    if((pf = fopen(nombre, "rb")) == NULL)
    {
        return ERR_ARCHIVO;
    }
    while(fread(&prod, sizeof(prod), 1, pf) == 1)
    {
        aItem(&prod, &item);
        p = lista;
        while(*p && compararClaveDesc((*p)->info, &item) != 0)
        {
            p = &(*p)->sig;
        }
        if(*p)
        {
            acumularItem((tItem *)(*p)->info, &item);
        }
        else if(!ponerAlFinal(lista, &item, sizeof(item)))
        {
            fclose(pf);
            return ERR_MEMORIA;
        }
    }
    fclose(pf);
    return TODO_OK;
}

int cargarEnOrden(const char *nombre, tLista *lista)
{
    FILE        *pf;
    tProducto    prod;
    tItem        item;

    if((pf = fopen(nombre, "rb")) == NULL)
    {
        return ERR_ARCHIVO;
    }
    while(fread(&prod, sizeof(prod), 1, pf) == 1)
    {
        aItem(&prod, &item);
        if(insertarEnOrden(lista, &item, sizeof(item), compararClaveDesc, acumular) == SIN_MEM)
        {
            fclose(pf);
            return ERR_MEMORIA;
        }
    }
    fclose(pf);
    return TODO_OK;
}

/* Si la clave de un nodo aparece en otro nodo, se sacan TODOS los de esa
   clave: se muestran y se graban en el archivo de texto de errores. */
int eliminarClavesRepetidas(tLista *lista, const char *nomErrores)
{
    FILE    *pf;
    tLista  *act = lista;
    tLista  *q;
    tNodo   *aux;
    tItem    clave;
    tItem   *it;
    int      repetida;

    if((pf = fopen(nomErrores, "w")) == NULL)
    {
        return ERR_ARCHIVO;
    }
    puts("Claves repetidas con distinta descripcion (a errores2):");
    while(*act)
    {
        clave = *(tItem *)(*act)->info;
        repetida = 0;
        q = &(*act)->sig;
        while(*q && !repetida)
        {
            repetida = compararClave((*q)->info, &clave) == 0;
            q = &(*q)->sig;
        }
        if(!repetida)
        {
            act = &(*act)->sig;
        }
        else
        {
            q = act;    /* *act también se va: act queda apuntando al que lo reemplaza */
            while(*q)
            {
                if(compararClave((*q)->info, &clave) == 0)
                {
                    aux = *q;
                    *q = aux->sig;
                    it = (tItem *)aux->info;
                    mostrarItem(it);
                    fprintf(pf, "%s|%s|%d\n", it->codigo, it->descripcion, it->cantidad);
                    free(aux->info);
                    free(aux);
                }
                else
                {
                    q = &(*q)->sig;
                }
            }
        }
    }
    fclose(pf);
    return TODO_OK;
}

int grabarBinario(const char *nombre, tLista *lista)
{
    FILE    *pf;
    tItem    item;

    if((pf = fopen(nombre, "wb")) == NULL)
    {
        return ERR_ARCHIVO;
    }
    mostrarItem(NULL);
    while(sacarPrimeroLista(lista, &item, sizeof(item)))
    {
        fwrite(&item, sizeof(item), 1, pf);
        mostrarItem(&item);
    }
    fclose(pf);
    return TODO_OK;
}

void mostrarItem(const void *d)
{
    const tItem *it = (const tItem *)d;

    if(it == NULL)
    {
        printf("%-7s %-15s %-10s %-10s %5s %9s %9s\n", "Codigo", "Descripcion", "Compra", "Vence", "Cant.", "P.Compra", "P.Venta");
        return;
    }
    printf("%-7s %-15s %02d/%02d/%04d %02d/%02d/%04d %5d %9.2f %9.2f\n", it->codigo, it->descripcion,
           it->fechaCompra.dia, it->fechaCompra.mes, it->fechaCompra.anio,
           it->fechaVencimiento.dia, it->fechaVencimiento.mes, it->fechaVencimiento.anio,
           it->cantidad, it->precioCompra, it->precioVenta);
}

/* Lote: MAR0003 se repite con la misma descripción (se acumula) y
   TOR0001 aparece con dos descripciones distintas (va a errores2). */
int crearLote(const char *nombre)
{
    static const tProducto lote[] = {
        { "MAR0003", "Martillo 1kg", "Herramientas SA", {15, 4, 2026}, {15, 4, 2031}, 12, 8500.0f, 12000.0f },
        { "TOR0001", "Tornillo largo", "Ferreteria Sur", {1, 3, 2026}, {1, 3, 2030}, 120, 15.5f, 22.0f },
        { "CLA0005", "Clavo 1 pulg", "Ferreteria Sur", {10, 3, 2026}, {10, 1, 2029}, 750, 1.9f, 3.0f },
        { "MAR0003", "Martillo 1kg", "Bulonera Norte", {2, 6, 2026}, {2, 6, 2030}, 8, 8900.0f, 11800.0f },
        { "TOR0001", "Tornillo corto", "Bulonera Norte", {5, 3, 2026}, {5, 3, 2030}, 60, 12.0f, 18.0f },
        { "LLA0009", "Llave 9 mm", "Bulonera Norte", {3, 3, 2026}, {1, 3, 2030}, 40, 900.0f, 1350.0f },
        { "MAR0003", "Martillo 1kg", "Herramientas SA", {1, 2, 2026}, {1, 2, 2032}, 5, 8000.0f, 12500.0f },
        { "TOR0001", "Tornillo largo", "Ferreteria Sur", {9, 5, 2026}, {9, 5, 2030}, 30, 16.0f, 21.0f }
    };
    FILE    *pf = fopen(nombre, "wb");

    if(pf == NULL)
    {
        return ERR_ARCHIVO;
    }
    fwrite(lote, sizeof(lote[0]), sizeof(lote) / sizeof(lote[0]), pf);
    fclose(pf);
    return TODO_OK;
}
