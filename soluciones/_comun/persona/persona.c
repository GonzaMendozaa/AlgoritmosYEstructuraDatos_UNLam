/* ------------------------------------------------------------------------
 *  persona.c     trozado de campos de longitud variable (como el apunte de
 *                archivos): se recorre la línea de derecha a izquierda con strrchr.
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include <string.h>
#include "persona.h"

int trozarPersona(char *linea, tPersona *per)
{
    char   *aux;

    /* 1 y 2) el fin de línea se reemplaza por el fin de cadena */
    if((aux = strrchr(linea, '\n')) != NULL)
    {
        *aux = '\0';
    }
    /* 3 a 5) último campo: edad */
    if((aux = strrchr(linea, '|')) == NULL || sscanf(aux + 1, "%d", &per->edad) != 1)
    {
        return ERR_LINEA;
    }
    *aux = '\0';
    /* nombre (puede tener espacios) */
    if((aux = strrchr(linea, '|')) == NULL || strlen(aux + 1) >= TAM_NOMBRE)
    {
        return ERR_LINEA;
    }
    strcpy(per->nombre, aux + 1);
    *aux = '\0';
    /* lo que queda es el dni */
    if(sscanf(linea, "%ld", &per->dni) != 1 || per->edad < 0)
    {
        return ERR_LINEA;
    }
    return TODO_OK;
}

void mostrarPersona(const tPersona *per)
{
    printf("%8ld  %-20s %3d\n", per->dni, per->nombre, per->edad);
}

int compararPorDni(const tPersona *a, const tPersona *b)
{
    return (a->dni > b->dni) - (a->dni < b->dni);
}
