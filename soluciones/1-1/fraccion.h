/* ------------------------------------------------------------------------
 *  fraccion.h     TDA FRACCION: números racionales num/den siempre simplificados
 * ------------------------------------------------------------------------ */
#ifndef FRACCION_H_
#define FRACCION_H_

#define TODO_OK         1
#define ERR_DENOMINADOR 0

typedef struct
{
    int num;
    int den;        /* siempre > 0: el signo lo lleva el numerador */
} tFraccion;

int crearFraccion(tFraccion *f, int num, int den);
void sumarFracciones(const tFraccion *a, const tFraccion *b, tFraccion *res);
void multiplicarFracciones(const tFraccion *a, const tFraccion *b, tFraccion *res);
int compararFracciones(const tFraccion *a, const tFraccion *b);
void mostrarFraccion(const tFraccion *f);

#endif
