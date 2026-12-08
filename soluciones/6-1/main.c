/* ------------------------------------------------------------------------
 *  main.c     Ejercicio 6.1 - empleados en un árbol binario de búsqueda
 *  Cada línea de la entrada es una opción del menú:
 *      1 registro    insertar (versión iterativa)
 *      2 registro    insertar (versión recursiva)
 *      3 / 4 / 5     mostrar en orden / preorden / posorden
 *      6             altura del árbol
 *      7 / 8         nodos hoja / nodos no-hoja
 *      9 / 10        nodos con sólo hijo izquierdo / con hijo izquierdo
 *      11 h          podar para que la altura no supere h
 *      12 h          podar las ramas de altura h o menor
 *      13            eliminar todos los nodos
 *      14            mostrar la forma del árbol (legajos)
 *  registro: legajo|apellido y nombre|cargo|dd/mm/aaaa|dd/mm/aaaa
 *  Al terminar se graba el árbol en preorden en un archivo binario.
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arbol.h"
#include "empleado.h"

#define TAM_LINEA       200
#define ARCH_EMPLEADOS  "empleados.dat"
#define TODO_OK         0
#define ERR_ARCHIVO     1

typedef int (*tCondicion)(const tNodoArbol *);

void procesarOpcion(tArbolBinBusq *arbol, int op, char *resto);
void cargar(tArbolBinBusq *arbol, char *registro, int recursiva);
void mostrarNodo(void *info, unsigned tam, unsigned nivel, void *params);
void mostrarConForma(void *info, unsigned tam, unsigned nivel, void *params);
int mostrarSi(const tArbolBinBusq *p, tCondicion condicion);
int esHoja(const tNodoArbol *n);
int noEsHoja(const tNodoArbol *n);
int soloHijoIzq(const tNodoArbol *n);
int tieneHijoIzq(const tNodoArbol *n);
int podarHastaAltura(tArbolBinBusq *p, int h);
int podarRamasDeAltura(tArbolBinBusq *p, unsigned h);
void grabarNodo(void *info, unsigned tam, unsigned nivel, void *params);
int grabarArbol(const tArbolBinBusq *arbol, const char *nomArch);
int mostrarArchivo(const char *nomArch);

int main(void)
{
    tArbolBinBusq   arbol;
    char            linea[TAM_LINEA];
    char           *resto;
    int             op;

    crearArbolBinBusq(&arbol);
    while(fgets(linea, TAM_LINEA, stdin))
    {
        op = (int)strtol(linea, &resto, 10);
        while(*resto == ' ')
        {
            resto++;
        }
        procesarOpcion(&arbol, op, resto);
    }
    if(grabarArbol(&arbol, ARCH_EMPLEADOS) != TODO_OK)
    {
        vaciarArbolBin(&arbol);
        return 1;
    }
    printf("\n== Archivo %s (grabado en preorden)\n", ARCH_EMPLEADOS);
    mostrarArchivo(ARCH_EMPLEADOS);
    vaciarArbolBin(&arbol);
    remove(ARCH_EMPLEADOS);
    return 0;
}

void procesarOpcion(tArbolBinBusq *arbol, int op, char *resto)
{
    int     n;

    switch(op)
    {
        case 1:
        case 2:
            cargar(arbol, resto, op == 2);
            break;
        case 3:
            printf("== En orden\n");
            recorrerEnOrdenArbolBinBusq(arbol, NULL, mostrarNodo);
            break;
        case 4:
            printf("== Preorden\n");
            recorrerPreOrdenArbolBinBusq(arbol, NULL, mostrarNodo);
            break;
        case 5:
            printf("== Posorden\n");
            recorrerPosOrdenArbolBinBusq(arbol, NULL, mostrarNodo);
            break;
        case 6:
            printf("== Altura: %u\n", alturaArbolBin(arbol));
            break;
        case 7:
            printf("== Hojas\n");
            printf("   (%d)\n", mostrarSi(arbol, esHoja));
            break;
        case 8:
            printf("== No hojas\n");
            printf("   (%d)\n", mostrarSi(arbol, noEsHoja));
            break;
        case 9:
            printf("== Solo hijo por izquierda\n");
            printf("   (%d)\n", mostrarSi(arbol, soloHijoIzq));
            break;
        case 10:
            printf("== Con hijo por izquierda\n");
            printf("   (%d)\n", mostrarSi(arbol, tieneHijoIzq));
            break;
        case 11:
            n = atoi(resto);
            printf("== Podar para que la altura no supere %d: ", n);
            printf("%d nodos eliminados\n", podarHastaAltura(arbol, n));
            break;
        case 12:
            n = atoi(resto);
            printf("== Podar las ramas de altura %d o menor: ", n);
            printf("%d nodos eliminados\n", podarRamasDeAltura(arbol, (unsigned)n));
            break;
        case 13:
            printf("== Eliminar todos: %d nodos eliminados\n", vaciarArbolBin(arbol));
            break;
        case 14:
            printf("== Forma (en orden inverso)\n");
            recorrerEnOrdenInversoArbolBinBusq(arbol, NULL, mostrarConForma);
            break;
        default:
            fprintf(stderr, "ERROR - opcion %d invalida.\n", op);
    }
}

void cargar(tArbolBinBusq *arbol, char *registro, int recursiva)
{
    tEmpleado   emp;
    int         cod;

    if((cod = trozarEmpleado(registro, &emp)) != EMP_OK)
    {
        printf("Rechazado: %s\n", mensajeErrorEmpleado(cod));
        fprintf(stderr, "ERROR - registro invalido.\n");
        return;
    }
    if(recursiva)
    {
        cod = insertarRecArbolBinBusq(arbol, &emp, sizeof(emp), compararLegajos);
    }
    else
    {
        cod = insertarArbolBinBusq(arbol, &emp, sizeof(emp), compararLegajos);
    }
    if(cod == CLA_DUP)
    {
        printf("Rechazado: el legajo %s ya existe\n", emp.legajo);
    }
    else if(cod == SIN_MEM)
    {
        fprintf(stderr, "ERROR - sin memoria.\n");
    }
    else
    {
        printf("Cargado %s (%s)\n", emp.legajo, recursiva ? "recursiva" : "iterativa");
    }
}

void mostrarNodo(void *info, unsigned tam, unsigned nivel, void *params)
{
    printf("   ");
    mostrarEmpleado((const tEmpleado *)info);
}

void mostrarConForma(void *info, unsigned tam, unsigned nivel, void *params)
{
    printf("%*s-%s-\n", (int)(nivel * 3), "", ((const tEmpleado *)info)->legajo);
}

/* Recorre en orden y muestra los nodos que cumplen la condición */
int mostrarSi(const tArbolBinBusq *p, tCondicion condicion)
{
    int     cant;

    if(!*p)
    {
        return 0;
    }
    cant = mostrarSi(&(*p)->izq, condicion);
    if(condicion(*p))
    {
        printf("   %s\n", ((const tEmpleado *)(*p)->info)->legajo);
        cant++;
    }
    return cant + mostrarSi(&(*p)->der, condicion);
}

