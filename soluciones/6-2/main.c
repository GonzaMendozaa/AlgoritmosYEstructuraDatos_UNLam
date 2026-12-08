/* ------------------------------------------------------------------------
 *  main.c     Ejercicio 6.2 - archivo de empleados con índice en un ABB
 *  El árbol sólo guarda la clave (legajo) y el número de registro.
 *  Primero se genera el archivo de prueba (desordenado); después se lo
 *  abre y se carga el índice. Cada línea de la entrada es una opción:
 *      1 registro            alta (si el legajo no existe): al final del archivo
 *      2 legajo              buscar y mostrar
 *      3 / 4 / 5             mostrar el archivo en orden / preorden / posorden
 *      6 legajo|dd/mm/aaaa   asignar la fecha de baja
 *  Al terminar se genera un archivo nuevo ordenado por legajo.
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arbol.h"
#include "empleado.h"

#define TAM_LINEA       200
#define ARCH_EMPLEADOS  "empleados.dat"
#define ARCH_ORDENADO   "empleadosOrd.dat"
#define TODO_OK         0
#define ERR_ARCHIVO     1
#define ERR_MEMORIA     2

typedef struct
{
    char        legajo[TAM_LEGAJO];
    unsigned    nroReg;
} tIndice;

int crearLote(const char *nomArch);
int compararIndices(const void *a, const void *b);
int cargarIndice(FILE *pf, tArbolBinBusq *indice);
int leerRegistro(FILE *pf, unsigned nroReg, tEmpleado *emp);
void altaEmpleado(FILE *pf, tArbolBinBusq *indice, char *registro);
void buscarEmpleado(FILE *pf, const tArbolBinBusq *indice, char *legajo);
void bajaEmpleado(FILE *pf, const tArbolBinBusq *indice, char *texto);
void mostrarDesdeIndice(void *info, unsigned tam, unsigned nivel, void *params);
void grabarDesdeIndice(void *info, unsigned tam, unsigned nivel, void *params);
int generarOrdenado(FILE *pf, const tArbolBinBusq *indice, const char *nomArch);
void sacarSalto(char *s);

typedef struct
{
    FILE    *origen;
    FILE    *destino;
} tCopia;

int main(void)
{
    tArbolBinBusq   indice;
    FILE           *pf;
    char            linea[TAM_LINEA];
    char           *resto;
    int             op;

    if(crearLote(ARCH_EMPLEADOS) != TODO_OK)
    {
        return ERR_ARCHIVO;
    }
    if((pf = fopen(ARCH_EMPLEADOS, "r+b")) == NULL)
    {
        fprintf(stderr, "ERROR - no se pudo abrir %s.\n", ARCH_EMPLEADOS);
        return ERR_ARCHIVO;
    }
    crearArbolBinBusq(&indice);
    if(cargarIndice(pf, &indice) != TODO_OK)
    {
        fclose(pf);
        vaciarArbolBin(&indice);
        return ERR_MEMORIA;
    }
    printf("Indice cargado: %u claves, altura %u\n", cantNodosArbolBin(&indice), alturaArbolBin(&indice));
    while(fgets(linea, TAM_LINEA, stdin))
    {
        sacarSalto(linea);
        op = (int)strtol(linea, &resto, 10);
        while(*resto == ' ')
        {
            resto++;
        }
        switch(op)
        {
            case 1:
                altaEmpleado(pf, &indice, resto);
                break;
            case 2:
                buscarEmpleado(pf, &indice, resto);
                break;
            case 3:
                printf("== En orden\n");
                recorrerEnOrdenArbolBinBusq(&indice, pf, mostrarDesdeIndice);
                break;
            case 4:
                printf("== Preorden\n");
                recorrerPreOrdenArbolBinBusq(&indice, pf, mostrarDesdeIndice);
                break;
            case 5:
                printf("== Posorden\n");
                recorrerPosOrdenArbolBinBusq(&indice, pf, mostrarDesdeIndice);
                break;
            case 6:
                bajaEmpleado(pf, &indice, resto);
                break;
            default:
                fprintf(stderr, "ERROR - opcion %d invalida.\n", op);
        }
    }
    if(generarOrdenado(pf, &indice, ARCH_ORDENADO) == TODO_OK)
    {
        printf("Se genero %s ordenado por legajo.\n", ARCH_ORDENADO);
    }
    fclose(pf);
    vaciarArbolBin(&indice);
    remove(ARCH_EMPLEADOS);
    remove(ARCH_ORDENADO);
    return TODO_OK;
}

void sacarSalto(char *s)
{
    char    *salto = strchr(s, '\n');

    if(salto)
    {
        *salto = '\0';
    }
}

int compararIndices(const void *a, const void *b)
{
    return strcmp(((const tIndice *)a)->legajo, ((const tIndice *)b)->legajo);
}

/* Lee el archivo de punta a punta: cada registro aporta su legajo y su posición */
int cargarIndice(FILE *pf, tArbolBinBusq *indice)
{
    tEmpleado   emp;
    tIndice     ind;
    int         rc;

    fseek(pf, 0L, SEEK_SET);
    ind.nroReg = 0;
    while(fread(&emp, sizeof(emp), 1, pf) == 1)
    {
        strcpy(ind.legajo, emp.legajo);
        rc = insertarArbolBinBusq(indice, &ind, sizeof(ind), compararIndices);
        if(rc == SIN_MEM)
        {
            fprintf(stderr, "ERROR - sin memoria para el indice.\n");
            return ERR_MEMORIA;
        }
        if(rc == CLA_DUP)
        {
            printf("Aviso: el legajo %s esta repetido en el registro %u (se ignora)\n", ind.legajo, ind.nroReg);
        }
        ind.nroReg++;
    }
    return TODO_OK;
}

