/* ------------------------------------------------------------------------
 *  main.c     Ejercicio 3.2 - prueba de las primitivas de la COLA DINÁMICA
 *             Es el mismo main de la 3.1: solo cambia la implementación de cola.h.
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include "cola.h"
#include "producto.h"

int probarPonerEnCola(tCola *cola);
void probarVerPrimero(const tCola *cola);
void probarSacarDeCola(tCola *cola, int cantidad);
void probarVaciarCola(tCola *cola);
void probarLineasDeTexto(tCola *cola);

int main(void)
{
    tCola   cola;
    int     cantidad;

    crearCola(&cola);
    puts("== Cola vacia recien creada ==");
    printf("colaVacia: %d\n\n", colaVacia(&cola));

    cantidad = probarPonerEnCola(&cola);
    probarVerPrimero(&cola);
    probarSacarDeCola(&cola, cantidad - 2);
    probarVerPrimero(&cola);
    probarVaciarCola(&cola);
    probarLineasDeTexto(&cola);
    vaciarCola(&cola);
    return 0;
}

int probarPonerEnCola(tCola *cola)
{
    tProducto   prod;
    int         cantidad = 0;

    puts("== ponerEnCola (mientras no este llena) ==");
    mostrarProducto(NULL);
    while(!colaLlena(cola, sizeof(prod)) && ingresarProducto(&prod))
    {
        if(!ponerEnCola(cola, &prod, sizeof(prod)))
        {
            fprintf(stderr, "ERROR - inesperado - cola llena.\n");
        }
        mostrarProducto(&prod);
        cantidad++;
    }
    printf("Se encolaron %d productos.\n\n", cantidad);
    return cantidad;
}

void probarVerPrimero(const tCola *cola)
{
    tProducto   prod;

    puts("== verPrimeroCola ==");
    if(verPrimeroCola(cola, &prod, sizeof(prod)))
    {
        mostrarProducto(&prod);
    }
    else
    {
        puts("La cola esta vacia.");
    }
    puts("");
}

void probarSacarDeCola(tCola *cola, int cantidad)
{
    tProducto   prod;

    printf("== sacarDeCola (%d productos): salen en el mismo orden en que entraron ==\n", cantidad);
    while(cantidad > 0 && sacarDeCola(cola, &prod, sizeof(prod)))
    {
        mostrarProducto(&prod);
        cantidad--;
    }
    puts("");
}

void probarVaciarCola(tCola *cola)
{
    puts("== vaciarCola ==");
    vaciarCola(cola);
    if(!colaVacia(cola))
    {
        fprintf(stderr, "ERROR - la cola debia quedar vacia.\n");
    }
    else
    {
        puts("vaciarCola funciona: la cola quedo vacia.");
    }
    puts("");
}

void probarLineasDeTexto(tCola *cola)
{
    static const char   *lineas[] = { "primera linea", "segunda", "la tercera es mas larga" };
    char                linea[30];
    int                 i;

    puts("== La misma cola con datos de distinto tamano ==");
    for(i = 0; i < (int)(sizeof(lineas) / sizeof(lineas[0])); i++)
    {
        ponerEnCola(cola, lineas[i], strlen(lineas[i]) + 1);
    }
    while(sacarDeCola(cola, linea, sizeof(linea)))
    {
        printf("\"%s\"\n", linea);
    }
}
