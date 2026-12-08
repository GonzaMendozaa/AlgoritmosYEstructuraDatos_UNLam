/* ------------------------------------------------------------------------
 *  main.c     Ejercicio 6.5 - determinarTipoDeArbol
 *  Devuelve el tipo más específico: todo árbol completo es balanceado y
 *  todo balanceado es AVL, así que se pregunta de lo más exigente a lo
 *  menos exigente. Cada línea de la entrada es un árbol (una variante).
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include <stdlib.h>
#include "arbol.h"

#define TAM_LINEA       300

#define TIPO_COMPLETO   1
#define TIPO_BALANCEADO 2
#define TIPO_AVL        3
#define TIPO_OTRO       4

int determinarTipoDeArbol(const tArbolBinBusq *p);
const char *nombreDeTipo(int tipo);
int cargarLinea(tArbolBinBusq *p, char *linea);
int compararEnteros(const void *a, const void *b);
void mostrarConForma(void *info, unsigned tam, unsigned nivel, void *params);

int main(void)
{
    tArbolBinBusq   arbol;
    char            linea[TAM_LINEA];
    int             cant;

    while(fgets(linea, TAM_LINEA, stdin))
    {
        crearArbolBinBusq(&arbol);
        cant = cargarLinea(&arbol, linea);
        printf("== %d nodos, altura %u\n", cant, alturaArbolBin(&arbol));
        recorrerEnOrdenInversoArbolBinBusq(&arbol, NULL, mostrarConForma);
        printf("Tipo: %s\n", nombreDeTipo(determinarTipoDeArbol(&arbol)));
        vaciarArbolBin(&arbol);
    }
    return 0;
}

int determinarTipoDeArbol(const tArbolBinBusq *p)
{
    if(esCompletoArbolBin(p))
    {
        return TIPO_COMPLETO;
    }
    if(esBalanceadoArbolBin(p))
    {
        return TIPO_BALANCEADO;
    }
    if(esAVLArbolBin(p))
    {
        return TIPO_AVL;
    }
    return TIPO_OTRO;
}

const char *nombreDeTipo(int tipo)
{
    switch(tipo)
    {
        case TIPO_COMPLETO:
            return "Completo";
        case TIPO_BALANCEADO:
            return "Balanceado";
        case TIPO_AVL:
            return "AVL";
    }
    return "Otro";
}

int cargarLinea(tArbolBinBusq *p, char *linea)
{
    char    *fin;
    int      num,
             cant = 0;

    num = (int)strtol(linea, &fin, 10);
    while(fin != linea)
    {
        if(insertarArbolBinBusq(p, &num, sizeof(num), compararEnteros) == TODO_BIEN)
        {
            cant++;
        }
        linea = fin;
        num = (int)strtol(linea, &fin, 10);
    }
    return cant;
}

int compararEnteros(const void *a, const void *b)
{
    return *(const int *)a - *(const int *)b;
}

void mostrarConForma(void *info, unsigned tam, unsigned nivel, void *params)
{
    printf("%*s-%d-\n", (int)(nivel * 3), "", *(int *)info);
}
