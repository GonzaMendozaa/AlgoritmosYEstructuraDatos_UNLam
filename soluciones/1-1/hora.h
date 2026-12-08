/* ------------------------------------------------------------------------
 *  hora.h     TDA HORA: hora del día (00:00:00 a 23:59:59)
 * ------------------------------------------------------------------------ */
#ifndef HORA_H_
#define HORA_H_

#define TODO_OK         1
#define ERR_HORA        0
#define SEG_POR_DIA     86400L

typedef struct
{
    long segundos;  /* segundos desde las 00:00:00: el usuario no lo ve */
} tHora;

int crearHora(tHora *h, int hh, int mm, int ss);
void sumarSegundos(tHora *h, long seg);
long diferenciaHoras(const tHora *desde, const tHora *hasta);
void mostrarHora(const tHora *h);

#endif
