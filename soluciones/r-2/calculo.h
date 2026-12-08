/* ------------------------------------------------------------------------
 *  calculo.h     calcular con un puntero a función
 *  El resultado vuelve por un puntero: el retorno queda para avisar errores.
 * ------------------------------------------------------------------------ */
#ifndef CALCULO_H_
#define CALCULO_H_

#define TODO_OK         0
#define ERR_DIV_CERO    1
#define ERR_OPERACION   2

typedef int (*tOperacion)(double, double, double *);

int calcular(double op1, double op2, double *res, tOperacion operacion);

int sumar(double a, double b, double *res);
int restar(double a, double b, double *res);
int multiplicar(double a, double b, double *res);
int dividir(double a, double b, double *res);

#endif
