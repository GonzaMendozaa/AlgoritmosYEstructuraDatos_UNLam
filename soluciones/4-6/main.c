/* ------------------------------------------------------------------------
 *  main.c     Ejercicio 4.6 - las tres agrupaciones más votadas por distrito
 *  1) agrupaciones.txt -> vectores de números y nombres (validando).
 *  2) votos.dat        -> matriz de votos [agrupación][distrito] (validando).
 *  3) de la matriz a una lista ordenada por distrito, votos (de mayor a
 *     menor) y nombre, dejando en todo momento a lo sumo las tres ganadoras
 *     de cada distrito (más las empatadas con la tercera).
 *  Primero se crea un lote de prueba con errores de todo tipo.
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "lista.h"

#define MAX_AGRUP       25
#define MAX_DISTRITO    20
#define MAX_REGION      9
#define MAX_NAGRUP      9999
#define TAM_NOMBRE      61
#define TAM_ORDEN       26          /* 25 caracteres para ordenar + '\0' */
#define TAM_LINEA       100
#define GANADORAS       3
#define TODO_OK         0
#define ERR_ARCHIVO     1
#define ERR_VACIO       2
#define ERR_MEMORIA     3

typedef struct
{
    int     nagrup;
    int     region;
    int     distri;
} tVoto;

typedef struct
{
    int     distri;
    int     votos;
    int     totalPais;
    char    nombre[TAM_ORDEN];
} tResultado;

int crearLote(void);
int leerAgrupaciones(const char *nomArch, int numeros[], char nombres[][TAM_NOMBRE], int *cant);
int leerVotos(const char *nomArch, const int numeros[], int cant, int votos[][MAX_DISTRITO]);
int buscarNumero(const int numeros[], int cant, int nagrup);
int armarLista(tLista *lista, char nombres[][TAM_NOMBRE], int cant, int votos[][MAX_DISTRITO]);
int insertarGanadora(tLista *lista, const tResultado *res);
int compararResultados(const void *a, const void *b);
void mostrarResultados(const tLista *lista);

int main(void)
{
    int     numeros[MAX_AGRUP];
    char    nombres[MAX_AGRUP][TAM_NOMBRE];
    int     votos[MAX_AGRUP][MAX_DISTRITO] = { { 0 } };
    int     cant = 0;
    int     rc;
    tLista  lista;

    if((rc = crearLote()) != TODO_OK)
    {
        return rc;
    }
    if((rc = leerAgrupaciones("agrupaciones.txt", numeros, nombres, &cant)) != TODO_OK ||
       (rc = leerVotos("votos.dat", numeros, cant, votos)) != TODO_OK)
    {
        return rc;
    }
    crearLista(&lista);
    if((rc = armarLista(&lista, nombres, cant, votos)) == TODO_OK)
    {
        mostrarResultados(&lista);
    }
    vaciarLista(&lista);
    return rc;
}

