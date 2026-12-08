/* ------------------------------------------------------------------------
 *  main.c     Ejercicio 1.3 - un nodo y cómo llegar a cada una de sus partes
 *  Entrada: líneas "nombre edad" (el nombre sin espacios).
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include "nodo.h"

#define TAM_NOMBRE  20

typedef struct
{
    char    nombre[TAM_NOMBRE];
    int     edad;
} tPersona;

int main(void)
{
    tPersona    per;
    tPersona    copia;
    tPersona   *pInfo;
    tNodo      *nodo;
    tNodo      *otro;

    if(scanf("%19s %d", per.nombre, &per.edad) != 2)
    {
        fprintf(stderr, "ERROR - falta la primera persona.\n");
        return 1;
    }
    if((nodo = crearNodo(&per, sizeof(per))) == NULL)
    {
        fprintf(stderr, "ERROR - sin memoria.\n");
        return 1;
    }
    /* el dato del nodo es una COPIA: cambiar 'per' no cambia el nodo */
    per.edad = 0;

    pInfo = (tPersona *)nodo->info;     /* void * -> tPersona * para ver sus campos */
    printf("nodo->tamInfo            = %u bytes (sizeof(tPersona) = %u)\n",
           nodo->tamInfo, (unsigned)sizeof(tPersona));
    printf("pInfo->nombre            = %s\n", pInfo->nombre);
    printf("pInfo->edad              = %d\n", pInfo->edad);
    printf("((tPersona *)nodo->info)->edad = %d (lo mismo sin variable auxiliar)\n",
           ((tPersona *)nodo->info)->edad);
    printf("nodo->sig == NULL        : %d\n", nodo->sig == NULL);

    if(scanf("%19s %d", per.nombre, &per.edad) == 2 &&
       (otro = crearNodo(&per, sizeof(per))) != NULL)
    {
        nodo->sig = otro;               /* enlazar: el primero apunta al segundo */
        printf("Enlazado. ((tPersona *)nodo->sig->info)->nombre = %s\n",
               ((tPersona *)nodo->sig->info)->nombre);
        destruirNodo(nodo->sig, &copia, sizeof(copia));
        nodo->sig = NULL;
        printf("Destruido el segundo; su copia: %s, %d\n", copia.nombre, copia.edad);
    }
    destruirNodo(nodo, &copia, sizeof(copia));
    printf("Destruido el primero; su copia: %s, %d\n", copia.nombre, copia.edad);
    return 0;
}
