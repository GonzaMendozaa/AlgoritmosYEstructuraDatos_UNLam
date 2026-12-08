/* ------------------------------------------------------------------------
 *  main.c     Repaso 3 - cargar un TDA VECTOR desde un archivo de texto
 *  Crea un lote de archivos de prueba y después carga los que se piden
 *  por la entrada estándar (un nombre por línea).
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include "cargar.h"

#define TAM_NOMBRE_ARCH 40

int crearLote(void);
int crearArchivoTexto(const char *nombre, const char *contenido);
void mostrarVector(const tVector *v);

int main(void)
{
    tVector v;
    char    nomArch[TAM_NOMBRE_ARCH];
    int     rc;

    if(!crearLote())
    {
        fprintf(stderr, "ERROR - no se pudo crear el lote de prueba.\n");
        return 1;
    }
    while(scanf("%39s", nomArch) == 1)
    {
        rc = cargarVectorDeTexto(&v, nomArch);
        printf("%s: %s\n", nomArch, mensajeCarga(rc));
        if(rc == CARGA_OK || rc == ERR_FALTAN || rc == AVISO_SOBRAN)
        {
            mostrarVector(&v);
            destruirVector(&v);
        }
    }
    return 0;
}

int crearLote(void)
{
    return crearArchivoTexto("numeros.txt", "3\n23\n13\n18\n") &&
           crearArchivoTexto("faltan.txt", "5\n7\n3\n") &&
           crearArchivoTexto("sobran.txt", "2\n9\n1\n4\n") &&
           crearArchivoTexto("vacio.txt", "") &&
           crearArchivoTexto("cero.txt", "0\n") &&
           crearArchivoTexto("letras.txt", "3\n10\ndiez\n30\n");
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

void mostrarVector(const tVector *v)
{
    int i;
    int num;

    printf("  %d elemento/s:", cantidadElementos(v));
    for(i = 0; i < cantidadElementos(v); i++)
    {
        verElemento(v, i, &num);
        printf(" %d", num);
    }
    printf("\n");
}