/* Línea: número pegado al nombre, sin separador. Ej.: 1028Celeste y Blanca */
int leerAgrupaciones(const char *nomArch, int numeros[], char nombres[][TAM_NOMBRE], int *cant)
{
    FILE   *pf;
    char    linea[TAM_LINEA];
    char   *aux;
    int     nroLinea = 0;
    int     num;
    int     i;

    if((pf = fopen(nomArch, "r")) == NULL)
    {
        printf("ERROR: no existe %s\n", nomArch);
        return ERR_ARCHIVO;
    }
    *cant = 0;
    while(fgets(linea, sizeof(linea), pf) != NULL)
    {
        nroLinea++;
        if((aux = strchr(linea, '\n')) != NULL)
        {
            *aux = '\0';
        }
        aux = linea;
        while(isdigit((unsigned char)*aux))
        {
            aux++;
        }
        if(aux == linea || sscanf(linea, "%d", &num) != 1 || num > MAX_NAGRUP)
        {
            printf("agrupaciones linea %d: falta el numero o es invalido (\"%s\")\n", nroLinea, linea);
        }
        else if(*aux == '\0')
        {
            printf("agrupaciones linea %d: la agrupacion %d no tiene nombre\n", nroLinea, num);
        }
        else if(buscarNumero(numeros, *cant, num) >= 0)
        {
            printf("agrupaciones linea %d: el numero %d esta repetido\n", nroLinea, num);
        }
        else
        {
            for(i = 0; i < *cant && strcmp(nombres[i], aux) != 0; i++)
            {
            }
            if(i < *cant)
            {
                printf("agrupaciones linea %d: el nombre \"%s\" esta repetido\n", nroLinea, aux);
            }
            else if(*cant == MAX_AGRUP)
            {
                printf("agrupaciones linea %d: se supero el maximo de %d agrupaciones\n", nroLinea, MAX_AGRUP);
            }
            else
            {
                numeros[*cant] = num;
                strncpy(nombres[*cant], aux, TAM_NOMBRE - 1);
                nombres[*cant][TAM_NOMBRE - 1] = '\0';
                (*cant)++;
            }
        }
    }
    fclose(pf);
    if(*cant == 0)
    {
        printf("ERROR: %s no tiene agrupaciones validas\n", nomArch);
        return ERR_VACIO;
    }
    return TODO_OK;
}

int buscarNumero(const int numeros[], int cant, int nagrup)
{
    int i;

    for(i = 0; i < cant; i++)
    {
        if(numeros[i] == nagrup)
        {
            return i;
        }
    }
    return -1;
}

int leerVotos(const char *nomArch, const int numeros[], int cant, int votos[][MAX_DISTRITO])
{
    FILE   *pf;
    tVoto   voto;
    int     nroReg = 0;
    int     validos = 0;
    int     pos;

    if((pf = fopen(nomArch, "rb")) == NULL)
    {
        printf("ERROR: no existe %s\n", nomArch);
        return ERR_ARCHIVO;
    }
    while(fread(&voto, sizeof(voto), 1, pf) == 1)
    {
        nroReg++;
        if((pos = buscarNumero(numeros, cant, voto.nagrup)) < 0)
        {
            printf("voto %d: la agrupacion %d no existe\n", nroReg, voto.nagrup);
        }
        else if(voto.distri < 1 || voto.distri > MAX_DISTRITO)
        {
            printf("voto %d: distrito %d fuera de rango\n", nroReg, voto.distri);
        }
        else if(voto.region < 1 || voto.region > MAX_REGION)
        {
            printf("voto %d: region %d fuera de rango\n", nroReg, voto.region);
        }
        else
        {
            votos[pos][voto.distri - 1]++;
            validos++;
        }
    }
    fclose(pf);
    if(validos == 0)
    {
        printf("ERROR: %s no tiene votos validos\n", nomArch);
        return ERR_VACIO;
    }
    return TODO_OK;
}

/* distrito ascendente, votos descendente, nombre ascendente */
int compararResultados(const void *a, const void *b)
{
    const tResultado *r1 = (const tResultado *)a;
    const tResultado *r2 = (const tResultado *)b;

    if(r1->distri != r2->distri)
    {
        return r1->distri - r2->distri;
    }
    if(r1->votos != r2->votos)
    {
        return r2->votos - r1->votos;
    }
    return strcmp(r1->nombre, r2->nombre);
}

/* Inserta en orden y poda el distrito: se quedan las tres primeras y las que
   empatan con la tercera. */
