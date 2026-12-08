/* ------------------------------------------------------------------------
 *  main.c     Ejercicio 3.4 - archivo "datos" + menú, con COLA DINÁMICA
 *             Mismo main que la 3.3: solo cambia la implementación de cola.h.
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include "cola.h"
#include "producto.h"

#define NOMBRE_ARCHIVO      "datos"
#define TAM_OPCION          20

#define OPC_CARGAR          1
#define OPC_VER_PRIMERO     2
#define OPC_SACAR           3
#define OPC_SALIR           0

int cargarDesdeArchivo(tCola *cola, const char *nombre);
int guardarEnArchivo(tCola *cola, const char *nombre);
int elegirOpcion(void);
void opcionCargar(tCola *cola);
void opcionVerPrimero(const tCola *cola);
void opcionSacar(tCola *cola);

int main(void)
{
    tCola   cola;
    int     opcion;
    int     cantidad;

    crearCola(&cola);
    cantidad = cargarDesdeArchivo(&cola, NOMBRE_ARCHIVO);
    printf("Se cargaron %d productos desde \"%s\".\n", cantidad, NOMBRE_ARCHIVO);

    do
    {
        opcion = elegirOpcion();
        switch(opcion)
        {
            case OPC_CARGAR:
                opcionCargar(&cola);
                break;
            case OPC_VER_PRIMERO:
                opcionVerPrimero(&cola);
                break;
            case OPC_SACAR:
                opcionSacar(&cola);
                break;
            case OPC_SALIR:
                break;
            default:
                fprintf(stderr, "Opcion invalida.\n");
        }
    } while(opcion != OPC_SALIR);

    cantidad = guardarEnArchivo(&cola, NOMBRE_ARCHIVO);
    if(cantidad == 0)
    {
        remove(NOMBRE_ARCHIVO);
        puts("La cola quedo vacia: no se deja archivo.");
    }
    else
    {
        printf("Se guardaron %d productos en \"%s\".\n", cantidad, NOMBRE_ARCHIVO);
    }
    return 0;
}

int cargarDesdeArchivo(tCola *cola, const char *nombre)
{
    FILE        *archivo = fopen(nombre, "rb");
    tProducto   prod;
    int         cantidad = 0;

    if(archivo == NULL)
    {
        return 0;
    }
    while(fread(&prod, sizeof(prod), 1, archivo) == 1 && ponerEnCola(cola, &prod, sizeof(prod)))
    {
        cantidad++;
    }
    fclose(archivo);
    return cantidad;
}

/*
 * A diferencia de la pila, no hace falta una estructura auxiliar: la cola sale
 * en el mismo orden en que entró, así que el archivo queda del primero al último
 * y en la próxima ejecución la cola se reconstruye igual.
 */
int guardarEnArchivo(tCola *cola, const char *nombre)
{
    FILE        *archivo;
    tProducto   prod;
    int         cantidad = 0;

    if(colaVacia(cola))
    {
        return 0;
    }
    archivo = fopen(nombre, "wb");
    if(archivo == NULL)
    {
        fprintf(stderr, "No se pudo abrir \"%s\" para escribir.\n", nombre);
        vaciarCola(cola);
        return 0;
    }
    while(sacarDeCola(cola, &prod, sizeof(prod)))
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

    printf("\n%d - Cargar producto\n%d - Ver primero\n%d - Sacar de la cola\n%d - Salir\nOpcion: ",
           OPC_CARGAR, OPC_VER_PRIMERO, OPC_SACAR, OPC_SALIR);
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

void opcionCargar(tCola *cola)
{
    tProducto   prod;
    int         resultado;

    puts("codigo|descripcion|proveedor|dd/mm/aaaa|dd/mm/aaaa|cantidad|precioCompra|precioVenta");
    resultado = ingresarProducto(stdin, &prod);
    if(resultado != PROD_OK)
    {
        fprintf(stderr, "Producto invalido.\n");
    }
    else if(colaLlena(cola, sizeof(prod)) || !ponerEnCola(cola, &prod, sizeof(prod)))
    {
        fprintf(stderr, "La cola esta llena.\n");
    }
    else
    {
        puts("Producto encolado.");
    }
}

void opcionVerPrimero(const tCola *cola)
{
    tProducto   prod;

    if(verPrimeroCola(cola, &prod, sizeof(prod)))
    {
        mostrarProducto(NULL);
        mostrarProducto(&prod);
    }
    else
    {
        puts("La cola esta vacia.");
    }
}

void opcionSacar(tCola *cola)
{
    tProducto   prod;

    if(sacarDeCola(cola, &prod, sizeof(prod)))
    {
        puts("Se saco:");
        mostrarProducto(NULL);
        mostrarProducto(&prod);
    }
    else
    {
        puts("La cola esta vacia.");
    }
}
