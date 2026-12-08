/* ------------------------------------------------------------------------
 *  main.c     Repaso 5 - cargar un vector desde un archivo de texto con
 *             registros de CUALQUIER tipo.
 *  Datos adicionales que necesita la carga (además del nombre del archivo):
 *    - el tamaño del elemento (para reservar y copiar),
 *    - una función que convierta una línea de texto en un elemento (trozar),
 *    - una función de comparación (para insertar en orden).
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include <stdlib.h>
#include "vectorGen.h"
#include "persona.h"

#define TAM_NOMBRE_ARCH 40
#define CARGA_OK        0
#define ERR_ARCHIVO     1
#define ERR_CANTIDAD    2
#define ERR_REGISTRO    3
#define ERR_FALTAN      4

typedef int (*tTrozar)(char *linea, void *elem);

int cargarVectorGenDeTexto(tVectorGen *v, const char *nomArch, unsigned tamElem,
                           tTrozar trozar, tComparar cmp);
int crearArchivoTexto(const char *nombre, const char *contenido);
void informar(const char *nomArch, int rc, tVectorGen *v, void (*mostrar)(const void *));

/* adaptadores: cada tipo aporta sus tres funciones con la firma genérica */
int trozarEntero(char *linea, void *elem);
int compararEnteros(const void *a, const void *b);
void mostrarEntero(const void *elem);
int trozarPersonaGen(char *linea, void *elem);
int compararPersonas(const void *a, const void *b);
void mostrarPersonaGen(const void *elem);

int main(void)
{
    tVectorGen  v;
    char        nomArch[TAM_NOMBRE_ARCH];
    char        tipo[TAM_NOMBRE_ARCH];
    int         rc;

    if(!crearArchivoTexto("numeros.txt", "3\n23\n13\n18\n") ||
       !crearArchivoTexto("personas.txt", "3\n30111222|Gomez, Ana|21\n27999888|Perez, Juan|45\n35000111|Diaz, Sol|19\n") ||
       !crearArchivoTexto("faltan.txt", "4\n5\n1\n"))
    {
        fprintf(stderr, "ERROR - no se pudo crear el lote de prueba.\n");
        return 1;
    }
    /* cada línea de la entrada: tipo (entero o persona) y nombre del archivo */
    while(scanf("%39s %39s", tipo, nomArch) == 2)
    {
        if(tipo[0] == 'e')
        {
            rc = cargarVectorGenDeTexto(&v, nomArch, sizeof(int), trozarEntero, compararEnteros);
            informar(nomArch, rc, &v, mostrarEntero);
        }
        else
        {
            rc = cargarVectorGenDeTexto(&v, nomArch, sizeof(tPersona), trozarPersonaGen, compararPersonas);
            informar(nomArch, rc, &v, mostrarPersonaGen);
        }
    }
    return 0;
}

int cargarVectorGenDeTexto(tVectorGen *v, const char *nomArch, unsigned tamElem,
                           tTrozar trozar, tComparar cmp)
{
    FILE   *pf;
    char    linea[TAM_LINEA];
    char   *elem;
    int     cantidad;

    if((pf = fopen(nomArch, "r")) == NULL)
    {
        return ERR_ARCHIVO;
    }
    if(fgets(linea, sizeof(linea), pf) == NULL || sscanf(linea, "%d", &cantidad) != 1 ||
       (elem = (char *)malloc(tamElem)) == NULL)
    {
        fclose(pf);
        return ERR_CANTIDAD;
    }
    if(!crearVectorGen(v, cantidad, tamElem))
    {
        free(elem);
        fclose(pf);
        return ERR_CANTIDAD;
    }
    while(!vectorGenLleno(v) && fgets(linea, sizeof(linea), pf) != NULL)
    {
        if(trozar(linea, elem) != TODO_OK)
        {
            free(elem);
            fclose(pf);
            destruirVectorGen(v);
            return ERR_REGISTRO;
        }
        insertarEnOrdenGen(v, elem, cmp);
    }
    free(elem);
    fclose(pf);
    return vectorGenLleno(v) ? CARGA_OK : ERR_FALTAN;
}

void informar(const char *nomArch, int rc, tVectorGen *v, void (*mostrar)(const void *))
{
    const char *mensajes[] = { "carga completa", "no se pudo abrir", "cantidad invalida",
                               "registro con formato invalido", "faltan registros" };

    printf("%s: %s\n", nomArch, mensajes[rc]);
    if(rc == CARGA_OK || rc == ERR_FALTAN)
    {
        recorrerVectorGen(v, mostrar);
        destruirVectorGen(v);
    }
}

int crearArchivoTexto(const char *nombre, const char *contenido)
{
    FILE   *pf;

    if((pf = fopen(nombre, "w")) == NULL)
    {
        return 0;
    }
    fputs(contenido, pf);
    fclose(pf);
    return 1;
}

int trozarEntero(char *linea, void *elem)
{
    return sscanf(linea, "%d", (int *)elem) == 1 ? TODO_OK : ERR_LINEA;
}

int compararEnteros(const void *a, const void *b)
{
    return *(const int *)a - *(const int *)b;
}

void mostrarEntero(const void *elem)
{
    printf("  %d\n", *(const int *)elem);
}

int trozarPersonaGen(char *linea, void *elem)
{
    return trozarPersona(linea, (tPersona *)elem);
}

int compararPersonas(const void *a, const void *b)
{
    return compararPorDni((const tPersona *)a, (const tPersona *)b);
}

void mostrarPersonaGen(const void *elem)
{
    printf("  ");
    mostrarPersona((const tPersona *)elem);
}