int insertarGanadora(tLista *lista, const tResultado *res)
{
    tLista  *p = lista;
    tNodo   *aux;
    int      puesto = 0;
    int      votosTercera = -1;

    if(insertarEnOrden(lista, res, sizeof(*res), compararResultados, NULL) == SIN_MEM)
    {
        return ERR_MEMORIA;
    }
    while(*p && ((tResultado *)(*p)->info)->distri < res->distri)
    {
        p = &(*p)->sig;
    }
    while(*p && ((tResultado *)(*p)->info)->distri == res->distri)
    {
        puesto++;
        if(puesto == GANADORAS)
        {
            votosTercera = ((tResultado *)(*p)->info)->votos;
        }
        if(puesto > GANADORAS && ((tResultado *)(*p)->info)->votos < votosTercera)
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

int armarLista(tLista *lista, char nombres[][TAM_NOMBRE], int cant, int votos[][MAX_DISTRITO])
{
    tResultado  res;
    int         a, d;
    int         total;

    for(a = 0; a < cant; a++)
    {
        total = 0;
        for(d = 0; d < MAX_DISTRITO; d++)
        {
            total += votos[a][d];
        }
        for(d = 0; d < MAX_DISTRITO; d++)
        {
            if(votos[a][d] > 0)
            {
                res.distri = d + 1;
                res.votos = votos[a][d];
                res.totalPais = total;
                strncpy(res.nombre, nombres[a], TAM_ORDEN - 1);
                res.nombre[TAM_ORDEN - 1] = '\0';
                if(insertarGanadora(lista, &res) != TODO_OK)
                {
                    return ERR_MEMORIA;
                }
            }
        }
    }
    return TODO_OK;
}

void mostrarResultados(const tLista *lista)
{
    const tResultado   *res;
    int                 distrito = 0;

    while(*lista)
    {
        res = (const tResultado *)(*lista)->info;
        if(res->distri != distrito)
        {
            distrito = res->distri;
            printf("\nDistrito %d\n", distrito);
        }
        printf("  %-25s %4d votos (en el pais: %d)\n", res->nombre, res->votos, res->totalPais);
        lista = &(*lista)->sig;
    }
}

int crearLote(void)
{
    static const char *texto =
        "1028Celeste y Blanca\n"
        "4Verde\n"
        "125Union por Todos y Para Todos los Socios\n"
        "Sin Numero\n"
        "4Verde Otra Vez\n"
        "77Celeste y Blanca\n"
        "300\n"
        "9Roja\n"
        "51Azul\n";
    /* distrito 1: 1028 x4, 4 x3, 125 x2, 9 x2, 51 x1 -> quedan 1028, 4, 125 y 9 (empate)
       distrito 2: 9 x3, 51 x3, 4 x3, 125 x1        -> empatan tres primeras
       distrito 3: 125 x2, 4 x1                      -> solo dos agrupaciones */
    static const int lote[][3] = {
        {1028, 1, 1}, {1028, 2, 1}, {4, 1, 1}, {125, 3, 1}, {1028, 1, 1}, {9, 1, 1}, {4, 2, 1},
        {125, 1, 1}, {9, 4, 1}, {51, 1, 1}, {1028, 5, 1}, {4, 1, 1},
        {9, 1, 2}, {51, 1, 2}, {4, 1, 2}, {9, 2, 2}, {51, 2, 2}, {4, 2, 2}, {9, 3, 2}, {51, 3, 2},
        {4, 3, 2}, {125, 3, 2},
        {125, 1, 3}, {125, 2, 3}, {4, 1, 3},
        {300, 1, 1}, {1028, 1, 25}, {4, 0, 2}
    };
    FILE   *pf;
    tVoto   voto;
    int     i;

    if((pf = fopen("agrupaciones.txt", "w")) == NULL)
    {
        return ERR_ARCHIVO;
    }
    fputs(texto, pf);
    fclose(pf);
    if((pf = fopen("votos.dat", "wb")) == NULL)
    {
        return ERR_ARCHIVO;
    }
    for(i = 0; i < (int)(sizeof(lote) / sizeof(lote[0])); i++)
    {
        voto.nagrup = lote[i][0];
        voto.region = lote[i][1];
        voto.distri = lote[i][2];
        fwrite(&voto, sizeof(voto), 1, pf);
    }
    fclose(pf);
    return TODO_OK;
}
