/* ------------------------------------------------------------------------
 *  main.c     Ejercicio 4.7 - los cinco productos preferidos por zona
 *  - leerProductos: productos.txt (prod~denominación) a dos vectores, con
 *    trozarProducto separando y validando los campos.
 *  - leerEncuesta: encuesta.dat (prod, encuestador, zona) acumulando
 *    preferencias en una matriz [producto][zona].
 *  - armarInforme: de la matriz a una lista ordenada por zona, cantidad (de
 *    mayor a menor) y denominación, que guarda a lo sumo los cinco primeros
 *    de cada zona más los que empatan con el quinto.
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include <string.h>
#include "lista.h"

#define MAX_PROD        30
#define MAX_ZONA        20
#define MAX_ENCU        197
#define TAM_PROD        9           /* hasta 8 caracteres + '\0' */
#define TAM_DENO        41
#define TAM_LINEA       100
#define PREFERIDOS      5
#define TODO_OK         0
#define ERR_ARCHIVO     1
#define ERR_VACIO       2
#define ERR_MEMORIA     3
#define CAMPO_OK        0
#define CAMPO_MAL       1

typedef struct
{
    char    prod[TAM_PROD];
    int     encu;
    int     zona;
} tEncuesta;

typedef struct
{
    int     zona;
    int     cantidad;
    char    deno[TAM_DENO];
} tPreferido;

int crearLote(void);
int trozarProducto(char *linea, char *prod, char *deno);
int leerProductos(const char *nomArch, char prods[][TAM_PROD], char denos[][TAM_DENO], int *cant);
int buscarProducto(char prods[][TAM_PROD], int cant, const char *prod);
int leerEncuesta(const char *nomArch, char prods[][TAM_PROD], int cant, int pref[][MAX_ZONA]);
int armarInforme(tLista *lista, char denos[][TAM_DENO], int cant, int pref[][MAX_ZONA]);
int insertarPreferido(tLista *lista, const tPreferido *p);
int compararPreferidos(const void *a, const void *b);
void mostrarInforme(const tLista *lista);

int main(void)
{
    char    prods[MAX_PROD][TAM_PROD];
    char    denos[MAX_PROD][TAM_DENO];
    int     pref[MAX_PROD][MAX_ZONA] = { { 0 } };
    int     cant = 0;
    int     rc;
    tLista  lista;

    if((rc = crearLote()) != TODO_OK ||
       (rc = leerProductos("productos.txt", prods, denos, &cant)) != TODO_OK ||
       (rc = leerEncuesta("encuesta.dat", prods, cant, pref)) != TODO_OK)
    {
        return rc;
    }
    crearLista(&lista);
    if((rc = armarInforme(&lista, denos, cant, pref)) == TODO_OK)
    {
        mostrarInforme(&lista);
    }
    vaciarLista(&lista);
    return rc;
}

/* prod~denominación: separa en el último '~' y valida los dos campos */
int trozarProducto(char *linea, char *prod, char *deno)
{
    char   *aux;

    if((aux = strchr(linea, '\n')) != NULL)
    {
        *aux = '\0';
    }
    if((aux = strrchr(linea, '~')) == NULL || aux[1] == '\0' || strlen(aux + 1) >= TAM_DENO)
    {
        return CAMPO_MAL;
    }
    strcpy(deno, aux + 1);
    *aux = '\0';
    if(linea[0] == '\0' || strlen(linea) >= TAM_PROD || strchr(linea, '~') != NULL)
    {
        return CAMPO_MAL;
    }
    strcpy(prod, linea);
    return CAMPO_OK;
}

int leerProductos(const char *nomArch, char prods[][TAM_PROD], char denos[][TAM_DENO], int *cant)
{
    FILE   *pf;
    char    linea[TAM_LINEA];
    char    prod[TAM_PROD];
    char    deno[TAM_DENO];
    int     nroLinea = 0;

    if((pf = fopen(nomArch, "r")) == NULL)
    {
        printf("ERROR: no existe %s\n", nomArch);
        return ERR_ARCHIVO;
    }
    *cant = 0;
    while(fgets(linea, sizeof(linea), pf) != NULL)
    {
        nroLinea++;
        if(trozarProducto(linea, prod, deno) != CAMPO_OK)
        {
            printf("productos linea %d: campos vacios o demasiado largos\n", nroLinea);
        }
        else if(buscarProducto(prods, *cant, prod) >= 0)
        {
            printf("productos linea %d: el producto %s esta repetido\n", nroLinea, prod);
        }
        else if(*cant == MAX_PROD)
        {
            printf("productos linea %d: se supero el maximo de %d productos\n", nroLinea, MAX_PROD);
        }
        else
        {
            strcpy(prods[*cant], prod);
            strcpy(denos[*cant], deno);
            (*cant)++;
        }
    }
    fclose(pf);
    if(*cant == 0)
    {
        printf("ERROR: %s no tiene productos validos\n", nomArch);
        return ERR_VACIO;
    }
    return TODO_OK;
}

int buscarProducto(char prods[][TAM_PROD], int cant, const char *prod)
{
    int i;

    for(i = 0; i < cant; i++)
    {
        if(strcmp(prods[i], prod) == 0)
        {
            return i;
        }
    }
    return -1;
}

