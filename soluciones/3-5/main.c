/* ------------------------------------------------------------------------
 *  main.c     Ejercicio 3.5 - simulación de la cola de un cajero automático
 *
 *  Cada cliente usa el cajero 1, 3 o 5 minutos y los clientes llegan cada
 *  1, 5 o 9 minutos (las tres opciones con igual probabilidad). La simulación
 *  avanza de a un minuto y termina cuando la cola quedó vacía cinco veces.
 *  Se cuenta que "la cola quedó vacía" cuando sale de ella el último cliente
 *  que estaba esperando (hubo espera): si el cajero está libre, el que llega
 *  pasa directo y la cola nunca llegó a tener a nadie esperando.
 *
 *  Para que el lote de prueba dé siempre lo mismo (con cualquier compilador)
 *  se usa un generador de números pseudoaleatorios propio, con la semilla
 *  que se ingresa por teclado. Con rand() cada biblioteca da otra secuencia.
 * ------------------------------------------------------------------------ */
#include <stdio.h>
#include "cola.h"

#define VECES_VACIA_FIN     5
#define CANT_OPCIONES       3
#define SEMILLA_DEFECTO     1UL

typedef struct
{
    int     numero;
    int     llegada;
} tCliente;

int aleatorio(unsigned long *semilla, int n);
int minutosDeAtencion(unsigned long *semilla);
int minutosHastaProximo(unsigned long *semilla);

int main(void)
{
    static const char   *SEPARADOR = "------------------------------------------------";
    tCola           cola;
    tCliente        cliente;
    unsigned long   semilla;
    int             minuto = 0,
                    proximaLlegada,
                    cajeroLibreEn = 0,
                    enEspera = 0,
                    maxEnEspera = 0,
                    vecesVacia = 0,
                    llegados = 0,
                    atendidos = 0,
                    esperaTotal = 0,
                    demora;

    printf("Semilla: ");
    if(scanf("%lu", &semilla) != 1)
    {
        semilla = SEMILLA_DEFECTO;
    }
    printf("%lu\n%s\n", semilla, SEPARADOR);

    crearCola(&cola);
    proximaLlegada = minutosHastaProximo(&semilla);
    while(vecesVacia < VECES_VACIA_FIN)
    {
        minuto++;
        if(minuto == proximaLlegada)
        {
            cliente.numero = ++llegados;
            cliente.llegada = minuto;
            if(!ponerEnCola(&cola, &cliente, sizeof(cliente)))
            {
                fprintf(stderr, "Sin memoria para encolar al cliente %d.\n", cliente.numero);
                vaciarCola(&cola);
                return 1;
            }
            enEspera++;
            if(enEspera > maxEnEspera)
            {
                maxEnEspera = enEspera;
            }
            printf("min %3d: llega el cliente %2d (en espera: %d)\n", minuto, cliente.numero, enEspera);
            proximaLlegada = minuto + minutosHastaProximo(&semilla);
        }
        if(minuto >= cajeroLibreEn && sacarDeCola(&cola, &cliente, sizeof(cliente)))
        {
            enEspera--;
            demora = minutosDeAtencion(&semilla);
            cajeroLibreEn = minuto + demora;
            esperaTotal += minuto - cliente.llegada;
            atendidos++;
            printf("min %3d: el cliente %2d pasa al cajero (espero %d min, lo usa %d min)\n",
                   minuto, cliente.numero, minuto - cliente.llegada, demora);
            if(colaVacia(&cola) && minuto > cliente.llegada)
            {
                vecesVacia++;
                printf("         la cola quedo vacia (vez %d de %d)\n", vecesVacia, VECES_VACIA_FIN);
            }
        }
    }
    vaciarCola(&cola);

    printf("%s\n", SEPARADOR);
    printf("Minutos simulados:      %d\n", minuto);
    printf("Clientes que llegaron:  %d\n", llegados);
    printf("Clientes atendidos:     %d\n", atendidos);
    printf("Espera promedio:        %.2f min\n", atendidos ? (double)esperaTotal / atendidos : 0.0);
    printf("Maximo en espera:       %d\n", maxEnEspera);
    return 0;
}

/* Generador congruencial lineal: el mismo resultado en cualquier compilador. */
int aleatorio(unsigned long *semilla, int n)
{
    *semilla = (*semilla * 1103515245UL + 12345UL) & 0x7FFFFFFFUL;
    return (int)((*semilla >> 16) % (unsigned long)n);
}

int minutosDeAtencion(unsigned long *semilla)
{
    static const int    OPCIONES[CANT_OPCIONES] = { 1, 3, 5 };

    return OPCIONES[aleatorio(semilla, CANT_OPCIONES)];
}

int minutosHastaProximo(unsigned long *semilla)
{
    static const int    OPCIONES[CANT_OPCIONES] = { 1, 5, 9 };

    return OPCIONES[aleatorio(semilla, CANT_OPCIONES)];
}
