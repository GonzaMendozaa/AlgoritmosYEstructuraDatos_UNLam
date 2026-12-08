/* ------------------------------------------------------------------------
 *  empleado.h     tEmpleado de los ejercicios 6.1 a 6.3
 *  Formato de una línea (separador '|', la fecha de baja puede faltar):
 *      legajo|apellido y nombre|cargo|dd/mm/aaaa|dd/mm/aaaa
 * ------------------------------------------------------------------------ */
#ifndef EMPLEADO_H_
#define EMPLEADO_H_

#define TAM_LEGAJO      11
#define TAM_APYN        36
#define TAM_CARGO       16

#define EMP_OK          0
#define EMP_ERR_CAMPOS  1
#define EMP_ERR_LEGAJO  2
#define EMP_ERR_APYN    3
#define EMP_ERR_CARGO   4
#define EMP_ERR_ALTA    5
#define EMP_ERR_BAJA    6

typedef struct
{
    int     dia,
            mes,
            anio;
} tFecha;

typedef struct
{
    char    legajo[TAM_LEGAJO];
    char    apyn[TAM_APYN];
    char    cargo[TAM_CARGO];
    tFecha  alta;
    tFecha  baja;           /* 0/0/0 si no tiene */
} tEmpleado;

int trozarEmpleado(char *linea, tEmpleado *emp);
const char *mensajeErrorEmpleado(int cod);
int esFechaValida(const tFecha *f);
int leerFecha(const char *texto, tFecha *f);
int compararFechas(const tFecha *a, const tFecha *b);
int compararLegajos(const void *a, const void *b);
void mostrarEmpleado(const tEmpleado *emp);

#endif
