/* ------------------------------------------------------------------------
 *  main.c     Ejercicio 4.2 - ordenar dos archivos con una lista
 *    datos1: insertando en orden a medida que se lee.
 *    datos2: poniendo al comienzo y ordenando la lista al final.
 *  Orden: fecha de vencimiento, a igualdad proveedor, a igualdad código (clave).
 *  Primero se crea el lote de prueba (los mismos productos en distinto orden).
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include <string.h>
#include "lista.h"
#include "producto.h"

#define TODO_OK         0
#define ERR_ARCHIVO     1
#define ERR_MEMORIA     2

int crearLote(void);
int grabar(const char *nombre, const tProducto *lote, int cant);
int ordenarConInsercion(const char *nombre);
int ordenarConOrdenarLista(const char *nombre);
int volcarLista(const char *nombre, tLista *lista);
int compararVencProvCod(const void *a, const void *b);
void mostrarProductoGen(const void *prod);

int main(void)
{
    int rc;

    if((rc = crearLote()) != TODO_OK)
    {
        return rc;
    }
    puts("== datos1: insertarEnOrden ==");
    if((rc = ordenarConInsercion("datos1")) != TODO_OK)
    {
        return rc;
    }
    puts("\n== datos2: ponerAlComienzo + ordenarLista ==");
    return ordenarConOrdenarLista("datos2");
}

int compararVencProvCod(const void *a, const void *b)
{
    const tProducto *p1 = (const tProducto *)a;
    const tProducto *p2 = (const tProducto *)b;
    int              rc;

    if((rc = compararFechas(&p1->fechaVencimiento, &p2->fechaVencimiento)) != 0)
    {
        return rc;
    }
    if((rc = strcmp(p1->proveedor, p2->proveedor)) != 0)
    {
        return rc;
    }
    return strcmp(p1->codigo, p2->codigo);
}

int ordenarConInsercion(const char *nombre)
{
    FILE        *pf;
    tProducto    prod;
    tLista       lista;

    if((pf = fopen(nombre, "rb")) == NULL)
    {
        fprintf(stderr, "No se pudo abrir \"%s\".\n", nombre);
        return ERR_ARCHIVO;
    }
    crearLista(&lista);
    while(fread(&prod, sizeof(prod), 1, pf) == 1)
    {
        /* sin función de acumular: si el registro está repetido entero, queda uno solo */
        if(insertarEnOrden(&lista, &prod, sizeof(prod), compararVencProvCod, NULL) == SIN_MEM)
        {
            fclose(pf);
            vaciarLista(&lista);
            return ERR_MEMORIA;
        }
    }
    fclose(pf);
    return volcarLista(nombre, &lista);
}

int ordenarConOrdenarLista(const char *nombre)
{
    FILE        *pf;
    tProducto    prod;
    tLista       lista;

    if((pf = fopen(nombre, "rb")) == NULL)
    {
        fprintf(stderr, "No se pudo abrir \"%s\".\n", nombre);
        return ERR_ARCHIVO;
    }
    crearLista(&lista);
    while(fread(&prod, sizeof(prod), 1, pf) == 1)
    {
        if(!ponerAlComienzo(&lista, &prod, sizeof(prod)))
        {
            fclose(pf);
            vaciarLista(&lista);
            return ERR_MEMORIA;
        }
    }
    fclose(pf);
    puts("Cargada (al comienzo, queda invertida):");
    mostrarLista(&lista, mostrarProductoGen);
    ordenarLista(&lista, compararVencProvCod);
    return volcarLista(nombre, &lista);
}

/* Reescribe el archivo con la lista (que queda vacía) y lo muestra. */
int volcarLista(const char *nombre, tLista *lista)
{
    FILE        *pf;
    tProducto    prod;

    if((pf = fopen(nombre, "wb")) == NULL)
    {
        vaciarLista(lista);
        return ERR_ARCHIVO;
    }
    puts("Ordenado:");
    mostrarProducto(NULL);
    while(sacarPrimeroLista(lista, &prod, sizeof(prod)))
    {
        fwrite(&prod, sizeof(prod), 1, pf);
        mostrarProducto(&prod);
    }
    fclose(pf);
    return TODO_OK;
}

void mostrarProductoGen(const void *prod)
{
    mostrarProducto((const tProducto *)prod);
}

int crearLote(void)
{
    static const tProducto lote[] = {
        { "MAR0003", "Martillo 1kg", "Herramientas SA", {15, 4, 2026}, {15, 4, 2031}, 12, 8500.0f, 12000.0f },
        { "LLA0009", "Llave 9 mm", "Bulonera Norte", {3, 3, 2026}, {1, 3, 2030}, 40, 900.0f, 1350.0f },
        { "TOR0001", "Tornillo largo", "Ferreteria Sur", {1, 3, 2026}, {1, 3, 2030}, 120, 15.5f, 22.0f },
        { "MEC0004", "Mechas x4", "Herramientas SA", {8, 4, 2026}, {15, 4, 2031}, 25, 3200.0f, 4600.0f },
        { "PIN0002", "Pinza", "Bulonera Norte", {20, 5, 2026}, {1, 3, 2030}, 30, 4300.0f, 6100.0f },
        { "CLA0005", "Clavo 1 pulg", "Ferreteria Sur", {10, 3, 2026}, {10, 1, 2029}, 750, 1.9f, 3.0f },
        { "TOR0000", "Tornillo corto", "Ferreteria Sur", {1, 3, 2026}, {1, 3, 2030}, 90, 12.0f, 18.0f }
    };
    const int cant = (int)(sizeof(lote) / sizeof(lote[0]));
    tProducto invertido[sizeof(lote) / sizeof(lote[0])];
    int       i;

    for(i = 0; i < cant; i++)
    {
        invertido[i] = lote[cant - 1 - i];
    }
    if(!grabar("datos1", lote, cant) || !grabar("datos2", invertido, cant))
    {
        fprintf(stderr, "No se pudo crear el lote de prueba.\n");
        return ERR_ARCHIVO;
    }
    return TODO_OK;
}

int grabar(const char *nombre, const tProducto *lote, int cant)
{
    FILE    *pf = fopen(nombre, "wb");

    if(pf == NULL)
    {
        return 0;
    }
    fwrite(lote, sizeof(tProducto), cant, pf);
    fclose(pf);
    return 1;
}
