/* ------------------------------------------------------------------------
 *  calculo.c
 * ------------------------------------------------------------------------ */
#include <stddef.h>
#include "calculo.h"

int calcular(double op1, double op2, double *res, tOperacion operacion)
{
    if(operacion == NULL || res == NULL)
    {
        return ERR_OPERACION;
    }
    return operacion(op1, op2, res);
}

int sumar(double a, double b, double *res)
{
    *res = a + b;
    return TODO_OK;
}

int restar(double a, double b, double *res)
{
    *res = a - b;
    return TODO_OK;
}

int multiplicar(double a, double b, double *res)
{
    *res = a * b;
    return TODO_OK;
}

int dividir(double a, double b, double *res)
{
    if(b == 0)
    {
        return ERR_DIV_CERO;
    }
    *res = a / b;
    return TODO_OK;
}
