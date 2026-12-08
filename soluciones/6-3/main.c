/* ------------------------------------------------------------------------
 *  main.c     Ejercicio 6.3 - verificar que un archivo quedó ordenado
 *  verificarOrden es genérica: recibe el tamaño del registro y la función
 *  de comparación. Lee el archivo una sola vez y compara cada registro con
 *  el anterior.
 *  Para probarla, las líneas de la entrada (registros de empleados) se
 *  graban en ese orden en un archivo, que después se verifica.
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "empleado.h"

#define TAM_LINEA       200
#define ARCH_PRUEBA     "verificar.dat"
#define ARCH_NO_EXISTE  "no_existe.dat"

#define ORDENADO        0
#define DESORDENADO     1
#define DUPLICADO       2
#define VACIO           3
#define ERR_ARCHIVO     4
#define ERR_MEMORIA     5

int verificarOrden(const char *nomArch, unsigned tam, int (*cmp)(const void *, const void *), long *pos);
void informar(const char *nomArch, int rc, long pos);
int grabarEntrada(const char *nomArch);

int main(void)
{
    long    pos;
    int     rc;

    if(grabarEntrada(ARCH_PRUEBA) != ORDENADO)
    {
        return 1;
    }
    rc = verificarOrden(ARCH_PRUEBA, sizeof(tEmpleado), compararLegajos, &pos);
    informar(ARCH_PRUEBA, rc, pos);
    rc = verificarOrden(ARCH_NO_EXISTE, sizeof(tEmpleado), compararLegajos, &pos);
    informar(ARCH_NO_EXISTE, rc, pos);
    remove(ARCH_PRUEBA);
    return 0;
}

/* pos: número del primer registro fuera de orden (o repetido) */
int verificarOrden(const char *nomArch, unsigned tam, int (*cmp)(const void *, const void *), long *pos)
{
    FILE    *pf;
    char    *anterior,
            *actual,
            *aux;
    int      rc = ORDENADO,
             comp;

    *pos = 0;
    if((pf = fopen(nomArch, "rb")) == NULL)
    {
        return ERR_ARCHIVO;
    }
    anterior = (char *)malloc(tam);
    actual = (char *)malloc(tam);
    if(!anterior || !actual)
    {
        free(anterior);
        free(actual);
        fclose(pf);
        return ERR_MEMORIA;
    }
    if(fread(anterior, tam, 1, pf) != 1)
    {
        rc = VACIO;
    }
    while(rc == ORDENADO && fread(actual, tam, 1, pf) == 1)
    {
        (*pos)++;
        comp = cmp(anterior, actual);
        if(comp > 0)
        {
            rc = DESORDENADO;
        }
        else if(comp == 0)
        {
            rc = DUPLICADO;
        }
        aux = anterior;
        anterior = actual;
        actual = aux;
    }
    free(anterior);
    free(actual);
    fclose(pf);
    return rc;
}

void informar(const char *nomArch, int rc, long pos)
{
    switch(rc)
    {
        case ORDENADO:
            printf("%s: ordenado (%ld registros)\n", nomArch, pos + 1);
            break;
        case VACIO:
            printf("%s: vacio (no hay nada que ordenar)\n", nomArch);
            break;
        case DESORDENADO:
            printf("%s: desordenado, el registro %ld es menor que el anterior\n", nomArch, pos);
            break;
        case DUPLICADO:
            printf("%s: el registro %ld repite la clave del anterior\n", nomArch, pos);
            break;
        case ERR_ARCHIVO:
            printf("%s: no se pudo abrir\n", nomArch);
            fprintf(stderr, "ERROR - no se pudo abrir %s.\n", nomArch);
            break;
        default:
            fprintf(stderr, "ERROR - sin memoria.\n");
    }
}

int grabarEntrada(const char *nomArch)
{
    char        linea[TAM_LINEA];
    tEmpleado   emp;
    FILE       *pf;
    int         cod;

    if((pf = fopen(nomArch, "wb")) == NULL)
    {
        fprintf(stderr, "ERROR - no se pudo crear %s.\n", nomArch);
        return ERR_ARCHIVO;
    }
    while(fgets(linea, TAM_LINEA, stdin))
    {
        if((cod = trozarEmpleado(linea, &emp)) == EMP_OK)
        {
            fwrite(&emp, sizeof(emp), 1, pf);
        }
        else
        {
            printf("Linea ignorada: %s\n", mensajeErrorEmpleado(cod));
        }
    }
    fclose(pf);
    return ORDENADO;
}
