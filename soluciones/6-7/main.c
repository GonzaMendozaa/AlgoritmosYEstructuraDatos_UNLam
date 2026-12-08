/* ------------------------------------------------------------------------
 *  main.c     Ejercicio 6.7 - acceso a un archivo desordenado por un índice
 *  Proyecto dividido por funcionalidad:
 *      persona.c          tPersona y su trozado (biblioteca común)
 *      arbol.c            TDA árbol binario de búsqueda (biblioteca común)
 *      archivoPersonas.c  grabar el archivo binario de personas
 *      indice.c           indexar, buscar, guardar y recargar el índice
 *  Entrada: líneas "dni|nombre|edad" en cualquier orden, una línea "-" y
 *  después los DNI a buscar.
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include <stdlib.h>
#include "persona.h"
#include "arbol.h"
#include "archivoPersonas.h"
#include "indice.h"

#define ARCH_PERSONAS   "personas.dat"
#define ARCH_INDICE     "personas.idx"

void mostrarIndice(void *info, unsigned tam, unsigned nivel, void *params);
const char *mensajeIndice(int rc);

int main(void)
{
    tArbolBinBusq   indice;
    tPersona        per;
    FILE           *pf;
    long            dni;
    int             cant,
                    rc;

    if(grabarPersonasDesdeTexto(stdin, ARCH_PERSONAS, &cant) != ARCH_OK)
    {
        return 1;
    }
    printf("Archivo %s: %d personas\n", ARCH_PERSONAS, cant);
    crearArbolBinBusq(&indice);
    rc = indexarArchivo(ARCH_PERSONAS, &indice);
    printf("Indexar: %s\n", mensajeIndice(rc));
    if(rc != IDX_OK)
    {
        vaciarArbolBin(&indice);
        remove(ARCH_PERSONAS);
        return 1;
    }
    printf("Indice en el orden del archivo: altura %u\n", alturaArbolBin(&indice));
    recorrerEnOrdenInversoArbolBinBusq(&indice, NULL, mostrarIndice);
    if(guardarIndice(&indice, ARCH_INDICE) == IDX_OK)
    {
        vaciarArbolBin(&indice);
        rc = cargarIndiceBalanceado(ARCH_INDICE, &indice);
        printf("Recargado desde %s: %s, altura %u\n", ARCH_INDICE, mensajeIndice(rc), alturaArbolBin(&indice));
        recorrerEnOrdenInversoArbolBinBusq(&indice, NULL, mostrarIndice);
    }
    if((pf = fopen(ARCH_PERSONAS, "rb")) == NULL)
    {
        fprintf(stderr, "ERROR - no se pudo abrir %s.\n", ARCH_PERSONAS);
        vaciarArbolBin(&indice);
        return 1;
    }
    while(scanf("%ld", &dni) == 1)
    {
        rc = buscarPorIndice(pf, &indice, dni, &per);
        if(rc == IDX_OK)
        {
            printf("Encontrada: ");
            mostrarPersona(&per);
        }
        else
        {
            printf("%ld: %s\n", dni, mensajeIndice(rc));
        }
    }
    fclose(pf);
    vaciarArbolBin(&indice);
    remove(ARCH_PERSONAS);
    remove(ARCH_INDICE);
    return 0;
}

void mostrarIndice(void *info, unsigned tam, unsigned nivel, void *params)
{
    const tIndice   *ind = (const tIndice *)info;

    printf("%*s-%ld [%u]-\n", (int)(nivel * 3), "", ind->dni, ind->nroReg);
}

const char *mensajeIndice(int rc)
{
    switch(rc)
    {
        case IDX_OK:
            return "correcto";
        case IDX_ERR_ARCHIVO:
            return "no se pudo leer el archivo";
        case IDX_ERR_MEMORIA:
            return "sin memoria";
        case IDX_ERR_DUPLICADO:
            return "el archivo tiene un DNI repetido";
    }
    return "no esta en el indice";
}
