/* ------------------------------------------------------------------------
 *  recursivas.c
 *  En todas: caso base la cadena vacía (*s == '\0'), y el caso recursivo
 *  trabaja con el primer carácter y llama con el resto (s + 1).
 *  La versión "inversa" es la misma función con la llamada ANTES de mostrar.
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include <string.h>
#include "recursivas.h"

static void prefijosRec(const char *s, int largo, int n);
static void prefijosInversoRec(const char *s, int n);

/* 0! = 1 y n! = n * (n - 1)!  (con long de 32 bits alcanza hasta 12!) */
unsigned long factorial(int n)
{
    if(n < 0)
    {
        return ERROR_FACT;
    }
    if(n == 0)
    {
        return 1UL;
    }
    return (unsigned long)n * factorial(n - 1);
}

void mostrarCaracteres(const char *s)
{
    if(*s == '\0')
    {
        return;
    }
    printf("'%c' ", *s);
    mostrarCaracteres(s + 1);
}

void mostrarCaracteresInverso(const char *s)
{
    if(*s == '\0')
    {
        return;
    }
    mostrarCaracteresInverso(s + 1);
    printf("'%c' ", *s);
}

/* Hola, ola, la, a: cada llamada muestra desde s hasta el final */
void mostrarSufijos(const char *s)
{
    if(*s == '\0')
    {
        return;
    }
    printf("%s\n", s);
    mostrarSufijos(s + 1);
}

void mostrarSufijosInverso(const char *s)
{
    if(*s == '\0')
    {
        return;
    }
    mostrarSufijosInverso(s + 1);
    printf("%s\n", s);
}

/* H, Ho, Hol, Hola: envoltorio que arranca con 1 carácter */
void mostrarPrefijos(const char *s)
{
    prefijosRec(s, (int)strlen(s), 1);
}

static void prefijosRec(const char *s, int largo, int n)
{
    if(n > largo)
    {
        return;
    }
    printf("%.*s\n", n, s);
    prefijosRec(s, largo, n + 1);
}

/* Hola, Hol, Ho, H: envoltorio que arranca con la cadena entera */
void mostrarPrefijosInverso(const char *s)
{
    prefijosInversoRec(s, (int)strlen(s));
}

static void prefijosInversoRec(const char *s, int n)
{
    if(n == 0)
    {
        return;
    }
    printf("%.*s\n", n, s);
    prefijosInversoRec(s, n - 1);
}
