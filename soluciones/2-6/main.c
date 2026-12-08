/* ------------------------------------------------------------------------
 *  main.c     Ejercicio 2.6 - ordenar un archivo binario usando dos pilas
 *             Crea un lote de prueba en "datos", lo ordena por código
 *             (de menor a mayor) valiéndose solo de dos pilas, y lo muestra.
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include "pila.h"
#include "producto.h"

#define NOMBRE_ARCHIVO      "datos"

#define TODO_OK             0
#define ERR_ARCHIVO         1
#define ERR_MEMORIA         2

int crearLoteDePrueba(const char *nombre);
int ordenarArchivo(const char *nombre);
int mostrarArchivo(const char *nombre);

int main(void)
{
    int     resultado;

    resultado = crearLoteDePrueba(NOMBRE_ARCHIVO);
    if(resultado != TODO_OK)
    {
        return resultado;
    }
    puts("Archivo antes de ordenar:");
    mostrarArchivo(NOMBRE_ARCHIVO);

    resultado = ordenarArchivo(NOMBRE_ARCHIVO);
    if(resultado != TODO_OK)
    {
        fprintf(stderr, "No se pudo ordenar el archivo (codigo %d).\n", resultado);
        return resultado;
    }
    puts("\nArchivo ordenado por codigo:");
    mostrarArchivo(NOMBRE_ARCHIVO);
    return TODO_OK;
}

/*
 * Idea: "ordenada" mantiene en el tope el menor código.
 * Para insertar un producto, se pasan a "auxiliar" los del tope que son
 * menores, se apila el nuevo y se devuelven los de "auxiliar".
 */
int ordenarArchivo(const char *nombre)
{
    FILE        *archivo;
    tPila       ordenada;
    tPila       auxiliar;
    tProducto   nuevo;
    tProducto   tope;

    archivo = fopen(nombre, "rb");
    if(archivo == NULL)
    {
        return ERR_ARCHIVO;
    }
    crearPila(&ordenada);
    crearPila(&auxiliar);
    while(fread(&nuevo, sizeof(nuevo), 1, archivo) == 1)
    {
        while(verTope(&ordenada, &tope, sizeof(tope)) && compararProductos(&tope, &nuevo) < 0)
        {
            sacarDePila(&ordenada, &tope, sizeof(tope));
            ponerEnPila(&auxiliar, &tope, sizeof(tope));
        }
        if(!ponerEnPila(&ordenada, &nuevo, sizeof(nuevo)))
        {
            fclose(archivo);
            vaciarPila(&ordenada);
            vaciarPila(&auxiliar);
            return ERR_MEMORIA;
        }
        while(sacarDePila(&auxiliar, &tope, sizeof(tope)))
        {
            ponerEnPila(&ordenada, &tope, sizeof(tope));
        }
    }
    fclose(archivo);

    archivo = fopen(nombre, "wb");
    if(archivo == NULL)
    {
        vaciarPila(&ordenada);
        return ERR_ARCHIVO;
    }
    while(sacarDePila(&ordenada, &tope, sizeof(tope)))
    {
        fwrite(&tope, sizeof(tope), 1, archivo);
    }
    fclose(archivo);
    return TODO_OK;
}

int crearLoteDePrueba(const char *nombre)
{
    static const tProducto lote[] = {
        { "MAR0003", "Martillo 1kg", "Herramientas SA", {15, 4, 2026}, {15, 4, 2036}, 12, 8500.0f, 12000.0f },
        { "CLA0010", "Clavo 2 pulg", "Ferreteria Sur", {10, 3, 2026}, {10, 3, 2031}, 500, 2.1f, 3.5f },
        { "TOR0001", "Tornillo 3/4", "Ferreteria Sur", {1, 3, 2026}, {1, 3, 2030}, 120, 15.5f, 22.0f },
        { "ARA0002", "Arandela", "Bulonera Norte", {2, 2, 2026}, {2, 2, 2032}, 900, 0.8f, 1.2f },
        { "PIN0007", "Pinza", "Herramientas SA", {20, 5, 2026}, {20, 5, 2040}, 30, 4300.0f, 6100.0f },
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

int mostrarArchivo(const char *nombre)
{
    FILE        *archivo = fopen(nombre, "rb");
    tProducto   prod;

    if(archivo == NULL)
    {
        return ERR_ARCHIVO;
    }
    mostrarProducto(NULL);
    while(fread(&prod, sizeof(prod), 1, archivo) == 1)
    {
        mostrarProducto(&prod);
    }
    fclose(archivo);
    return TODO_OK;
}
