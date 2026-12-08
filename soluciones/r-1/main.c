/* ------------------------------------------------------------------------
 *  main.c     Repaso 1 - prueba del TDA VECTOR (estático o dinámico)
 *  Entrada: capacidad y una lista de órdenes, una por línea:
 *      1 x   insertar x en orden      2 p   ver la posición p
 *      3 p   eliminar la posición p   4     mostrar
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include "vector.h"

#define OP_INSERTAR 1
#define OP_VER      2
#define OP_ELIMINAR 3
#define OP_MOSTRAR  4

void mostrar(const tVector *v);

int main(void)
{
    tVector v;
    int     capacidad;
    int     op;
    int     x;
    int     elem;

    if(scanf("%d", &capacidad) != 1)
    {
        fprintf(stderr, "ERROR - falta la capacidad.\n");
        return 1;
    }
    if(!crearVector(&v, capacidad))
    {
        printf("crearVector(%d): no se pudo crear\n", capacidad);
        return 0;
    }
    printf("crearVector(%d): vacio %d, lleno %d\n", capacidad, vectorVacio(&v), vectorLleno(&v));
    while(scanf("%d", &op) == 1)
    {
        if(op == OP_MOSTRAR)
        {
            mostrar(&v);
        }
        else if(scanf("%d", &x) != 1)
        {
            fprintf(stderr, "ERROR - falta el argumento de la orden %d.\n", op);
        }
        else if(op == OP_INSERTAR)
        {
            printf("insertar %d: %s\n", x, insertarEnOrden(&v, x) == VERDADERO ? "ok" : "vector lleno");
        }
        else if(op == OP_VER)
        {
            if(verElemento(&v, x, &elem) == VERDADERO)
            {
                printf("ver [%d]: %d\n", x, elem);
            }
            else
            {
                printf("ver [%d]: posicion invalida\n", x);
            }
        }
        else if(op == OP_ELIMINAR)
        {
            if(eliminarElemento(&v, x, &elem) == VERDADERO)
            {
                printf("eliminar [%d]: salio %d\n", x, elem);
            }
            else
            {
                printf("eliminar [%d]: posicion invalida\n", x);
            }
        }
    }
    destruirVector(&v);
    printf("destruirVector: vacio %d\n", vectorVacio(&v));
    return 0;
}

void mostrar(const tVector *v)
{
    int i;
    int elem;

    printf("(%d) ", cantidadElementos(v));
    for(i = 0; i < cantidadElementos(v); i++)
    {
        verElemento(v, i, &elem);
        printf("%d ", elem);
    }
    printf("\n");
}
