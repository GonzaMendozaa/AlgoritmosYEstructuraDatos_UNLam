/* ------------------------------------------------------------------------
 *  main.c     Ejercicio 2.2 - prueba de las primitivas de la PILA DINÁMICA
 *             Es el mismo main de la 2.1: solo cambia la implementación de pila.h.
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include "pila.h"
#include "producto.h"

int probarPonerEnPila(tPila *pila);
void probarVerTope(const tPila *pila);
void probarSacarDePila(tPila *pila, int cantidad);
void probarVaciarPila(tPila *pila);
void probarLineasDeTexto(tPila *pila);

int main(void)
{
    tPila   pila;
    int     cantidad;

    crearPila(&pila);
    puts("== Pila vacia recien creada ==");
    printf("pilaVacia: %d\n\n", pilaVacia(&pila));

    cantidad = probarPonerEnPila(&pila);
    probarVerTope(&pila);
    probarSacarDePila(&pila, cantidad - 2);
    probarVerTope(&pila);
    probarVaciarPila(&pila);
    probarLineasDeTexto(&pila);
    vaciarPila(&pila);
    return 0;
}

int probarPonerEnPila(tPila *pila)
{
    tProducto   prod;
    int         cantidad = 0;

    puts("== ponerEnPila (mientras no este llena) ==");
    mostrarProducto(NULL);
    while(!pilaLlena(pila, sizeof(prod)) && ingresarProducto(&prod))
    {
        if(!ponerEnPila(pila, &prod, sizeof(prod)))
        {
            fprintf(stderr, "ERROR - inesperado - pila llena.\n");
        }
        mostrarProducto(&prod);
        cantidad++;
    }
    printf("Se apilaron %d productos.\n\n", cantidad);
    return cantidad;
}

void probarVerTope(const tPila *pila)
{
    tProducto   prod;

    puts("== verTope ==");
    if(verTope(pila, &prod, sizeof(prod)))
    {
        mostrarProducto(&prod);
    }
    else
    {
        puts("La pila esta vacia.");
    }
    puts("");
}

void probarSacarDePila(tPila *pila, int cantidad)
{
    tProducto   prod;

    printf("== sacarDePila (%d productos) ==\n", cantidad);
    while(cantidad > 0 && sacarDePila(pila, &prod, sizeof(prod)))
    {
        mostrarProducto(&prod);
        cantidad--;
    }
    puts("");
}

void probarVaciarPila(tPila *pila)
{
    puts("== vaciarPila ==");
    vaciarPila(pila);
    if(!pilaVacia(pila))
    {
        fprintf(stderr, "ERROR - la pila debia quedar vacia.\n");
    }
    else
    {
        puts("vaciarPila funciona: la pila quedo vacia.");
    }
    puts("");
}

void probarLineasDeTexto(tPila *pila)
{
    static const char   *lineas[] = { "primera linea", "segunda", "la tercera es mas larga" };
    char                linea[30];
    int                 i;

    puts("== La misma pila con datos de distinto tamano ==");
    for(i = 0; i < (int)(sizeof(lineas) / sizeof(lineas[0])); i++)
    {
        ponerEnPila(pila, lineas[i], strlen(lineas[i]) + 1);
    }
    while(sacarDePila(pila, linea, sizeof(linea)))
    {
        printf("\"%s\"\n", linea);
    }
}
