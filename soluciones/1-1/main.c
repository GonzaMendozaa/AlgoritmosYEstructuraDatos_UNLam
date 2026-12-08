/* ------------------------------------------------------------------------
 *  main.c     Ejercicio 1.1 - dos TDA nuevos: FRACCION y HORA
 *             El main solo usa las primitivas: no toca num, den ni segundos.
 *  Entrada (una operación por línea):
 *      1 a b c d       fracciones a/b y c/d
 *      2 hh mm ss seg  hora hh:mm:ss y segundos a sumarle
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include "fraccion.h"
#include "hora.h"

#define OP_FRACCION 1
#define OP_HORA     2

void probarFracciones(int a, int b, int c, int d);
void probarHora(int hh, int mm, int ss, long seg);

int main(void)
{
    int     tipo;
    int     a, b, c, d;
    long    seg;

    while(scanf("%d", &tipo) == 1)
    {
        if(tipo == OP_FRACCION && scanf("%d %d %d %d", &a, &b, &c, &d) == 4)
        {
            probarFracciones(a, b, c, d);
        }
        else if(tipo == OP_HORA && scanf("%d %d %d %ld", &a, &b, &c, &seg) == 4)
        {
            probarHora(a, b, c, seg);
        }
        else
        {
            fprintf(stderr, "ERROR - linea con formato invalido.\n");
            return 1;
        }
    }
    return 0;
}

void probarFracciones(int a, int b, int c, int d)
{
    tFraccion   x, y, res;
    int         cmp;

    if(crearFraccion(&x, a, b) != TODO_OK || crearFraccion(&y, c, d) != TODO_OK)
    {
        printf("%d/%d y %d/%d: denominador cero, no se crea la fraccion\n", a, b, c, d);
        return;
    }
    mostrarFraccion(&x);
    printf(" y ");
    mostrarFraccion(&y);
    sumarFracciones(&x, &y, &res);
    printf(": suma ");
    mostrarFraccion(&res);
    multiplicarFracciones(&x, &y, &res);
    printf(", producto ");
    mostrarFraccion(&res);
    cmp = compararFracciones(&x, &y);
    printf(", la primera es %s\n", cmp < 0 ? "menor" : cmp > 0 ? "mayor" : "igual");
}

void probarHora(int hh, int mm, int ss, long seg)
{
    tHora   ini, fin;

    if(crearHora(&ini, hh, mm, ss) != TODO_OK)
    {
        printf("%d:%d:%d: hora invalida\n", hh, mm, ss);
        return;
    }
    fin = ini;
    sumarSegundos(&fin, seg);
    mostrarHora(&ini);
    printf(" + %ld s = ", seg);
    mostrarHora(&fin);
    printf(" (de una a otra pasan %ld s)\n", diferenciaHoras(&ini, &fin));
}