int leerRegistro(FILE *pf, unsigned nroReg, tEmpleado *emp)
{
    fseek(pf, (long)nroReg * (long)sizeof(tEmpleado), SEEK_SET);
    return fread(emp, sizeof(tEmpleado), 1, pf) == 1;
}

void altaEmpleado(FILE *pf, tArbolBinBusq *indice, char *registro)
{
    tEmpleado   emp;
    tIndice     ind;
    int         cod;

    if((cod = trozarEmpleado(registro, &emp)) != EMP_OK)
    {
        printf("Alta rechazada: %s\n", mensajeErrorEmpleado(cod));
        return;
    }
    strcpy(ind.legajo, emp.legajo);
    if(buscarElemArbolBinBusq(indice, &ind, sizeof(ind), compararIndices))
    {
        printf("Alta rechazada: el legajo %s ya existe\n", emp.legajo);
        return;
    }
    fseek(pf, 0L, SEEK_END);
    ind.nroReg = (unsigned)(ftell(pf) / (long)sizeof(tEmpleado));
    if(insertarArbolBinBusq(indice, &ind, sizeof(ind), compararIndices) != TODO_BIEN)
    {
        fprintf(stderr, "ERROR - sin memoria.\n");
        return;
    }
    fwrite(&emp, sizeof(emp), 1, pf);
    printf("Alta de %s en el registro %u\n", emp.legajo, ind.nroReg);
}

void buscarEmpleado(FILE *pf, const tArbolBinBusq *indice, char *legajo)
{
    tIndice     ind;
    tEmpleado   emp;

    strncpy(ind.legajo, legajo, TAM_LEGAJO - 1);
    ind.legajo[TAM_LEGAJO - 1] = '\0';
    if(!buscarElemArbolBinBusq(indice, &ind, sizeof(ind), compararIndices))
    {
        printf("%s: no existe\n", ind.legajo);
        return;
    }
    if(!leerRegistro(pf, ind.nroReg, &emp))
    {
        fprintf(stderr, "ERROR - no se pudo leer el registro %u.\n", ind.nroReg);
        return;
    }
    printf("%s (registro %u): ", ind.legajo, ind.nroReg);
    mostrarEmpleado(&emp);
}

