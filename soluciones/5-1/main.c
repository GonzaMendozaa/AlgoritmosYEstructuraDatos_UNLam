/* ------------------------------------------------------------------------
 *  main.c     Ejercicio 5.1 - potencia recursiva
 *             Lee pares "base exponente" hasta fin de archivo.
 *  Condición de corte: exponente 0 (b^0 = 1).
 *  Condiciones de borde: exponente negativo (b^-e = 1 / b^e) y 0 elevado
 *  a un exponente negativo, que no está definido.
 * ------------------------------------------------------------------------ */
#include <stdio.h>

#define TODO_OK         0
#define ERR_INDEFINIDO  1

double potenciaRec(double base, unsigned exp);
int potencia(double base, int exp, double *res);

int main(void)
{
    double  base,
            res;
    int     exp;

    while(scanf("%lf %d", &base, &exp) == 2)
    {
        if(potencia(base, exp, &res) == TODO_OK)
        {
            printf("%.4f ^ %d = %.4f\n", base, exp, res);
        }
        else
        {
            printf("%.4f ^ %d no esta definida\n", base, exp);
            fprintf(stderr, "ERROR - 0 elevado a un exponente negativo.\n");
        }
    }
    return 0;
}

/* Envoltura: resuelve los bordes y llama a la recursiva con exponente >= 0 */
int potencia(double base, int exp, double *res)
{
    if(exp >= 0)
    {
        *res = potenciaRec(base, (unsigned)exp);
        return TODO_OK;
    }
    if(base == 0)
    {
        return ERR_INDEFINIDO;
    }
    *res = 1 / potenciaRec(base, (unsigned)-exp);
    return TODO_OK;
}

double potenciaRec(double base, unsigned exp)
{
    if(exp == 0)
    {
        return 1;
    }
    return base * potenciaRec(base, exp - 1);
}
