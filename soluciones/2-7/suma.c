/* ------------------------------------------------------------------------
 *  suma.c
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "pila.h"
#include "suma.h"

#define BASE    10

static int apilarDigitos(tPila *pila, const char *numero)
{
    char    digito;

    while(*numero != '\0')
    {
        digito = (char)(*numero - '0');
        if(!ponerEnPila(pila, &digito, sizeof(digito)))
        {
            return 0;
        }
        numero++;
    }
    return 1;
}

int leerNumero(char *numero, unsigned tamNumero)
{
    char    *fin;
    char    *c;

    if(fgets(numero, (int)tamNumero, stdin) == NULL)
    {
        return 0;
    }
    fin = strchr(numero, '\n');
    if(fin != NULL)
    {
        *fin = '\0';
    }
    if(*numero == '\0')
    {
        return 0;
    }
    for(c = numero; *c != '\0'; c++)
    {
        if(!isdigit((unsigned char)*c))
        {
            fprintf(stderr, "\"%s\" no es un entero no negativo.\n", numero);
            return 0;
        }
    }
    return 1;
}

int sumarConPilas(const char *numero1, const char *numero2, char *resultado, unsigned tamResultado)
{
    tPila       pila1;
    tPila       pila2;
    tPila       pilaResultado;
    char        digito1;
    char        digito2;
    char        digitoSuma;
    int         acarreo = 0;
    int         hay1;
    int         hay2;
    unsigned    largo = 0;
    int         estado = SUMA_OK;

    crearPila(&pila1);
    crearPila(&pila2);
    crearPila(&pilaResultado);
    if(!apilarDigitos(&pila1, numero1) || !apilarDigitos(&pila2, numero2))
    {
        estado = SUMA_SIN_MEMORIA;
    }
    /* Se usa | y no || para que siempre se intente sacar de las dos pilas. */
    while(estado == SUMA_OK &&
          ((hay1 = sacarDePila(&pila1, &digito1, sizeof(digito1))) |
           (hay2 = sacarDePila(&pila2, &digito2, sizeof(digito2))) | acarreo))
    {
        acarreo += (hay1 ? digito1 : 0) + (hay2 ? digito2 : 0);
        digitoSuma = (char)(acarreo % BASE);
        acarreo /= BASE;
        if(!ponerEnPila(&pilaResultado, &digitoSuma, sizeof(digitoSuma)))
        {
            estado = SUMA_SIN_MEMORIA;
        }
    }
    while(estado == SUMA_OK && sacarDePila(&pilaResultado, &digitoSuma, sizeof(digitoSuma)))
    {
        if(largo + 1 >= tamResultado)
        {
            estado = SUMA_NO_ENTRA;
        }
        else
        {
            resultado[largo] = (char)('0' + digitoSuma);
            largo++;
        }
    }
    resultado[largo] = '\0';
    vaciarPila(&pila1);
    vaciarPila(&pila2);
    vaciarPila(&pilaResultado);
    return estado;
}
