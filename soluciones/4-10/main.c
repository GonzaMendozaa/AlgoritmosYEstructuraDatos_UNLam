/* ------------------------------------------------------------------------
 *  main.c     Ejercicio 4.10 - filter: devuelve una lista NUEVA con los
 *             elementos que cumplen el criterio. La original no cambia.
 *  Entrada: enteros hasta el fin de la entrada.
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include "lista.h"

int filter(const tLista *p, tLista *res, int (*cumple)(const void *));
int esPar(const void *d);
int esPositivo(const void *d);
int esMultiploDe3(const void *d);
void mostrarEntero(const void *d);
void probar(const tLista *numeros, const char *titulo, int (*cumple)(const void *));

int main(void)
{
    tLista  numeros;
    int     num;

    crearLista(&numeros);
    while(scanf("%d", &num) == 1)
    {
        ponerAlFinal(&numeros, &num, sizeof(num));
    }
    printf("original:        ");
    mostrarLista(&numeros, mostrarEntero);
    printf("\n");
    probar(&numeros, "pares:          ", esPar);
    probar(&numeros, "positivos:      ", esPositivo);
    probar(&numeros, "multiplos de 3: ", esMultiploDe3);
    printf("original sin cambios: ");
    mostrarLista(&numeros, mostrarEntero);
    printf("\n");
    vaciarLista(&numeros);
    return 0;
}

void probar(const tLista *numeros, const char *titulo, int (*cumple)(const void *))
{
    tLista  res;
    int     cant;

    crearLista(&res);
    filter(numeros, &res, cumple);
    printf("%s", titulo);
    cant = mostrarLista(&res, mostrarEntero);
    printf("(%d)\n", cant);
    vaciarLista(&res);
}

/* Copia a res (al final, conservando el orden) cada elemento que cumple.
   Cada nodo nuevo tiene su propia copia: liberar res no afecta a p. */
int filter(const tLista *p, tLista *res, int (*cumple)(const void *))
{
    tLista  *fin = res;

    while(*fin)
    {
        fin = &(*fin)->sig;
    }
    while(*p)
    {
        if(cumple((*p)->info))
        {
            if(!ponerAlFinal(fin, (*p)->info, (*p)->tamInfo))
            {
                vaciarLista(res);
                return SIN_MEM;
            }
            fin = &(*fin)->sig;
        }
        p = &(*p)->sig;
    }
    return TODO_BIEN;
}

int esPar(const void *d)
{
    return *(const int *)d % 2 == 0;
}

int esPositivo(const void *d)
{
    return *(const int *)d > 0;
}

int esMultiploDe3(const void *d)
{
    return *(const int *)d % 3 == 0;
}

void mostrarEntero(const void *d)
{
    if(d != NULL)
    {
        printf("%d ", *(const int *)d);
    }
}
