/* ------------------------------------------------------------------------
 *  busquedas.c
 * ------------------------------------------------------------------------ */
#include "busquedas.h"

static void desenganchar(tLista *p, void *d, unsigned cantBytes);

/* saca el nodo *p de la lista (copiando su información si d no es NULL) */
static void desenganchar(tLista *p, void *d, unsigned cantBytes)
{
    tNodo   *aux = *p;

    if(d != NULL)
    {
        memcpy(d, aux->info, minimo(cantBytes, aux->tamInfo));
    }
    *p = aux->sig;
    free(aux->info);
    free(aux);
}

int buscarClave(tLista *p, void *d, unsigned cantBytes, tCmp cmp, int ordenada, int eliminar)
{
    int rc = 1;

    while(*p && (rc = cmp((*p)->info, d)) != 0 && !(ordenada && rc > 0))
    {
        p = &(*p)->sig;
    }
    if(*p == NULL || rc != 0)
    {
        return 0;
    }
    if(eliminar)
    {
        desenganchar(p, d, cantBytes);
    }
    else
    {
        memcpy(d, (*p)->info, minimo(cantBytes, (*p)->tamInfo));
    }
    return 1;
}

int buscarClaveRec(tLista *p, void *d, unsigned cantBytes, tCmp cmp, int ordenada, int eliminar)
{
    int rc;

    if(*p == NULL)
    {
        return 0;
    }
    rc = cmp((*p)->info, d);
    if(rc != 0)
    {
        return ordenada && rc > 0 ? 0 : buscarClaveRec(&(*p)->sig, d, cantBytes, cmp, ordenada, eliminar);
    }
    if(eliminar)
    {
        desenganchar(p, d, cantBytes);
    }
    else
    {
        memcpy(d, (*p)->info, minimo(cantBytes, (*p)->tamInfo));
    }
    return 1;
}

int contarClave(tLista *p, const void *clave, tCmp cmp, int ordenada, int eliminar)
{
    int cant = 0;
    int rc;

    while(*p && !(ordenada && (rc = cmp((*p)->info, clave)) > 0))
    {
        if(cmp((*p)->info, clave) == 0)
        {
            cant++;
            if(eliminar)
            {
                desenganchar(p, NULL, 0);   /* *p ya es el siguiente: no se avanza */
            }
            else
            {
                p = &(*p)->sig;
            }
        }
        else
        {
            p = &(*p)->sig;
        }
    }
    return cant;
}

int contarClaveRec(tLista *p, const void *clave, tCmp cmp, int ordenada, int eliminar)
{
    int rc;

    if(*p == NULL)
    {
        return 0;
    }
    rc = cmp((*p)->info, clave);
    if(ordenada && rc > 0)
    {
        return 0;
    }
    if(rc != 0)
    {
        return contarClaveRec(&(*p)->sig, clave, cmp, ordenada, eliminar);
    }
    if(eliminar)
    {
        desenganchar(p, NULL, 0);
        return 1 + contarClaveRec(p, clave, cmp, ordenada, eliminar);
    }
    return 1 + contarClaveRec(&(*p)->sig, clave, cmp, ordenada, eliminar);
}

/* recupera la ocurrencia n (1 = la primera) */
int buscarClaveN(const tLista *p, void *d, unsigned cantBytes, tCmp cmp, int ordenada, int n)
{
    int rc;

    while(*p && n > 0 && !(ordenada && (rc = cmp((*p)->info, d)) > 0))
    {
        if(cmp((*p)->info, d) == 0)
        {
            n--;
            if(n == 0)
            {
                memcpy(d, (*p)->info, minimo(cantBytes, (*p)->tamInfo));
                return 1;
            }
        }
        p = &(*p)->sig;
    }
    return 0;
}

int buscarClaveNRec(const tLista *p, void *d, unsigned cantBytes, tCmp cmp, int ordenada, int n)
{
    int rc;

    if(*p == NULL || n <= 0)
    {
        return 0;
    }
    rc = cmp((*p)->info, d);
    if(ordenada && rc > 0)
    {
        return 0;
    }
    if(rc == 0 && n == 1)
    {
        memcpy(d, (*p)->info, minimo(cantBytes, (*p)->tamInfo));
        return 1;
    }
    return buscarClaveNRec(&(*p)->sig, d, cantBytes, cmp, ordenada, rc == 0 ? n - 1 : n);
}
