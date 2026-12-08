/* ------------------------------------------------------------------------
 *  balanceo.c
 *  Si el archivo ordenado se insertara registro por registro, el árbol se
 *  degeneraría en una lista (cada nuevo es mayor que todos: siempre a la
 *  derecha). En cambio se inserta primero el registro del medio y después,
 *  con la misma regla, las mitades izquierda y derecha.
 * ------------------------------------------------------------------------ */
#include "balanceo.h"
#include "archivoPersonas.h"

static int cargarRangoRec(FILE *pf, tArbolBinBusq *p, long inicio, long fin);

/* Envoltura: resuelve los bordes y llama a la recursiva con todo el archivo */
int crearArbolBalanceado(FILE *pf, tArbolBinBusq *p)
{
    long    cant;

    if(pf == NULL)
    {
        return BAL_ERR_ARCHIVO;
    }
    if(*p != NULL)
    {
        return BAL_ERR_NO_VACIO;
    }
    if((cant = contarRegistros(pf, sizeof(tPersona))) == 0)
    {
        return BAL_ARCHIVO_VACIO;
    }
    return cargarRangoRec(pf, p, 0, cant - 1);
}

/* Caso base: el rango está vacío (inicio > fin) */
static int cargarRangoRec(FILE *pf, tArbolBinBusq *p, long inicio, long fin)
{
    long        medio = (inicio + fin) / 2;
    tPersona    per;
    int         rc;

    if(inicio > fin)
    {
        return BAL_OK;
    }
    fseek(pf, medio * (long)sizeof(tPersona), SEEK_SET);
    if(fread(&per, sizeof(per), 1, pf) != 1)
    {
        return BAL_ERR_ARCHIVO;
    }
    rc = insertarArbolBinBusq(p, &per, sizeof(per), compararDni);
    if(rc == SIN_MEM)
    {
        return BAL_ERR_MEMORIA;
    }
    if(rc == CLA_DUP)
    {
        return BAL_ERR_DESORDEN;
    }
    if((rc = cargarRangoRec(pf, p, inicio, medio - 1)) != BAL_OK)
    {
        return rc;
    }
    return cargarRangoRec(pf, p, medio + 1, fin);
}
