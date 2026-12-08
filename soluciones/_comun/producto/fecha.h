/* ------------------------------------------------------------------------
 *  fecha.h     tipo fecha y sus funciones
 * ------------------------------------------------------------------------ */
#ifndef FECHA_H_
#define FECHA_H_

typedef struct
{
    int     dia;
    int     mes;
    int     anio;
} tFecha;

/* Lee una fecha "dd/mm/aaaa" de una cadena. Devuelve 1 si es válida. */
int leerFecha(const char *texto, tFecha *fecha);

int esFechaValida(const tFecha *fecha);

/* Negativo si f1 < f2, 0 si son iguales, positivo si f1 > f2. */
int compararFechas(const tFecha *f1, const tFecha *f2);

#endif
