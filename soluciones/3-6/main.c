/* ------------------------------------------------------------------------
 *  main.c     Ejercicio 3.6 - un archivo, una sola lectura, dos salidas
 *
 *  De "datos" (productos como los del ejercicio 2.4) se eligen los registros
 *  cuyo código empieza o termina con un dígito. En "datos1" se graban en orden
 *  inverso (valiéndose de una pila) y en "datos2" en el mismo orden (con una
 *  cola). El archivo de entrada se lee una sola vez.
 *  Primero se crea un lote de prueba en "datos" para poder correrlo solo.
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include <ctype.h>
#include "pila.h"
#include "cola.h"
#include "producto.h"

#define ARCH_ENTRADA        "datos"
#define ARCH_INVERSO        "datos1"
#define ARCH_MISMO_ORDEN    "datos2"

#define TODO_OK             0
#define ERR_ARCHIVO         1
#define ERR_MEMORIA         2

int crearLoteDePrueba(const char *nombre);
int esElegido(const tProducto *prod);
int leerYRepartir(const char *nombre, tPila *pila, tCola *cola);
int grabarDesdePila(const char *nombre, tPila *pila);
int grabarDesdeCola(const char *nombre, tCola *cola);

int main(void)
{
    tPila   pila;
    tCola   cola;
    int     resultado;

    resultado = crearLoteDePrueba(ARCH_ENTRADA);
    if(resultado != TODO_OK)
    {
        return resultado;
    }
    crearPila(&pila);
    crearCola(&cola);

    resultado = leerYRepartir(ARCH_ENTRADA, &pila, &cola);
    if(resultado == TODO_OK)
    {
        resultado = grabarDesdePila(ARCH_INVERSO, &pila);
    }
    if(resultado == TODO_OK)
    {
        resultado = grabarDesdeCola(ARCH_MISMO_ORDEN, &cola);
    }
    vaciarPila(&pila);
    vaciarCola(&cola);
    return resultado;
}

/* El código empieza o termina con un carácter que representa un dígito. */
int esElegido(const tProducto *prod)
{
    size_t  largo = strlen(prod->codigo);

    if(largo == 0)
    {
        return 0;
    }
    return isdigit((unsigned char)prod->codigo[0]) || isdigit((unsigned char)prod->codigo[largo - 1]);
}

/* Única lectura del archivo: muestra cada registro y guarda los elegidos en ambas estructuras. */
int leerYRepartir(const char *nombre, tPila *pila, tCola *cola)
{
    FILE        *archivo = fopen(nombre, "rb");
    tProducto   prod;

    if(archivo == NULL)
    {
        fprintf(stderr, "No se pudo abrir \"%s\".\n", nombre);
        return ERR_ARCHIVO;
    }
    printf("Leido de \"%s\":\n", nombre);
    mostrarProducto(NULL);
    while(fread(&prod, sizeof(prod), 1, archivo) == 1)
    {
        mostrarProducto(&prod);
        if(esElegido(&prod))
        {
            if(!ponerEnPila(pila, &prod, sizeof(prod)) || !ponerEnCola(cola, &prod, sizeof(prod)))
            {
                fclose(archivo);
                fprintf(stderr, "No hay lugar para guardar el registro.\n");
                return ERR_MEMORIA;
            }
        }
    }
    fclose(archivo);
    return TODO_OK;
}

int grabarDesdePila(const char *nombre, tPila *pila)
{
    FILE        *archivo = fopen(nombre, "wb");
    tProducto   prod;

    if(archivo == NULL)
    {
        fprintf(stderr, "No se pudo crear \"%s\".\n", nombre);
        return ERR_ARCHIVO;
    }
    printf("\nSe graba en \"%s\" (orden inverso):\n", nombre);
    mostrarProducto(NULL);
    while(sacarDePila(pila, &prod, sizeof(prod)))
    {
        fwrite(&prod, sizeof(prod), 1, archivo);
        mostrarProducto(&prod);
    }
    fclose(archivo);
    return TODO_OK;
}

int grabarDesdeCola(const char *nombre, tCola *cola)
{
    FILE        *archivo = fopen(nombre, "wb");
    tProducto   prod;

    if(archivo == NULL)
    {
        fprintf(stderr, "No se pudo crear \"%s\".\n", nombre);
        return ERR_ARCHIVO;
    }
    printf("\nSe graba en \"%s\" (mismo orden):\n", nombre);
    mostrarProducto(NULL);
    while(sacarDeCola(cola, &prod, sizeof(prod)))
    {
        fwrite(&prod, sizeof(prod), 1, archivo);
        mostrarProducto(&prod);
    }
    fclose(archivo);
    return TODO_OK;
}

int crearLoteDePrueba(const char *nombre)
{
    static const tProducto lote[] = {
        { "MAR0003", "Martillo 1kg", "Herramientas SA", {15, 4, 2026}, {15, 4, 2036}, 12, 8500.0f, 12000.0f },
        { "9LLAVE1", "Llave 9 mm", "Bulonera Norte", {3, 3, 2026}, {3, 3, 2036}, 40, 900.0f, 1350.0f },
        { "TORNILL", "Tornillo largo", "Ferreteria Sur", {1, 3, 2026}, {1, 3, 2030}, 120, 15.5f, 22.0f },
        { "4MECHAS", "Mechas x4", "Herramientas SA", {8, 4, 2026}, {8, 4, 2031}, 25, 3200.0f, 4600.0f },
        { "PINZAXL", "Pinza XL", "Herramientas SA", {20, 5, 2026}, {20, 5, 2040}, 30, 4300.0f, 6100.0f },
        { "CLA0005", "Clavo 1 pulg", "Ferreteria Sur", {10, 3, 2026}, {10, 3, 2031}, 750, 1.9f, 3.0f }
    };
    FILE    *archivo = fopen(nombre, "wb");

    if(archivo == NULL)
    {
        fprintf(stderr, "No se pudo crear \"%s\".\n", nombre);
        return ERR_ARCHIVO;
    }
    fwrite(lote, sizeof(lote[0]), sizeof(lote) / sizeof(lote[0]), archivo);
    fclose(archivo);
    return TODO_OK;
}