int esHoja(const tNodoArbol *n)
{
    return !n->izq && !n->der;
}

int noEsHoja(const tNodoArbol *n)
{
    return n->izq || n->der;
}

int soloHijoIzq(const tNodoArbol *n)
{
    return n->izq && !n->der;
}

int tieneHijoIzq(const tNodoArbol *n)
{
    return n->izq != NULL;
}

/* Deja el árbol con altura h como máximo: todo lo que está en el nivel h o
   más abajo (niveles desde 0) se elimina. */
int podarHastaAltura(tArbolBinBusq *p, int h)
{
    if(!*p)
    {
        return 0;
    }
    if(h <= 0)
    {
        return vaciarArbolBin(p);
    }
    return podarHastaAltura(&(*p)->izq, h - 1) + podarHastaAltura(&(*p)->der, h - 1);
}

/* Elimina cada rama (subárbol) cuya altura sea h o menor */
int podarRamasDeAltura(tArbolBinBusq *p, unsigned h)
{
    if(!*p)
    {
        return 0;
    }
    if(alturaArbolBin(p) <= h)
    {
        return vaciarArbolBin(p);
    }
    return podarRamasDeAltura(&(*p)->izq, h) + podarRamasDeAltura(&(*p)->der, h);
}

void grabarNodo(void *info, unsigned tam, unsigned nivel, void *params)
{
    fwrite(info, tam, 1, (FILE *)params);
}

/* En preorden: al volver a cargar el archivo en ese orden se obtiene el mismo árbol */
int grabarArbol(const tArbolBinBusq *arbol, const char *nomArch)
{
    FILE    *pf;

    if((pf = fopen(nomArch, "wb")) == NULL)
    {
        fprintf(stderr, "ERROR - no se pudo crear %s.\n", nomArch);
        return ERR_ARCHIVO;
    }
    recorrerPreOrdenArbolBinBusq(arbol, pf, grabarNodo);
    fclose(pf);
    return TODO_OK;
}

int mostrarArchivo(const char *nomArch)
{
    FILE        *pf;
    tEmpleado    emp;
    int          cant = 0;

    if((pf = fopen(nomArch, "rb")) == NULL)
    {
        fprintf(stderr, "ERROR - no se pudo abrir %s.\n", nomArch);
        return ERR_ARCHIVO;
    }
    while(fread(&emp, sizeof(emp), 1, pf) == 1)
    {
        printf("   ");
        mostrarEmpleado(&emp);
        cant++;
    }
    fclose(pf);
    printf("   (%d registros)\n", cant);
    return TODO_OK;
}
