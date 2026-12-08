/* ------------------------------------------------------------------------
 *  suma.h     suma de enteros no negativos de muchos dígitos usando pilas
 * ------------------------------------------------------------------------ */
#ifndef SUMA_H_
#define SUMA_H_

#define TAM_NUMERO          201     /* hasta 200 dígitos + '\0' */

#define SUMA_OK             0
#define SUMA_SIN_MEMORIA    1
#define SUMA_NO_ENTRA       2

/* Lee una línea con solo dígitos. Devuelve 0 en fin de archivo o si no es un número. */
int leerNumero(char *numero, unsigned tamNumero);

/*
 * Apila los dígitos de cada número (pila1 y pila2), los saca de a pares
 * sumando con acarreo y apila cada dígito del resultado en una tercera pila.
 * Al vaciar la tercera, los dígitos salen en el orden correcto.
 */
int sumarConPilas(const char *numero1, const char *numero2, char *resultado, unsigned tamResultado);

#endif
