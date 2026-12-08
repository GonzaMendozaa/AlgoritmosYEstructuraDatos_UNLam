/* ------------------------------------------------------------------------
 *  main.c     Ejercicio 1.5 - un árbol binario de búsqueda de enteros
 *  Entrada: enteros hasta fin de archivo (los repetidos no se insertan).
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include "arbol.h"

int compararEnteros(const void *a, const void *b);
void imprimir(void *info, unsigned tam, unsigned n);
void imprimirConForma(void *info, unsigned tam, unsigned n);

int main(void)
{
    tArbolBinBusq   arbol;
    int             num;
    int             rc;

    crearArbolBinBusq(&arbol);
    while(scanf("%d", &num) == 1)
    {
        rc = insertarArbolBinBusq(&arbol, &num, sizeof(num), compararEnteros);
        if(rc == CLA_DUP)
        {
            printf("%d ya esta en el arbol: no se inserta\n", num);
        }
        else if(rc == SIN_MEM)
        {
            fprintf(stderr, "ERROR - sin memoria.\n");
            vaciarArbolBinBusq(&arbol);
            return 1;
        }
    }
    printf("En orden:  ");
    recorrerEnOrdenArbolBinBusq(&arbol, 0, imprimir);
    printf("\nPre orden: ");
    recorrerPreOrdenArbolBinBusq(&arbol, 0, imprimir);
    printf("\nPos orden: ");
    recorrerPosOrdenArbolBinBusq(&arbol, 0, imprimir);
    printf("\nCon forma (girar la hoja 90 grados a la derecha):\n");
    recorrerEnOrdenInversoArbolBinBusq(&arbol, 0, imprimirConForma);
    vaciarArbolBinBusq(&arbol);
    printf("Arbol vaciado: %s\n", arbol == NULL ? "arbol == NULL" : "quedo algo");
    return 0;
}

int compararEnteros(const void *a, const void *b)
{
    return *(const int *)a - *(const int *)b;
}

void imprimir(void *info, unsigned tam, unsigned n)
{
    printf("-%d-", *(int *)info);
}

void imprimirConForma(void *info, unsigned tam, unsigned n)
{
    printf("%*s-%3d-\n", (int)(n * 3), "", *(int *)info);
}
