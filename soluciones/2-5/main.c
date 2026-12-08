/* ------------------------------------------------------------------------
 *  main.c     Ejercicio 2.5 - archivo "datos" + menú, con PILA DINÁMICA
 *             Mismo main que la 2.4: solo cambia la implementación de pila.h.
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include "pila.h"
#include "producto.h"

#define NOMBRE_ARCHIVO      "datos"
#define TAM_OPCION          20

#define OPC_CARGAR          1
#define OPC_VER_TOPE        2
#define OPC_SACAR           3
#define OPC_SALIR           0

int cargarDesdeArchivo(tPila *pila, const char *nombre);
int guardarEnArchivo(tPila *pila, const char *nombre);
int elegirOpcion(void);
void opcionCargar(tPila *pila);
void opcionVerTope(const tPila *pila);
void opcionSacar(tPila *pila);

int main(void)
{
    tPila   pila;
    int     opcion;
    int     cantidad;

    crearPila(&pila);
    cantidad = cargarDesdeArchivo(&pila, NOMBRE_ARCHIVO);
    printf("Se cargaron %d productos desde \"%s\".\n", cantidad, NOMBRE_ARCHIVO);

    do
    {
        opcion = elegirOpcion();
        switch(opcion)
        {
            case OPC_CARGAR:
                opcionCargar(&pila);
                break;
            case OPC_VER_TOPE:
                opcionVerTope(&pila);
                break;
            case OPC_SACAR:
                opcionSacar(&pila);
                break;
            case OPC_SALIR:
                break;
            default:
                fprintf(stderr, "Opcion invalida.\n");
        }
    } while(opcion != OPC_SALIR);

    cantidad = guardarEnArchivo(&pila, NOMBRE_ARCHIVO);
    if(cantidad == 0)
    {
        remove(NOMBRE_ARCHIVO);
        puts("La pila quedo vacia: no se deja archivo.");
    }
    else
    {
        printf("Se guardaron %d productos en \"%s\".\n", cantidad, NOMBRE_ARCHIVO);
    }
    return 0;
}

int cargarDesdeArchivo(tPila *pila, const char *nombre)
{
    FILE        *archivo = fopen(nombre, "rb");
    tProducto   prod;
    int         cantidad = 0;

    if(archivo == NULL)
    {
        return 0;
    }
    while(fread(&prod, sizeof(prod), 1, archivo) == 1 && ponerEnPila(pila, &prod, sizeof(prod)))
    {
        cantidad++;
    }
    fclose(archivo);
    return cantidad;
}

/*
 * Pasa la pila a una auxiliar (queda invertida) y de ahí al archivo:
 * así el archivo queda del fondo al tope y al volver a cargarlo
 * la pila se reconstruye en el mismo orden.
 */
int guardarEnArchivo(tPila *pila, const char *nombre)
{
    FILE        *archivo;
    tPila       auxiliar;
    tProducto   prod;
    int         cantidad = 0;

    if(pilaVacia(pila))
    {
        return 0;
    }
    archivo = fopen(nombre, "wb");
    if(archivo == NULL)
    {
        fprintf(stderr, "No se pudo abrir \"%s\" para escribir.\n", nombre);
        vaciarPila(pila);
        return 0;
    }
    crearPila(&auxiliar);
    while(sacarDePila(pila, &prod, sizeof(prod)))
    {
        ponerEnPila(&auxiliar, &prod, sizeof(prod));
    }
    while(sacarDePila(&auxiliar, &prod, sizeof(prod)))
    {
        fwrite(&prod, sizeof(prod), 1, archivo);
        cantidad++;
    }
    fclose(archivo);
    return cantidad;
}

int elegirOpcion(void)
{
    char    linea[TAM_OPCION];
    int     opcion;

    printf("\n%d - Cargar producto\n%d - Ver tope\n%d - Sacar de la pila\n%d - Salir\nOpcion: ",
           OPC_CARGAR, OPC_VER_TOPE, OPC_SACAR, OPC_SALIR);
    if(fgets(linea, sizeof(linea), stdin) == NULL)
    {
        return OPC_SALIR;
    }
    if(sscanf(linea, "%d", &opcion) != 1)
    {
        return -1;
    }
    puts("");
    return opcion;
}

void opcionCargar(tPila *pila)
{
    tProducto   prod;
    int         resultado;

    puts("codigo|descripcion|proveedor|dd/mm/aaaa|dd/mm/aaaa|cantidad|precioCompra|precioVenta");
    resultado = ingresarProducto(stdin, &prod);
    if(resultado != PROD_OK)
    {
        fprintf(stderr, "Producto invalido.\n");
    }
    else if(pilaLlena(pila, sizeof(prod)) || !ponerEnPila(pila, &prod, sizeof(prod)))
    {
        fprintf(stderr, "La pila esta llena.\n");
    }
    else
    {
        puts("Producto apilado.");
    }
}

void opcionVerTope(const tPila *pila)
{
    tProducto   prod;

    if(verTope(pila, &prod, sizeof(prod)))
    {
        mostrarProducto(NULL);
        mostrarProducto(&prod);
    }
    else
    {
        puts("La pila esta vacia.");
    }
}

void opcionSacar(tPila *pila)
{
    tProducto   prod;

    if(sacarDePila(pila, &prod, sizeof(prod)))
    {
        puts("Se saco:");
        mostrarProducto(NULL);
        mostrarProducto(&prod);
    }
    else
    {
        puts("La pila esta vacia.");
    }
}
