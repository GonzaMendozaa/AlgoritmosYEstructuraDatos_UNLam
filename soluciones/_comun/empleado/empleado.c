/* ------------------------------------------------------------------------
 *  empleado.c
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include <string.h>
#include "empleado.h"

#define CANT_CAMPOS     5

static int copiarCampo(char *destino, const char *campo, unsigned tam);

/* Copia el campo si no está vacío y entra en el destino */
static int copiarCampo(char *destino, const char *campo, unsigned tam)
{
    if(*campo == '\0' || strlen(campo) >= tam)
    {
        return 0;
    }
    strcpy(destino, campo);
    return 1;
}

int esFechaValida(const tFecha *f)
{
    int     dias[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if(f->anio < 1900 || f->mes < 1 || f->mes > 12 || f->dia < 1)
    {
        return 0;
    }
    if(f->mes == 2 && ((f->anio % 4 == 0 && f->anio % 100 != 0) || f->anio % 400 == 0))
    {
        return f->dia <= 29;
    }
    return f->dia <= dias[f->mes - 1];
}

int leerFecha(const char *texto, tFecha *f)
{
    return sscanf(texto, "%d/%d/%d", &f->dia, &f->mes, &f->anio) == 3 && esFechaValida(f);
}

int compararFechas(const tFecha *a, const tFecha *b)
{
    if(a->anio != b->anio)
    {
        return a->anio - b->anio;
    }
    if(a->mes != b->mes)
    {
        return a->mes - b->mes;
    }
    return a->dia - b->dia;
}

/* Se trocea de atrás hacia adelante con strrchr, como en el apunte */
int trozarEmpleado(char *linea, tEmpleado *emp)
{
    char   *campos[CANT_CAMPOS];
    char   *sep;
    int     i;

    if((sep = strchr(linea, '\n')) != NULL)
    {
        *sep = '\0';
    }
    for(i = CANT_CAMPOS - 1; i > 0; i--)
    {
        if((sep = strrchr(linea, '|')) == NULL)
        {
            return EMP_ERR_CAMPOS;
        }
        *sep = '\0';
        campos[i] = sep + 1;
    }
    campos[0] = linea;
    if(!copiarCampo(emp->legajo, campos[0], TAM_LEGAJO))
    {
        return EMP_ERR_LEGAJO;
    }
    if(!copiarCampo(emp->apyn, campos[1], TAM_APYN))
    {
        return EMP_ERR_APYN;
    }
    if(!copiarCampo(emp->cargo, campos[2], TAM_CARGO))
    {
        return EMP_ERR_CARGO;
    }
    if(!leerFecha(campos[3], &emp->alta))
    {
        return EMP_ERR_ALTA;
    }
    if(*campos[4] == '\0')
    {
        emp->baja.dia = 0;
        emp->baja.mes = 0;
        emp->baja.anio = 0;
    }
    else if(!leerFecha(campos[4], &emp->baja) || compararFechas(&emp->baja, &emp->alta) < 0)
    {
        return EMP_ERR_BAJA;
    }
    return EMP_OK;
}

const char *mensajeErrorEmpleado(int cod)
{
    switch(cod)
    {
        case EMP_ERR_CAMPOS:
            return "faltan campos";
        case EMP_ERR_LEGAJO:
            return "legajo vacio o de mas de 10 caracteres";
        case EMP_ERR_APYN:
            return "apellido y nombre vacio o de mas de 35 caracteres";
        case EMP_ERR_CARGO:
            return "cargo vacio o de mas de 15 caracteres";
        case EMP_ERR_ALTA:
            return "fecha de alta invalida (no puede faltar)";
        case EMP_ERR_BAJA:
            return "fecha de baja invalida o anterior al alta";
    }
    return "sin error";
}

int compararLegajos(const void *a, const void *b)
{
    return strcmp(((const tEmpleado *)a)->legajo, ((const tEmpleado *)b)->legajo);
}

void mostrarEmpleado(const tEmpleado *emp)
{
    printf("%-10s %-22s %-12s %02d/%02d/%04d ", emp->legajo, emp->apyn, emp->cargo,
           emp->alta.dia, emp->alta.mes, emp->alta.anio);
    if(emp->baja.anio)
    {
        printf("%02d/%02d/%04d\n", emp->baja.dia, emp->baja.mes, emp->baja.anio);
    }
    else
    {
        printf("-\n");
    }
}