int leerEncuesta(const char *nomArch, char prods[][TAM_PROD], int cant, int pref[][MAX_ZONA])
{
    FILE       *pf;
    tEncuesta   reg;
    int         nroReg = 0;
    int         validos = 0;
    int         pos;

    if((pf = fopen(nomArch, "rb")) == NULL)
    {
        printf("ERROR: no existe %s\n", nomArch);
        return ERR_ARCHIVO;
    }
    while(fread(&reg, sizeof(reg), 1, pf) == 1)
    {
        nroReg++;
        reg.prod[TAM_PROD - 1] = '\0';
        if((pos = buscarProducto(prods, cant, reg.prod)) < 0)
        {
            printf("encuesta %d: el producto %s no existe\n", nroReg, reg.prod);
        }
        else if(reg.zona < 1 || reg.zona > MAX_ZONA)
        {
            printf("encuesta %d: zona %d fuera de rango\n", nroReg, reg.zona);
        }
        else if(reg.encu < 1 || reg.encu > MAX_ENCU)
        {
            printf("encuesta %d: encuestador %d fuera de rango\n", nroReg, reg.encu);
        }
        else
        {
            pref[pos][reg.zona - 1]++;
            validos++;
        }
    }
    fclose(pf);
    if(validos == 0)
    {
        printf("ERROR: %s no tiene registros validos\n", nomArch);
        return ERR_VACIO;
    }
    return TODO_OK;
}

int compararPreferidos(const void *a, const void *b)
{
    const tPreferido *p1 = (const tPreferido *)a;
    const tPreferido *p2 = (const tPreferido *)b;

    if(p1->zona != p2->zona)
    {
        return p1->zona - p2->zona;
    }
    if(p1->cantidad != p2->cantidad)
    {
        return p2->cantidad - p1->cantidad;
    }
    return strcmp(p1->deno, p2->deno);
}

/* inserta en orden y deja en la zona los cinco primeros más los empatados con el quinto */
int insertarPreferido(tLista *lista, const tPreferido *pr)
{
    tLista  *p = lista;
    tNodo   *aux;
    int      puesto = 0;
    int      cantQuinto = -1;

    if(insertarEnOrden(lista, pr, sizeof(*pr), compararPreferidos, NULL) == SIN_MEM)
    {
        return ERR_MEMORIA;
    }
    while(*p && ((tPreferido *)(*p)->info)->zona < pr->zona)
    {
        p = &(*p)->sig;
    }
    while(*p && ((tPreferido *)(*p)->info)->zona == pr->zona)
    {
        puesto++;
        if(puesto == PREFERIDOS)
        {
            cantQuinto = ((tPreferido *)(*p)->info)->cantidad;
        }
        if(puesto > PREFERIDOS && ((tPreferido *)(*p)->info)->cantidad < cantQuinto)
        {
            aux = *p;
            *p = aux->sig;
            free(aux->info);
            free(aux);
        }
        else
        {
            p = &(*p)->sig;
        }
    }
    return TODO_OK;
}

int armarInforme(tLista *lista, char denos[][TAM_DENO], int cant, int pref[][MAX_ZONA])
{
    tPreferido  pr;
    int         i, z;

    for(i = 0; i < cant; i++)
    {
        for(z = 0; z < MAX_ZONA; z++)
        {
            if(pref[i][z] > 0)
            {
                pr.zona = z + 1;
                pr.cantidad = pref[i][z];
                strcpy(pr.deno, denos[i]);
                if(insertarPreferido(lista, &pr) != TODO_OK)
                {
                    return ERR_MEMORIA;
                }
            }
        }
    }
    return TODO_OK;
}

void mostrarInforme(const tLista *lista)
{
    const tPreferido   *pr;
    int                 zona = 0;

    while(*lista)
    {
        pr = (const tPreferido *)(*lista)->info;
        if(pr->zona != zona)
        {
            zona = pr->zona;
            printf("\nZona %d\n", zona);
        }
        printf("  %3d  %s\n", pr->cantidad, pr->deno);
        lista = &(*lista)->sig;
    }
}

int crearLote(void)
{
    static const char *texto =
        "K1028~Balizas Verde Agua\n"
        "A5~Cereales Rellenos de Dulce\n"
        "F125~Cable de Yeso\n"
        "B7~Galletitas de Agua\n"
        "C33~Mate Cocido\n"
        "D2~Yerba Suave\n"
        "E9~Te Verde\n"
        "PRODUCTO9~Codigo demasiado largo\n"
        "~Sin codigo\n"
        "G4~\n"
        "A5~Repetido\n";
    /* zona 1: 7 productos con 6,5,4,3,2,2,1 -> quedan 6 (empate en el quinto)
       zona 2: 2 productos */
    static const tEncuesta lote[] = {
        {"K1028", 1, 1}, {"K1028", 2, 1}, {"K1028", 3, 1}, {"K1028", 4, 1}, {"K1028", 5, 1}, {"K1028", 6, 1},
        {"A5", 1, 1}, {"A5", 2, 1}, {"A5", 3, 1}, {"A5", 4, 1}, {"A5", 5, 1},
        {"F125", 1, 1}, {"F125", 2, 1}, {"F125", 3, 1}, {"F125", 4, 1},
        {"B7", 1, 1}, {"B7", 2, 1}, {"B7", 3, 1},
        {"C33", 1, 1}, {"C33", 2, 1}, {"D2", 1, 1}, {"D2", 9, 1}, {"E9", 1, 1},
        {"C33", 7, 2}, {"E9", 8, 2}, {"E9", 9, 2},
        {"Z99", 1, 1}, {"A5", 1, 21}, {"A5", 198, 1}
    };
    FILE   *pf;

    if((pf = fopen("productos.txt", "w")) == NULL)
    {
        return ERR_ARCHIVO;
    }
    fputs(texto, pf);
    fclose(pf);
    if((pf = fopen("encuesta.dat", "wb")) == NULL)
    {
        return ERR_ARCHIVO;
    }
    fwrite(lote, sizeof(lote[0]), sizeof(lote) / sizeof(lote[0]), pf);
    fclose(pf);
    return TODO_OK;
}
