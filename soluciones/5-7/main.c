/* ------------------------------------------------------------------------
 *  main.c     Ejercicio 5.7 - bsearch recursiva
 *             Misma firma que bsearch de <stdlib.h>: busca key en un vector
 *             ordenado de nitems elementos de size bytes.
 *  Condición de corte: nitems == 0 (no está) o el elemento del medio es
 *  igual a key (está). Si no, se sigue en la mitad que corresponde.
 *  Entrada: "1 <entero>" busca en el vector de enteros, "2 <nombre>" en el
 *  de nombres.
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include <string.h>

#define TAM_NOMBRE  21
#define BUSCA_NUM   1
#define BUSCA_NOM   2

void *bsearchRec(const void *key, const void *base, size_t nitems, size_t size,
                 int (*compar)(const void *, const void *));
int compararEnteros(const void *a, const void *b);
int compararNombres(const void *a, const void *b);

int main(void)
{
    int     numeros[] = {3, 8, 15, 16, 23, 42, 57, 61, 77, 90};
    char    nombres[][TAM_NOMBRE] = {"Ana", "Bruno", "Carla", "Diego", "Elena",
                                     "Facundo", "Gina"};
    int     cantNum = sizeof(numeros) / sizeof(numeros[0]);
    int     cantNom = sizeof(nombres) / sizeof(nombres[0]);
    int     opcion,
            num;
    char    nombre[TAM_NOMBRE];
    int    *encNum;
    char   *encNom;

    while(scanf("%d", &opcion) == 1)
    {
        if(opcion == BUSCA_NUM && scanf("%d", &num) == 1)
        {
            encNum = (int *)bsearchRec(&num, numeros, cantNum, sizeof(int), compararEnteros);
            if(encNum)
            {
                printf("%d: esta en la posicion %d\n", num, (int)(encNum - numeros));
            }
            else
            {
                printf("%d: no esta\n", num);
            }
        }
        else if(opcion == BUSCA_NOM && scanf("%20s", nombre) == 1)
        {
            encNom = (char *)bsearchRec(nombre, nombres, cantNom, TAM_NOMBRE, compararNombres);
            if(encNom)
            {
                printf("%s: esta en la posicion %d\n", nombre, (int)((encNom - nombres[0]) / TAM_NOMBRE));
            }
            else
            {
                printf("%s: no esta\n", nombre);
            }
        }
        else
        {
            fprintf(stderr, "ERROR - opcion invalida.\n");
            return 1;
        }
    }
    return 0;
}

void *bsearchRec(const void *key, const void *base, size_t nitems, size_t size,
                 int (*compar)(const void *, const void *))
{
    size_t       medio;
    const char  *elem;
    int          cmp;

    if(nitems == 0)
    {
        return NULL;
    }
    medio = nitems / 2;
    elem = (const char *)base + medio * size;
    cmp = compar(key, elem);
    if(cmp == 0)
    {
        return (void *)elem;
    }
    if(cmp < 0)
    {
        return bsearchRec(key, base, medio, size, compar);
    }
    return bsearchRec(key, elem + size, nitems - medio - 1, size, compar);
}

int compararEnteros(const void *a, const void *b)
{
    return *(const int *)a - *(const int *)b;
}

int compararNombres(const void *a, const void *b)
{
    return strcmp((const char *)a, (const char *)b);
}
