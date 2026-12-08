/* ------------------------------------------------------------------------
 *  main.c     Ejercicio 4.4 - prueba de buscar, contar y buscar la n-ésima
 *             ocurrencia, iterativas y recursivas, en lista desordenada y ordenada.
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include "busquedas.h"

#define TAM_DATO    12

typedef struct
{
    int     clave;
    char    dato[TAM_DATO];
} tRegistro;

void cargar(tLista *lista);
int compararClaves(const void *a, const void *b);
void mostrarRegistro(const void *d);
void probar(tLista *lista, int ordenada);

int main(void)
{
    tLista  lista;

    crearLista(&lista);
    cargar(&lista);
    puts("######## Lista NO ordenada ########");
    probar(&lista, NO_ORDENADA);
    vaciarLista(&lista);

    cargar(&lista);
    ordenarLista(&lista, compararClaves);
    puts("\n######## Lista ORDENADA por clave ########");
    probar(&lista, ORDENADA);
    vaciarLista(&lista);
    return 0;
}

void cargar(tLista *lista)
{
    static const tRegistro lote[] = { {7, "siete-a"}, {3, "tres-a"}, {9, "nueve"}, {7, "siete-b"},
                                      {1, "uno"}, {7, "siete-c"}, {3, "tres-b"}, {5, "cinco"} };
    int i;

    for(i = 0; i < (int)(sizeof(lote) / sizeof(lote[0])); i++)
    {
        ponerAlFinal(lista, &lote[i], sizeof(lote[i]));
    }
}

void probar(tLista *lista, int ordenada)
{
    tRegistro   reg;
    int         n;

    mostrarLista(lista, mostrarRegistro);
    puts("\n-- buscarClave / buscarClaveRec (sin eliminar) --");
    reg.clave = 7;
    printf("iterativa clave 7: %d", buscarClave(lista, &reg, sizeof(reg), compararClaves, ordenada, NO_ELIMINAR));
    printf(" -> %s\n", reg.dato);
    reg.clave = 5;
    printf("recursiva clave 5: %d", buscarClaveRec(lista, &reg, sizeof(reg), compararClaves, ordenada, NO_ELIMINAR));
    printf(" -> %s\n", reg.dato);
    reg.clave = 4;
    printf("iterativa clave 4: %d\n", buscarClave(lista, &reg, sizeof(reg), compararClaves, ordenada, NO_ELIMINAR));
    printf("recursiva clave 4: %d\n", buscarClaveRec(lista, &reg, sizeof(reg), compararClaves, ordenada, NO_ELIMINAR));

    puts("\n-- buscarClaveN / buscarClaveNRec --");
    for(n = 1; n <= 4; n++)
    {
        reg.clave = 7;
        if(buscarClaveN(lista, &reg, sizeof(reg), compararClaves, ordenada, n))
        {
            printf("ocurrencia %d de 7 (iterativa): %s", n, reg.dato);
            reg.clave = 7;
            buscarClaveNRec(lista, &reg, sizeof(reg), compararClaves, ordenada, n);
            printf(" / (recursiva): %s\n", reg.dato);
        }
        else
        {
            printf("ocurrencia %d de 7: no existe\n", n);
        }
    }

    puts("\n-- contarClave / contarClaveRec --");
    reg.clave = 7;
    printf("iterativa, cuantas 7: %d\n", contarClave(lista, &reg, compararClaves, ordenada, NO_ELIMINAR));
    reg.clave = 3;
    printf("recursiva, cuantas 3: %d\n", contarClaveRec(lista, &reg, compararClaves, ordenada, NO_ELIMINAR));

    puts("\n-- eliminando --");
    reg.clave = 3;
    printf("buscarClaveRec elimina un 3: %d", buscarClaveRec(lista, &reg, sizeof(reg), compararClaves, ordenada, ELIMINAR));
    printf(" (%s)\n", reg.dato);
    reg.clave = 7;
    printf("contarClave elimina todos los 7: %d\n", contarClave(lista, &reg, compararClaves, ordenada, ELIMINAR));
    reg.clave = 3;
    printf("contarClaveRec elimina los 3 que quedan: %d\n", contarClaveRec(lista, &reg, compararClaves, ordenada, ELIMINAR));
    reg.clave = 9;
    printf("buscarClave elimina el 9: %d\n", buscarClave(lista, &reg, sizeof(reg), compararClaves, ordenada, ELIMINAR));
    puts("Queda:");
    mostrarLista(lista, mostrarRegistro);
}

int compararClaves(const void *a, const void *b)
{
    return ((const tRegistro *)a)->clave - ((const tRegistro *)b)->clave;
}

void mostrarRegistro(const void *d)
{
    if(d != NULL)
    {
        printf("[%d %s] ", ((const tRegistro *)d)->clave, ((const tRegistro *)d)->dato);
    }
}
