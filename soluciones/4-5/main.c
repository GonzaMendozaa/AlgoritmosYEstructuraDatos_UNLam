/* ------------------------------------------------------------------------
 *  main.c     Ejercicio 4.5 - matriz poco densa guardada en una lista
 *             Solo se guardan los valores distintos de cero, con su fila y
 *             columna, ordenados por fila y columna (el orden en que se
 *             recorre la matriz), para cortar las búsquedas lo antes posible.
 *  Menú (por la entrada): 1 f c  valor en (f, c)     2 f  fila f
 *                         3 c    columna c           4    matriz completa
 *                         0      salir
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include "lista.h"

#define FIL         6
#define COL         8
#define OP_SALIR    0
#define OP_VALOR    1
#define OP_FILA     2
#define OP_COLUMNA  3
#define OP_MATRIZ   4

typedef struct
{
    int fil;
    int col;
    int valor;
} tCelda;

int cargarLista(int m[][COL], tLista *lista);
int compararPosicion(const void *a, const void *b);
int menu(void);
int valorEn(const tLista *lista, int fil, int col);
void mostrarFila(const tLista *lista, int fil);
void mostrarColumna(const tLista *lista, int col);
void mostrarMatriz(const tLista *lista);

int main(void)
{
    int     m[FIL][COL] = {
        { 0, 0, 3, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 7 },
        { 0, 0, 0, 0, 0, 0, 0, 0 },
        { 5, 0, 0, 0, 2, 0, 0, 0 },
        { 0, 0, 9, 0, 0, 0, 0, 0 },
        { 0, 1, 0, 0, 0, 0, 4, 0 }
    };
    tLista  lista;
    int     op;
    int     f, c;

    crearLista(&lista);
    if(!cargarLista(m, &lista))
    {
        fprintf(stderr, "ERROR - sin memoria.\n");
        vaciarLista(&lista);
        return 1;
    }
    while((op = menu()) != OP_SALIR)
    {
        if(op == OP_VALOR && scanf("%d %d", &f, &c) == 2)
        {
            if(f < 0 || f >= FIL || c < 0 || c >= COL)
            {
                printf("(%d, %d) esta fuera de la matriz\n", f, c);
            }
            else
            {
                printf("valor en (%d, %d): %d\n", f, c, valorEn(&lista, f, c));
            }
        }
        else if(op == OP_FILA && scanf("%d", &f) == 1)
        {
            mostrarFila(&lista, f);
        }
        else if(op == OP_COLUMNA && scanf("%d", &c) == 1)
        {
            mostrarColumna(&lista, c);
        }
        else if(op == OP_MATRIZ)
        {
            mostrarMatriz(&lista);
        }
        else
        {
            puts("opcion invalida");
        }
    }
    vaciarLista(&lista);
    return 0;
}

int menu(void)
{
    int op;

    puts("-- 1 valor  2 fila  3 columna  4 matriz  0 salir --");
    if(scanf("%d", &op) != 1)
    {
        return OP_SALIR;
    }
    return op;
}

/* recorriendo la matriz por filas, los nodos ya quedan ordenados: alcanza con ponerAlFinal */
int cargarLista(int m[][COL], tLista *lista)
{
    tCelda  cel;

    for(cel.fil = 0; cel.fil < FIL; cel.fil++)
    {
        for(cel.col = 0; cel.col < COL; cel.col++)
        {
            cel.valor = m[cel.fil][cel.col];
            if(cel.valor != 0 && !ponerAlFinal(lista, &cel, sizeof(cel)))
            {
                return 0;
            }
        }
    }
    return 1;
}

int compararPosicion(const void *a, const void *b)
{
    const tCelda *c1 = (const tCelda *)a;
    const tCelda *c2 = (const tCelda *)b;

    return c1->fil != c2->fil ? c1->fil - c2->fil : c1->col - c2->col;
}

/* se corta en cuanto se pasa la posición buscada: si no está, vale 0 */
int valorEn(const tLista *lista, int fil, int col)
{
    tCelda  buscada;
    int     rc = 1;

    buscada.fil = fil;
    buscada.col = col;
    while(*lista && (rc = compararPosicion((*lista)->info, &buscada)) < 0)
    {
        lista = &(*lista)->sig;
    }
    return *lista && rc == 0 ? ((tCelda *)(*lista)->info)->valor : 0;
}

/* se saltean las filas anteriores y se corta al llegar a la siguiente */
void mostrarFila(const tLista *lista, int fil)
{
    int col = 0;

    while(*lista && ((tCelda *)(*lista)->info)->fil < fil)
    {
        lista = &(*lista)->sig;
    }
    printf("fila %d:", fil);
    for(col = 0; col < COL; col++)
    {
        if(*lista && ((tCelda *)(*lista)->info)->fil == fil && ((tCelda *)(*lista)->info)->col == col)
        {
            printf(" %3d", ((tCelda *)(*lista)->info)->valor);
            lista = &(*lista)->sig;
        }
        else
        {
            printf(" %3d", 0);
        }
    }
    printf("\n");
}

/* la lista está ordenada por fila: para una columna hay que recorrerla entera */
void mostrarColumna(const tLista *lista, int col)
{
    int fil = 0;

    printf("columna %d:", col);
    while(*lista)
    {
        if(((tCelda *)(*lista)->info)->col == col)
        {
            for(; fil < ((tCelda *)(*lista)->info)->fil; fil++)
            {
                printf(" %3d", 0);
            }
            printf(" %3d", ((tCelda *)(*lista)->info)->valor);
            fil++;
        }
        lista = &(*lista)->sig;
    }
    for(; fil < FIL; fil++)
    {
        printf(" %3d", 0);
    }
    printf("\n");
}

/* un solo recorrido de la lista, en el mismo orden que la matriz */
void mostrarMatriz(const tLista *lista)
{
    tCelda  pos;

    for(pos.fil = 0; pos.fil < FIL; pos.fil++)
    {
        for(pos.col = 0; pos.col < COL; pos.col++)
        {
            if(*lista && compararPosicion((*lista)->info, &pos) == 0)
            {
                printf(" %3d", ((tCelda *)(*lista)->info)->valor);
                lista = &(*lista)->sig;
            }
            else
            {
                printf(" %3d", 0);
            }
        }
        printf("\n");
    }
}
