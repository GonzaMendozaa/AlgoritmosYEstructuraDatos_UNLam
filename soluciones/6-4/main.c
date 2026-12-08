/* ------------------------------------------------------------------------
 *  main.c     Ejercicio 6.4 - ¿el árbol es completo, balanceado o AVL?
 *  Cada línea de la entrada es un árbol: los enteros se insertan en ese
 *  orden. Se muestra la forma y el resultado de las tres funciones.
 *  - Completo: todos los niveles llenos (cantidad de nodos = 2^h - 1).
 *  - Balanceado: completo hasta el anteúltimo nivel (h - 2).
 *  - AVL: en todo nodo, las alturas de sus dos ramas difieren a lo sumo en 1.
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include <stdlib.h>
#include "arbol.h"

#define TAM_LINEA   300

int esCompleto(const tArbolBinBusq *p);
int esCompletoHastaNivel(const tArbolBinBusq *p, int nivel);
int esBalanceado(const tArbolBinBusq *p);
int esAVL(const tArbolBinBusq *p);
int esAVLCalculo(const tArbolBinBusq *p);
int cargarLinea(tArbolBinBusq *p, char *linea);
int compararEnteros(const void *a, const void *b);
void mostrarConForma(void *info, unsigned tam, unsigned nivel, void *params);

int main(void)
{
    tArbolBinBusq   arbol;
    char            linea[TAM_LINEA];
    int             n = 0,
                    cant;

    while(fgets(linea, TAM_LINEA, stdin))
    {
        crearArbolBinBusq(&arbol);
        n++;
        cant = cargarLinea(&arbol, linea);
        printf("== Arbol %d: %d nodos, altura %u\n", n, cant, alturaArbolBin(&arbol));
        recorrerEnOrdenInversoArbolBinBusq(&arbol, NULL, mostrarConForma);
        printf("Completo: %d  Balanceado: %d  AVL: %d\n", esCompleto(&arbol), esBalanceado(&arbol), esAVL(&arbol));
        vaciarArbolBin(&arbol);
    }
    return 0;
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

/* Hay nodo en todas las posiciones de los niveles 0 a 'nivel' */
int esCompletoHastaNivel(const tArbolBinBusq *p, int nivel)
{
    if(!*p)
    {
        return nivel < 0;
    }
    if(nivel == 0)
    {
        return 1;
    }
    return esCompletoHastaNivel(&(*p)->izq, nivel - 1) &&
           esCompletoHastaNivel(&(*p)->der, nivel - 1);
}

int esCompleto(const tArbolBinBusq *p)
{
    return esCompletoHastaNivel(p, (int)alturaArbolBin(p) - 1);
}

int esBalanceado(const tArbolBinBusq *p)
{
    return esCompletoHastaNivel(p, (int)alturaArbolBin(p) - 2);
}

/* Devuelve la altura si es AVL, o -1 si no lo es: un solo recorrido */
int esAVLCalculo(const tArbolBinBusq *p)
{
    int     hi,
            hd;

    if(!*p)
    {
        return 0;
    }
    hi = esAVLCalculo(&(*p)->izq);
    hd = esAVLCalculo(&(*p)->der);
    if(hi < 0 || hd < 0 || abs(hi - hd) > 1)
    {
        return -1;
    }
    return (hi > hd ? hi : hd) + 1;
}

int esAVL(const tArbolBinBusq *p)
{
    return esAVLCalculo(p) >= 0;
}

int compararEnteros(const void *a, const void *b)
{
    return *(const int *)a - *(const int *)b;
}

void mostrarConForma(void *info, unsigned tam, unsigned nivel, void *params)
{
    printf("%*s-%d-\n", (int)(nivel * 3), "", *(int *)info);
}
