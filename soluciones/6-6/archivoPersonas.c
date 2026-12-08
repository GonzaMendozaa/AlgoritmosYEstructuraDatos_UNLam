/* ------------------------------------------------------------------------
 *  archivoPersonas.c
 * ------------------------------------------------------------------------ */
#include <string.h>
#include "archivoPersonas.h"

#define FIN_LOTE    "-"

/* Graba en el archivo binario las líneas "dni|nombre|edad" hasta una línea
   con un guion o el fin de la entrada. Las líneas mal formadas se informan. */
int grabarPersonasDesdeTexto(FILE *texto, const char *nomArch, int *cant)
{
    char        linea[TAM_LINEA];
    tPersona    per;
    FILE       *pf;

    *cant = 0;
    if((pf = fopen(nomArch, "wb")) == NULL)
    {
        fprintf(stderr, "ERROR - no se pudo crear %s.\n", nomArch);
        return ARCH_ERR_ABRIR;
    }
    while(fgets(linea, TAM_LINEA, texto) && strncmp(linea, FIN_LOTE, strlen(FIN_LOTE)) != 0)
    {
        if(trozarPersona(linea, &per) == TODO_OK)
        {
            fwrite(&per, sizeof(per), 1, pf);
            (*cant)++;
        }
        else
        {
            printf("Linea ignorada: %s\n", linea);
        }
    }
    fclose(pf);
    return ARCH_OK;
}

int compararDni(const void *a, const void *b)
{
    return compararPorDni((const tPersona *)a, (const tPersona *)b);
}

/* Cantidad de registros: tamaño del archivo dividido el tamaño de un registro */
long contarRegistros(FILE *pf, unsigned tamReg)
{
    fseek(pf, 0L, SEEK_END);
    return ftell(pf) / (long)tamReg;
}
