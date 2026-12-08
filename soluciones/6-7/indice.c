/* ------------------------------------------------------------------------
 *  indice.c
 *  Fase 1: se recorre el archivo de datos (desordenado) y por cada registro
 *  se inserta en el árbol el par (DNI, número de registro).
 *  Fase 2: para buscar, se busca el DNI en el árbol (en memoria) y con el
 *  número de registro se va directo al archivo con fseek.
 *  Además el índice se puede guardar en un archivo .idx: recorriendo el
 *  árbol en orden queda ordenado, y al volver a cargarlo desde el medio
 *  hacia los extremos el árbol queda balanceado.
 * ------------------------------------------------------------------------ */
#include "indice.h"

static void grabarEntrada(void *info, unsigned tam, unsigned nivel, void *params);

int compararIndices(const void *a, const void *b)
{
    const tIndice   *i1 = (const tIndice *)a;
    const tIndice   *i2 = (const tIndice *)b;

    return (i1->dni > i2->dni) - (i1->dni < i2->dni);
}

int indexarArchivo(const char *nomArch, tArbolBinBusq *indice)
{
    FILE        *pf;
    tPersona     per;
    tIndice      ind;
    int          rc = IDX_OK,
                 ins;

    if((pf = fopen(nomArch, "rb")) == NULL)
    {
        return IDX_ERR_ARCHIVO;
    }
    ind.nroReg = 0;
    while(rc == IDX_OK && fread(&per, sizeof(per), 1, pf) == 1)
    {
        ind.dni = per.dni;
        ins = insertarArbolBinBusq(indice, &ind, sizeof(ind), compararIndices);
        if(ins == SIN_MEM)
        {
            rc = IDX_ERR_MEMORIA;
        }
        else if(ins == CLA_DUP)
        {
            rc = IDX_ERR_DUPLICADO;
        }
        ind.nroReg++;
    }
    fclose(pf);
    return rc;
}

int buscarPorIndice(FILE *pf, const tArbolBinBusq *indice, long dni, tPersona *per)
{
    tIndice     ind;

    ind.dni = dni;
    if(!buscarElemArbolBinBusq(indice, &ind, sizeof(ind), compararIndices))
    {
        return IDX_NO_ESTA;
    }
    fseek(pf, (long)ind.nroReg * (long)sizeof(tPersona), SEEK_SET);
    if(fread(per, sizeof(tPersona), 1, pf) != 1)
    {
        return IDX_ERR_ARCHIVO;
    }
    return IDX_OK;
}

static void grabarEntrada(void *info, unsigned tam, unsigned nivel, void *params)
{
    fwrite(info, tam, 1, (FILE *)params);
}

int guardarIndice(const tArbolBinBusq *indice, const char *nomIdx)
{
    FILE    *pf;

    if((pf = fopen(nomIdx, "wb")) == NULL)
    {
        return IDX_ERR_ARCHIVO;
    }
    recorrerEnOrdenArbolBinBusq(indice, pf, grabarEntrada);
    fclose(pf);
    return IDX_OK;
}

int cargarIndiceBalanceado(const char *nomIdx, tArbolBinBusq *indice)
{
    FILE    *pf;
    int      rc;

    if((pf = fopen(nomIdx, "rb")) == NULL)
    {
        return IDX_ERR_ARCHIVO;
    }
    rc = cargarArchivoBinOrdenadoAbiertoArbolBinBusq(indice, pf, sizeof(tIndice));
    fclose(pf);
    if(rc == SIN_MEM)
    {
        return IDX_ERR_MEMORIA;
    }
    return rc == TODO_BIEN ? IDX_OK : IDX_ERR_ARCHIVO;
}
