/* ------------------------------------------------------------------------
 *  cargar.c
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include "cargar.h"

/* Crea el vector con la capacidad que indica la primera línea y lo llena.
   Si devuelve CARGA_OK, AVISO_SOBRAN o ERR_FALTAN el vector quedó creado
   (con lo que se pudo leer) y hay que destruirlo; con los otros errores, no. */
int cargarVectorDeTexto(tVector *v, const char *nomArch)
{
    FILE   *pf;
    char    linea[TAM_LINEA];
    int     cantidad;
    int     num;
    int     leidos = 0;
    int     rc = CARGA_OK;

    if((pf = fopen(nomArch, "r")) == NULL)
    {
        return ERR_ARCHIVO;
    }
    if(fgets(linea, sizeof(linea), pf) == NULL || sscanf(linea, "%d", &cantidad) != 1 || cantidad <= 0)
    {
        fclose(pf);
        return ERR_CANTIDAD;
    }
    if(!crearVector(v, cantidad))
    {
        fclose(pf);
        return ERR_MEMORIA;
    }
    while(rc == CARGA_OK && leidos < cantidad && fgets(linea, sizeof(linea), pf) != NULL)
    {
        if(sscanf(linea, "%d", &num) != 1)
        {
            rc = ERR_REGISTRO;
        }
        else
        {
            insertarEnOrden(v, num);
            leidos++;
        }
    }
    if(rc == CARGA_OK && leidos < cantidad)
    {
        rc = ERR_FALTAN;
    }
    else if(rc == CARGA_OK && fgets(linea, sizeof(linea), pf) != NULL)
    {
        rc = AVISO_SOBRAN;
    }
    fclose(pf);
    if(rc == ERR_REGISTRO)
    {
        destruirVector(v);
    }
    return rc;
}

const char *mensajeCarga(int codigo)
{
    switch(codigo)
    {
        case CARGA_OK:      return "carga completa";
        case ERR_ARCHIVO:   return "no se pudo abrir el archivo";
        case ERR_CANTIDAD:  return "la primera linea no es una cantidad valida";
        case ERR_MEMORIA:   return "sin memoria para el vector";
        case ERR_REGISTRO:  return "hay un registro que no es un numero: se descarta la carga";
        case ERR_FALTAN:    return "el archivo tiene menos registros que los indicados";
        case AVISO_SOBRAN:  return "el archivo tiene mas registros que los indicados: se ignoran";
    }
    return "codigo desconocido";
}
