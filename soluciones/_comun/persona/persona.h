/* ------------------------------------------------------------------------
 *  persona.h     tPersona y sus funciones de texto
 *  Formato de una línea (campos de longitud variable, separador '|'):
 *      dni|apellido y nombre|edad
 * ------------------------------------------------------------------------ */
#ifndef PERSONA_H_
#define PERSONA_H_

#define TAM_NOMBRE      31
#define TAM_LINEA       100
#define TODO_OK         0
#define ERR_LINEA       1

typedef struct
{
    long    dni;
    char    nombre[TAM_NOMBRE];
    int     edad;
} tPersona;

int trozarPersona(char *linea, tPersona *per);
void mostrarPersona(const tPersona *per);
int compararPorDni(const tPersona *a, const tPersona *b);

#endif
