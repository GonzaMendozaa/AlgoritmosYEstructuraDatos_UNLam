/* ------------------------------------------------------------------------
 *  main.c     Ejercicio 5.2 - producto de dos enteros por sumas sucesivas
 *             Lee pares "a b" hasta fin de archivo.
 *  Condición de corte: b == 0 (a * 0 = 0).
 *  Condiciones de borde: b negativo (a * b = -(a * -b)). Para hacer menos
 *  llamadas, la envoltura deja como segundo factor el de menor valor absoluto.
 * ------------------------------------------------------------------------ */
#include <stdio.h>

long productoRec(long a, long b);
long producto(long a, long b);
long valorAbsoluto(long x);

int main(void)
{
    long    a,
            b,
            res;

    while(scanf("%ld %ld", &a, &b) == 2)
    {
        res = producto(a, b);
        printf("%ld * %ld = %ld\n", a, b, res);
    }
    return 0;
}

long valorAbsoluto(long x)
{
    if(x < 0)
    {
        return -x;
    }
    return x;
}

/* Envoltura */
long producto(long a, long b)
{
    long    aux;

    if(valorAbsoluto(b) > valorAbsoluto(a))
    {
        aux = a;
        a = b;
        b = aux;
    }
    if(b < 0)
    {
        return -productoRec(a, -b);
    }
    return productoRec(a, b);
}

/* b >= 0 */
long productoRec(long a, long b)
{
    if(b == 0)
    {
        return 0;
    }
    return a + productoRec(a, b - 1);
}
