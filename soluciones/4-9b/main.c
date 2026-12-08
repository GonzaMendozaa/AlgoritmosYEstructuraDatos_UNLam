/* ------------------------------------------------------------------------
 *  main.c     Ejercicio 4.9 (reduce) - reduce la lista a un único valor
 *             aplicando una función de a pares, de izquierda a derecha:
 *             [1, 2, 3, 4] con sumar -> ((1 + 2) + 3) + 4 = 10.
 *             Como pide el enunciado, el resultado vuelve en una lista NUEVA
 *             (de un solo elemento; vacía si la lista original está vacía).
 *  Entrada: enteros hasta el fin de la entrada.
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include "lista.h"

int reduce(const tLista *p, tLista *res, void (*funcion)(void *, const void *));
void sumar(void *acum, const void *elem);
void multiplicar(void *acum, const void *elem);
void mayor(void *acum, const void *elem);
void restar(void *acum, const void *elem);
void probar(const tLista *numeros, const char *titulo, void (*funcion)(void *, const void *));
void mostrarEntero(const void *d);

int main(void)
{
    tLista  numeros;
    int     num;

    crearLista(&numeros);
    while(scanf("%d", &num) == 1)
    {
        ponerAlFinal(&numeros, &num, sizeof(num));
    }
    printf("lista: ");
    mostrarLista(&numeros, mostrarEntero);
    printf("\n");
    probar(&numeros, "sumar", sumar);
    probar(&numeros, "multiplicar", multiplicar);
    probar(&numeros, "mayor", mayor);
    probar(&numeros, "restar (((a - b) - c) - ...)", restar);
    vaciarLista(&numeros);
    return 0;
}

void probar(const tLista *numeros, const char *titulo, void (*funcion)(void *, const void *))
{
    tLista  res;
    int     resultado;

    crearLista(&res);
    reduce(numeros, &res, funcion);
    if(sacarPrimeroLista(&res, &resultado, sizeof(resultado)))
    {
        printf("reduce %s: %d\n", titulo, resultado);
    }
    else
    {
        printf("reduce %s: lista vacia, no hay resultado\n", titulo);
    }
}

/* El acumulador arranca con una copia del primer elemento y la función lo
   combina con cada uno de los siguientes. */
int reduce(const tLista *p, tLista *res, void (*funcion)(void *, const void *))
{
    void        *acum;
    unsigned     tam;

    if(*p == NULL)
    {
        return TODO_BIEN;
    }
    tam = (*p)->tamInfo;
    if((acum = malloc(tam)) == NULL)
    {
        return SIN_MEM;
    }
    memcpy(acum, (*p)->info, tam);
    p = &(*p)->sig;
    while(*p)
    {
        funcion(acum, (*p)->info);
        p = &(*p)->sig;
    }
    if(!ponerAlFinal(res, acum, tam))
    {
        free(acum);
        return SIN_MEM;
    }
    free(acum);
    return TODO_BIEN;
}

void sumar(void *acum, const void *elem)
{
    *(int *)acum += *(const int *)elem;
}

void multiplicar(void *acum, const void *elem)
{
    *(int *)acum *= *(const int *)elem;
}

void mayor(void *acum, const void *elem)
{
    if(*(const int *)elem > *(int *)acum)
    {
        *(int *)acum = *(const int *)elem;
    }
}

void restar(void *acum, const void *elem)
{
    *(int *)acum -= *(const int *)elem;
}

void mostrarEntero(const void *d)
{
    if(d != NULL)
    {
        printf("%d ", *(const int *)d);
    }
}
