/* ------------------------------------------------------------------------
 *  main.c     Ejercicio 6.6 - árbol balanceado desde un archivo ordenado
 *  Proyecto dividido por funcionalidad:
 *      persona.c          tPersona y su trozado (biblioteca común)
 *      arbol.c            TDA árbol binario de búsqueda (biblioteca común)
 *      archivoPersonas.c  grabar y contar el archivo binario de personas
 *      balanceo.c         crearArbolBalanceado (lo pedido)
 *  Entrada: líneas "dni|nombre|edad" ordenadas por DNI, una línea "-" y
 *  después los DNI a buscar.
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include <stdlib.h>
#include "persona.h"
#include "arbol.h"
#include "archivoPersonas.h"
#include "balanceo.h"

#define ARCH_PERSONAS   "personas.dat"

void mostrarDni(void *info, unsigned tam, unsigned nivel, void *params);
void insertarSecuencial(FILE *pf, tArbolBinBusq *p);
const char *mensajeBalanceo(int rc);

int main(void)
{
    tArbolBinBusq   arbol,
                    comparacion;
    tPersona        buscada;
    FILE           *pf;
    int             cant,
                    rc;

    if(grabarPersonasDesdeTexto(stdin, ARCH_PERSONAS, &cant) != ARCH_OK)
    {
        return 1;
    }
    printf("Archivo %s: %d personas\n", ARCH_PERSONAS, cant);
    crearArbolBinBusq(&arbol);
    crearArbolBinBusq(&comparacion);
    pf = fopen(ARCH_PERSONAS, "rb");
    rc = crearArbolBalanceado(pf, &arbol);
    printf("crearArbolBalanceado: %s\n", mensajeBalanceo(rc));
    if(rc == BAL_OK)
    {
        printf("Nodos: %u  Altura: %u  Balanceado: %s\n", cantNodosArbolBin(&arbol),
               alturaArbolBin(&arbol), esBalanceadoArbolBin(&arbol) ? "si" : "no");
        recorrerEnOrdenInversoArbolBinBusq(&arbol, NULL, mostrarDni);
        printf("Una segunda carga sobre el mismo arbol: %s\n", mensajeBalanceo(crearArbolBalanceado(pf, &arbol)));
        insertarSecuencial(pf, &comparacion);
        printf("Insertando en el orden del archivo la altura seria %u\n", alturaArbolBin(&comparacion));
        vaciarArbolBin(&comparacion);
    }
    if(pf)
    {
        fclose(pf);
    }
    while(scanf("%ld", &buscada.dni) == 1)
    {
        if(buscarElemArbolBinBusq(&arbol, &buscada, sizeof(buscada), compararDni))
        {
            printf("Encontrada: ");
            mostrarPersona(&buscada);
        }
        else
        {
            printf("%ld: no esta\n", buscada.dni);
        }
    }
    printf("Sin archivo: %s\n", mensajeBalanceo(crearArbolBalanceado(NULL, &comparacion)));
    vaciarArbolBin(&arbol);
    remove(ARCH_PERSONAS);
    return 0;
}

void mostrarDni(void *info, unsigned tam, unsigned nivel, void *params)
{
    printf("%*s-%ld-\n", (int)(nivel * 3), "", ((tPersona *)info)->dni);
}

void insertarSecuencial(FILE *pf, tArbolBinBusq *p)
{
    tPersona    per;

    fseek(pf, 0L, SEEK_SET);
    while(fread(&per, sizeof(per), 1, pf) == 1)
    {
        insertarArbolBinBusq(p, &per, sizeof(per), compararDni);
    }
}

const char *mensajeBalanceo(int rc)
{
    switch(rc)
    {
        case BAL_OK:
            return "arbol creado";
        case BAL_ERR_ARCHIVO:
            return "no hay archivo abierto";
        case BAL_ERR_NO_VACIO:
            return "el arbol no esta vacio";
        case BAL_ARCHIVO_VACIO:
            return "el archivo esta vacio";
        case BAL_ERR_MEMORIA:
            return "sin memoria";
    }
    return "el archivo no esta ordenado o tiene DNI repetidos";
}
