/* ------------------------------------------------------------------------
 *  fecha.c
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include "fecha.h"

#define ANIO_MINIMO     1900

static int esBisiesto(int anio)
{
    return (anio % 4 == 0 && anio % 100 != 0) || anio % 400 == 0;
}

static int diasDelMes(int mes, int anio)
{
    static const int dias[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

    if(mes == 2 && esBisiesto(anio))
    {
        return 29;
    }
    return dias[mes - 1];
}

int esFechaValida(const tFecha *fecha)
{
    return fecha->anio >= ANIO_MINIMO &&
           fecha->mes >= 1 && fecha->mes <= 12 &&
           fecha->dia >= 1 && fecha->dia <= diasDelMes(fecha->mes, fecha->anio);
}

int leerFecha(const char *texto, tFecha *fecha)
{
    if(sscanf(texto, "%d/%d/%d", &fecha->dia, &fecha->mes, &fecha->anio) != 3)
    {
        return 0;
    }
    return esFechaValida(fecha);
}

int compararFechas(const tFecha *f1, const tFecha *f2)
{
    if(f1->anio != f2->anio)
    {
        return f1->anio - f2->anio;
    }
    if(f1->mes != f2->mes)
    {
        return f1->mes - f2->mes;
    }
    return f1->dia - f2->dia;
}
