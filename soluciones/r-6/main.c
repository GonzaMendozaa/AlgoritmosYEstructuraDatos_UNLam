/* ------------------------------------------------------------------------
 *  main.c     Repaso 6 - cargar un vector desde un archivo BINARIO con
 *             registros de cualquier tipo.
 *  En el binario cada registro ocupa exactamente tamElem bytes, así que:
 *    - no hace falta trozar: fread copia el registro tal cual,
 *    - no hace falta la cantidad al principio: es tamaño del archivo / tamElem,
 *    - el dato adicional imprescindible es el TAMAÑO del registro (y la
 *      comparación para insertar en orden). Si el tamaño del archivo no es
 *      múltiplo de tamElem, el archivo no es de ese tipo.
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include <stdlib.h>
#include "vectorGen.h"
#include "persona.h"

#define TAM_NOMBRE_ARCH 40
#define CARGA_OK        0
#define ERR_ARCHIVO     1
#define ERR_TAMANIO     2
#define ERR_MEMORIA     3

int cargarVectorGenDeBinario(tVectorGen *v, const char *nomArch, unsigned tamElem, tComparar cmp);
int crearLote(void);
int grabarBinario(const char *nombre, const void *datos, unsigned tamElem, int cant);
void informar(const char *nomArch, int rc, tVectorGen *v, void (*mostrar)(const void *));
int compararEnteros(const void *a, const void *b);
void mostrarEntero(const void *elem);
int compararPersonas(const void *a, const void *b);
void mostrarPersonaGen(const void *elem);

int main(void)
{
    tVectorGen  v;
    char        nomArch[TAM_NOMBRE_ARCH];
    char        tipo[TAM_NOMBRE_ARCH];
    int         rc;

    if(!crearLote())
    {
        fprintf(stderr, "ERROR - no se pudo crear el lote de prueba.\n");
        return 1;
    }
    while(scanf("%39s %39s", tipo, nomArch) == 2)
    {
        if(tipo[0] == 'e')
        {
            rc = cargarVectorGenDeBinario(&v, nomArch, sizeof(int), compararEnteros);
            informar(nomArch, rc, &v, mostrarEntero);
        }
        else
        {
            rc = cargarVectorGenDeBinario(&v, nomArch, sizeof(tPersona), compararPersonas);
            informar(nomArch, rc, &v, mostrarPersonaGen);
        }
    }
    return 0;
}

int cargarVectorGenDeBinario(tVectorGen *v, const char *nomArch, unsigned tamElem, tComparar cmp)
{
    FILE   *pf;
    char   *elem;
    long    bytes;

    if((pf = fopen(nomArch, "rb")) == NULL)
    {
        return ERR_ARCHIVO;
    }
    fseek(pf, 0L, SEEK_END);
    bytes = ftell(pf);
    if(bytes <= 0 || bytes % tamElem != 0)
    {
        fclose(pf);
        return ERR_TAMANIO;
    }
    if((elem = (char *)malloc(tamElem)) == NULL || !crearVectorGen(v, (int)(bytes / tamElem), tamElem))
    {
        free(elem);
        fclose(pf);
        return ERR_MEMORIA;
    }
    fseek(pf, 0L, SEEK_SET);
    fread(elem, tamElem, 1, pf);
    while(!feof(pf))
    {
        insertarEnOrdenGen(v, elem, cmp);
        fread(elem, tamElem, 1, pf);
    }
    free(elem);
    fclose(pf);
    return CARGA_OK;
}

int crearLote(void)
{
    int         numeros[] = { 23, 13, 18, 7 };
    tPersona    personas[] = { { 30111222L, "Gomez, Ana", 21 },
                               { 27999888L, "Perez, Juan", 45 },
                               { 35000111L, "Diaz, Sol", 19 } };
    char        basura[] = { 'a', 'b', 'c', 'd', 'e' };

    return grabarBinario("numeros.dat", numeros, sizeof(int), 4) &&
           grabarBinario("personas.dat", personas, sizeof(tPersona), 3) &&
           grabarBinario("basura.dat", basura, 1, 5) &&
           grabarBinario("vacio.dat", basura, 1, 0);
}

int grabarBinario(const char *nombre, const void *datos, unsigned tamElem, int cant)
{
    FILE   *pf;

    if((pf = fopen(nombre, "wb")) == NULL)
    {
        return 0;
    }
    fwrite(datos, tamElem, cant, pf);
    fclose(pf);
    return 1;
}

void informar(const char *nomArch, int rc, tVectorGen *v, void (*mostrar)(const void *))
{
    const char *mensajes[] = { "carga completa", "no se pudo abrir",
                               "el tamanio no es multiplo del registro (o esta vacio)", "sin memoria" };

    printf("%s: %s\n", nomArch, mensajes[rc]);
    if(rc == CARGA_OK)
    {
        recorrerVectorGen(v, mostrar);
        destruirVectorGen(v);
    }
}

int compararEnteros(const void *a, const void *b)
{
    return *(const int *)a - *(const int *)b;
}

void mostrarEntero(const void *elem)
{
    printf("  %d\n", *(const int *)elem);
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
