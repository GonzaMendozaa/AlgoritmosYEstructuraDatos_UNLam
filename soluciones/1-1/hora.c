/* ------------------------------------------------------------------------
 *  hora.c     primitivas del TDA HORA
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include "hora.h"

int crearHora(tHora *h, int hh, int mm, int ss)
{
    if(hh < 0 || hh > 23 || mm < 0 || mm > 59 || ss < 0 || ss > 59)
    {
        return ERR_HORA;
    }
    h->segundos = hh * 3600L + mm * 60L + ss;
    return TODO_OK;
}

/* da la vuelta al reloj si pasa la medianoche (también con seg negativos) */
void sumarSegundos(tHora *h, long seg)
{
    h->segundos = ((h->segundos + seg) % SEG_POR_DIA + SEG_POR_DIA) % SEG_POR_DIA;
}

/* segundos que pasan de 'desde' a 'hasta' (si 'hasta' es menor, es del día siguiente) */
long diferenciaHoras(const tHora *desde, const tHora *hasta)
{
    return ((hasta->segundos - desde->segundos) % SEG_POR_DIA + SEG_POR_DIA) % SEG_POR_DIA;
}

void mostrarHora(const tHora *h)
{
    printf("%02ld:%02ld:%02ld", h->segundos / 3600, h->segundos % 3600 / 60, h->segundos % 60);
}