void bajaEmpleado(FILE *pf, const tArbolBinBusq *indice, char *texto)
{
    tIndice     ind;
    tEmpleado   emp;
    tFecha      baja;
    char       *sep = strchr(texto, '|');

    if(!sep || !leerFecha(sep + 1, &baja))
    {
        printf("Baja rechazada: falta el legajo o la fecha es invalida\n");
        return;
    }
    *sep = '\0';
    strncpy(ind.legajo, texto, TAM_LEGAJO - 1);
    ind.legajo[TAM_LEGAJO - 1] = '\0';
    if(!buscarElemArbolBinBusq(indice, &ind, sizeof(ind), compararIndices))
    {
        printf("Baja rechazada: %s no existe\n", ind.legajo);
        return;
    }
    leerRegistro(pf, ind.nroReg, &emp);
    if(emp.baja.anio)
    {
        printf("Baja rechazada: %s ya tiene fecha de baja\n", ind.legajo);
        return;
    }
    if(compararFechas(&baja, &emp.alta) < 0)
    {
        printf("Baja rechazada: la baja de %s es anterior a su alta\n", ind.legajo);
        return;
    }
    emp.baja = baja;
    fseek(pf, (long)ind.nroReg * (long)sizeof(tEmpleado), SEEK_SET);
    fwrite(&emp, sizeof(emp), 1, pf);
    printf("Baja de %s registrada\n", ind.legajo);
}

void mostrarDesdeIndice(void *info, unsigned tam, unsigned nivel, void *params)
{
    tEmpleado   emp;

    if(leerRegistro((FILE *)params, ((tIndice *)info)->nroReg, &emp))
    {
        printf("   [%u] ", ((tIndice *)info)->nroReg);
        mostrarEmpleado(&emp);
    }
}

void grabarDesdeIndice(void *info, unsigned tam, unsigned nivel, void *params)
{
    tCopia      *c = (tCopia *)params;
    tEmpleado    emp;

    if(leerRegistro(c->origen, ((tIndice *)info)->nroReg, &emp))
    {
        fwrite(&emp, sizeof(emp), 1, c->destino);
    }
}

/* El recorrido en orden del índice da los registros ordenados por legajo */
int generarOrdenado(FILE *pf, const tArbolBinBusq *indice, const char *nomArch)
{
    tCopia      c;
    tEmpleado   emp;

    c.origen = pf;
    if((c.destino = fopen(nomArch, "wb")) == NULL)
    {
        fprintf(stderr, "ERROR - no se pudo crear %s.\n", nomArch);
        return ERR_ARCHIVO;
    }
    recorrerEnOrdenArbolBinBusq(indice, &c, grabarDesdeIndice);
    fclose(c.destino);
    if((c.destino = fopen(nomArch, "rb")) == NULL)
    {
        return ERR_ARCHIVO;
    }
    printf("== %s\n", nomArch);
    while(fread(&emp, sizeof(emp), 1, c.destino) == 1)
    {
        printf("   ");
        mostrarEmpleado(&emp);
    }
    fclose(c.destino);
    return TODO_OK;
}

int crearLote(const char *nomArch)
{
    char        lote[][TAM_LINEA] = {
        "L050|Perez, Juan|Analista|01/03/2019|",
        "L030|Gomez, Ana|Gerente|15/07/2015|31/12/2022",
        "L070|Diaz, Lucia|Tecnica|10/10/2020|",
        "L020|Rossi, Marco|Operario|05/05/2018|",
        "L040|Sosa, Carla|Analista|20/02/2021|",
        "L010|Ruiz, Eva|Operaria|11/11/2011|01/01/2012"
    };
    int         cant = sizeof(lote) / sizeof(lote[0]);
    int         i;
    tEmpleado   emp;
    FILE       *pf;

    if((pf = fopen(nomArch, "wb")) == NULL)
    {
        fprintf(stderr, "ERROR - no se pudo crear %s.\n", nomArch);
        return ERR_ARCHIVO;
    }
    for(i = 0; i < cant; i++)
    {
        if(trozarEmpleado(lote[i], &emp) == EMP_OK)
        {
            fwrite(&emp, sizeof(emp), 1, pf);
        }
    }
    fclose(pf);
    return TODO_OK;
}
