/* ------------------------------------------------------------------------
 *  main.c     Repaso 4 - cargar un vector de tPersona desde un archivo de texto
 *  Primera línea: cantidad. Después: dni|apellido y nombre|edad
 *  Se crea un lote de prueba y se cargan los archivos pedidos por la entrada.
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include "vectorPersona.h"

#define TAM_NOMBRE_ARCH 40
#define CARGA_OK        0
#define ERR_ARCHIVO     1
#define ERR_CANTIDAD    2
#define ERR_MEMORIA     3
#define ERR_REGISTRO    4
#define ERR_FALTAN      5

int cargarPersonas(tVectorPersona *v, const char *nomArch, int *nroLinea);
int crearArchivoTexto(const char *nombre, const char *contenido);
void mostrarVectorPer(const tVectorPersona *v);

int main(void)
{
    tVectorPersona  v;
    char            nomArch[TAM_NOMBRE_ARCH];
    int             rc;
    int             nroLinea;

    if(!crearArchivoTexto("personas.txt",
                          "4\n30111222|Gomez, Ana|21\n27999888|Perez, Juan Carlos|45\n"
                          "35000111|Diaz, Sol|19\n29444555|Ruiz, Leo|33\n") ||
       !crearArchivoTexto("mal.txt", "3\n30111222|Gomez, Ana|21\n27999888 Perez 45\n35000111|Diaz, Sol|19\n") ||
       !crearArchivoTexto("faltan.txt", "3\n40123456|Sosa, Eva|20\n"))
    {
        fprintf(stderr, "ERROR - no se pudo crear el lote de prueba.\n");
        return 1;
    }
    while(scanf("%39s", nomArch) == 1)
    {
        rc = cargarPersonas(&v, nomArch, &nroLinea);
        if(rc == ERR_ARCHIVO)
        {
            printf("%s: no se pudo abrir\n", nomArch);
        }
        else if(rc == ERR_CANTIDAD || rc == ERR_MEMORIA)
        {
            printf("%s: cantidad invalida o sin memoria\n", nomArch);
        }
        else if(rc == ERR_REGISTRO)
        {
            printf("%s: la linea %d no tiene el formato dni|nombre|edad\n", nomArch, nroLinea);
        }
        else
        {
            printf("%s: %s\n", nomArch, rc == ERR_FALTAN ? "faltan registros" : "carga completa");
            mostrarVectorPer(&v);
            destruirVectorPer(&v);
        }
    }
    return 0;
}

int cargarPersonas(tVectorPersona *v, const char *nomArch, int *nroLinea)
{
    FILE       *pf;
    char        linea[TAM_LINEA];
    tPersona    per;
    int         cantidad;

    *nroLinea = 1;
    if((pf = fopen(nomArch, "r")) == NULL)
    {
        return ERR_ARCHIVO;
    }
    if(fgets(linea, sizeof(linea), pf) == NULL || sscanf(linea, "%d", &cantidad) != 1 ||
       !crearVectorPer(v, cantidad))
    {
        fclose(pf);
        return ERR_CANTIDAD;
    }
    while(!vectorPerLleno(v) && fgets(linea, sizeof(linea), pf) != NULL)
    {
        (*nroLinea)++;
        if(trozarPersona(linea, &per) != TODO_OK)
        {
            fclose(pf);
            destruirVectorPer(v);
            return ERR_REGISTRO;
        }
        insertarEnOrdenPer(v, &per);
    }
    fclose(pf);
    return vectorPerLleno(v) ? CARGA_OK : ERR_FALTAN;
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

void mostrarVectorPer(const tVectorPersona *v)
{
    int         i;
    tPersona    per;

    for(i = 0; i < cantidadElementosPer(v); i++)
    {
        verElementoPer(v, i, &per);
        mostrarPersona(&per);
    }
}
