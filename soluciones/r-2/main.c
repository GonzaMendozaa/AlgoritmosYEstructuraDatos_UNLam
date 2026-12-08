/* ------------------------------------------------------------------------
 *  main.c     Repaso 2 - calcular(op1, op2, &res, funcion)
 *  Entrada: líneas "op1 codigo op2" con codigo 1 suma, 2 resta,
 *           3 multiplicación, 4 división (otro código: operación inválida).
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include "calculo.h"

#define CANT_OPERACIONES 4

int main(void)
{
    tOperacion  operaciones[CANT_OPERACIONES] = { sumar, restar, multiplicar, dividir };
    const char  simbolos[CANT_OPERACIONES] = { '+', '-', '*', '/' };
    double      a, b, res;
    int         cod;
    int         rc;
    tOperacion  elegida;

    while(scanf("%lf %d %lf", &a, &cod, &b) == 3)
    {
        elegida = (cod >= 1 && cod <= CANT_OPERACIONES) ? operaciones[cod - 1] : NULL;
        rc = calcular(a, b, &res, elegida);
        if(rc == TODO_OK)
        {
            printf("%.2f %c %.2f = %.2f\n", a, simbolos[cod - 1], b, res);
        }
        else if(rc == ERR_DIV_CERO)
        {
            printf("%.2f / %.2f: no se puede dividir por cero\n", a, b);
        }
        else
        {
            printf("codigo %d: operacion invalida\n", cod);
        }
    }
    return 0;
}
