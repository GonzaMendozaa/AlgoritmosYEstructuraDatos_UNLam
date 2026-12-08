/* ------------------------------------------------------------------------
 *  fraccion.c     primitivas del TDA FRACCION
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include "fraccion.h"

static int mcd(int a, int b);
static void simplificar(tFraccion *f);

int crearFraccion(tFraccion *f, int num, int den)
{
    if(den == 0)
    {
        return ERR_DENOMINADOR;
    }
    f->num = num;
    f->den = den;
    simplificar(f);
    return TODO_OK;
}

void sumarFracciones(const tFraccion *a, const tFraccion *b, tFraccion *res)
{
    res->num = a->num * b->den + b->num * a->den;
    res->den = a->den * b->den;
    simplificar(res);
}

void multiplicarFracciones(const tFraccion *a, const tFraccion *b, tFraccion *res)
{
    res->num = a->num * b->num;
    res->den = a->den * b->den;
    simplificar(res);
}

/* < 0 si a < b, 0 si son iguales, > 0 si a > b (los den son positivos) */
int compararFracciones(const tFraccion *a, const tFraccion *b)
{
    return a->num * b->den - b->num * a->den;
}

void mostrarFraccion(const tFraccion *f)
{
    if(f->den == 1)
    {
        printf("%d", f->num);
    }
    else
    {
        printf("%d/%d", f->num, f->den);
    }
}

static int mcd(int a, int b)
{
    int resto;

    if(a < 0)
    {
        a = -a;
    }
    while(b != 0)
    {
        resto = a % b;
        a = b;
        b = resto;
    }
    return a == 0 ? 1 : a;
}

static void simplificar(tFraccion *f)
{
    int divisor;

    if(f->den < 0)
    {
        f->num = -f->num;
        f->den = -f->den;
    }
    divisor = mcd(f->num, f->den);
    f->num /= divisor;
    f->den /= divisor;
}
