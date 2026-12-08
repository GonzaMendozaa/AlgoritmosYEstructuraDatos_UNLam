/* ------------------------------------------------------------------------
 *  main.c     Ejercicio 5.6 - ¿la cadena es un palíndromo?
 *             Lee líneas hasta fin de archivo.
 *  Se ignoran los caracteres que no son letras ni dígitos y la diferencia
 *  entre mayúsculas y minúsculas ("Anita, lava la tina").
 *  Condición de corte: los punteros se cruzan o se encuentran (quedan 0 o
 *  1 caracteres): es palíndromo. También corta si los extremos difieren.
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define TAM_LINEA   201
#define ES_PALIN    1
#define NO_ES_PALIN 0

int esPalindromoRec(const char *ini, const char *fin);
int esPalindromo(const char *cad);

int main(void)
{
    char    linea[TAM_LINEA];
    char   *salto;

    while(fgets(linea, TAM_LINEA, stdin))
    {
        salto = strchr(linea, '\n');
        if(salto)
        {
            *salto = '\0';
        }
        printf("\"%s\": %s\n", linea, esPalindromo(linea) ? "es palindromo" : "no es palindromo");
    }
    return 0;
}

/* Envoltura: arma los punteros al primer y al último carácter */
int esPalindromo(const char *cad)
{
    if(*cad == '\0')
    {
        return ES_PALIN;
    }
    return esPalindromoRec(cad, cad + strlen(cad) - 1);
}

int esPalindromoRec(const char *ini, const char *fin)
{
    while(ini < fin && !isalnum((unsigned char)*ini))
    {
        ini++;
    }
    while(ini < fin && !isalnum((unsigned char)*fin))
    {
        fin--;
    }
    if(ini >= fin)
    {
        return ES_PALIN;
    }
    if(tolower((unsigned char)*ini) != tolower((unsigned char)*fin))
    {
        return NO_ES_PALIN;
    }
    return esPalindromoRec(ini + 1, fin - 1);
}
