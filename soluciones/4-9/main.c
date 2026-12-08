/* ------------------------------------------------------------------------
 *  main.c     Ejercicio 4.9 - map: aplica una función a cada elemento de una
 *             lista y devuelve una lista NUEVA con los resultados.
 *             La lista original no cambia. El resultado puede ser de otro tipo:
 *             por eso map recibe el tamaño de cada elemento transformado.
 *  Entrada: enteros hasta el fin de la entrada.
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include "lista.h"

#define TAM_TEXTO   12

typedef struct
{
    int     valor;
    char    paridad[TAM_TEXTO];
} tEtiqueta;

int map(const tLista *p, tLista *res, void (*funcion)(const void *, void *), unsigned tamRes);
void duplicar(const void *orig, void *dest);
void alCuadrado(const void *orig, void *dest);
void etiquetar(const void *orig, void *dest);
void mostrarEntero(const void *d);
void mostrarEtiqueta(const void *d);

int main(void)
{
    tLista  numeros;
    tLista  res;
    int     num;

    crearLista(&numeros);
    crearLista(&res);
    while(scanf("%d", &num) == 1)
    {
        ponerAlFinal(&numeros, &num, sizeof(num));
    }
    printf("original:      ");
    mostrarLista(&numeros, mostrarEntero);
    printf("\nmap duplicar:  ");
    map(&numeros, &res, duplicar, sizeof(int));
    mostrarLista(&res, mostrarEntero);
    vaciarLista(&res);
    printf("\nmap cuadrado:  ");
    map(&numeros, &res, alCuadrado, sizeof(int));
    mostrarLista(&res, mostrarEntero);
    vaciarLista(&res);
    printf("\nmap etiquetar (int -> tEtiqueta):\n");
    map(&numeros, &res, etiquetar, sizeof(tEtiqueta));
    mostrarLista(&res, mostrarEtiqueta);
    vaciarLista(&res);
    printf("original sin cambios: ");
    mostrarLista(&numeros, mostrarEntero);
    printf("\n");
    vaciarLista(&numeros);
    return 0;
}

/* Recorre p y pone al final de res el resultado de aplicar la función a cada
   elemento. Si falta memoria, res queda vacía y devuelve SIN_MEM. */
int map(const tLista *p, tLista *res, void (*funcion)(const void *, void *), unsigned tamRes)
{
    void    *dest;
    tLista  *fin = res;

    if((dest = malloc(tamRes)) == NULL)
    {
        return SIN_MEM;
    }
    while(*fin)
    {
        fin = &(*fin)->sig;     /* si res ya tenía elementos, se agrega después */
    }
    while(*p)
    {
        funcion((*p)->info, dest);
        if(!ponerAlFinal(fin, dest, tamRes))
        {
            free(dest);
            vaciarLista(res);
            return SIN_MEM;
        }
        fin = &(*fin)->sig;     /* así no se recorre res entera en cada inserción */
        p = &(*p)->sig;
    }
    free(dest);
    return TODO_BIEN;
}

void duplicar(const void *orig, void *dest)
{
    *(int *)dest = *(const int *)orig * 2;
}

void alCuadrado(const void *orig, void *dest)
{
    *(int *)dest = *(const int *)orig * *(const int *)orig;
}

void etiquetar(const void *orig, void *dest)
{
    tEtiqueta  *e = (tEtiqueta *)dest;

    e->valor = *(const int *)orig;
    strcpy(e->paridad, e->valor % 2 == 0 ? "par" : "impar");
}

void mostrarEntero(const void *d)
{
    if(d != NULL)
    {
        printf("%d ", *(const int *)d);
    }
}

void mostrarEtiqueta(const void *d)
{
    if(d != NULL)
    {
        printf("  %d es %s\n", ((const tEtiqueta *)d)->valor, ((const tEtiqueta *)d)->paridad);
    }
}
