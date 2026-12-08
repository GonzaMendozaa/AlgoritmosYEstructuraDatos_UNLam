/* ------------------------------------------------------------------------
 *  nodo.c     crear y destruir un nodo (doble malloc / doble free)
 * ------------------------------------------------------------------------ */
#include "nodo.h"

tNodo *crearNodo(const void *d, unsigned cantBytes)
{
    tNodo   *nue;

    if((nue = (tNodo *)malloc(sizeof(tNodo))) == NULL ||
       (nue->info = malloc(cantBytes)) == NULL)
    {
        free(nue);
        return NULL;
    }
    memcpy(nue->info, d, cantBytes);
    nue->tamInfo = cantBytes;
    nue->sig = NULL;
    return nue;
}

/* devuelve una copia del dato en d (si d no es NULL) y libera las dos reservas */
void destruirNodo(tNodo *nodo, void *d, unsigned cantBytes)
{
    if(nodo == NULL)
    {
        return;
    }
    if(d != NULL)
    {
        memcpy(d, nodo->info, minimo(cantBytes, nodo->tamInfo));
    }
    free(nodo->info);
    free(nodo);
}
