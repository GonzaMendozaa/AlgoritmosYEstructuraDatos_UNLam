// Modelo del visualizador de Pila: reproduce paso a paso las primitivas del curso
// (06FuentesTDA_PILAEstaticaYDinamica) sobre una pila de int.
// No depende del DOM: cada operación devuelve la lista de pasos con una foto del estado.

export const TAM_PILA = 48;          // bytes del vector de la pila estática (chico para que se vea)
export const TAM_INT = 4;
export const TAM_UNSIGNED = 4;

export type Primitiva = 'crearPila' | 'ponerEnPila' | 'sacarDePila' | 'verTope' | 'pilaVacia' | 'pilaLlena' | 'vaciarPila';

// ---------- Estática ----------
export interface Bloque { desde: number; bytes: number; tipo: 'tam' | 'dato'; valor: number }
export interface EstadoEstatica { tope: number; bloques: Bloque[]; resaltado?: number }

// ---------- Dinámica ----------
export interface Nodo { dir: string; info: number | null; tamInfo: number | null; sig: string | null; infoDir: string | null }
export interface EstadoDinamica {
  p: string | null;               // valor de *p (dirección del primer nodo) o NULL
  nodos: Nodo[];                  // en orden desde el tope
  nue?: Nodo | null;              // nodo en construcción (ponerEnPila)
  aux?: string | null;            // nodo apuntado por aux (sacarDePila / vaciarPila)
  liberados?: string[];
}

export interface Paso<E> { linea: number; nota: string; estado: E }
export interface Resultado<E> { pasos: Paso<E>[]; retorno: string; dato?: number }

const clonar = <T>(x: T): T => JSON.parse(JSON.stringify(x));

// ===================== Código fuente mostrado =====================
// Igual al del curso, con llaves en todos los bloques (buenas prácticas de la cátedra).
export const CODIGO_ESTATICA: Record<Primitiva, string[]> = {
  crearPila: [
    'void crearPila(tPila *p)',
    '{',
    '    p->tope = TAM_PILA;',
    '}',
  ],
  pilaLlena: [
    'int pilaLlena(const tPila *p, unsigned cantBytes)',
    '{',
    '    return p->tope < cantBytes + sizeof(unsigned);',
    '}',
  ],
  ponerEnPila: [
    'int ponerEnPila(tPila *p, const void *d, unsigned cantBytes)',
    '{',
    '    if(p->tope < cantBytes + sizeof(unsigned))',
    '    {',
    '        return 0;',
    '    }',
    '    p->tope -= cantBytes;',
    '    memcpy(p->pila + p->tope, d, cantBytes);',
    '    p->tope -= sizeof(unsigned);',
    '    memcpy(p->pila + p->tope, &cantBytes, sizeof(unsigned));',
    '    return 1;',
    '}',
  ],
  verTope: [
    'int verTope(const tPila *p, void *d, unsigned cantBytes)',
    '{',
    '    unsigned tamInfo;',
    '',
    '    if(p->tope == TAM_PILA)',
    '    {',
    '        return 0;',
    '    }',
    '    memcpy(&tamInfo, p->pila + p->tope, sizeof(unsigned));',
    '    memcpy(d, p->pila + p->tope + sizeof(unsigned),',
    '           minimo(cantBytes, tamInfo));',
    '    return 1;',
    '}',
  ],
  pilaVacia: [
    'int pilaVacia(const tPila *p)',
    '{',
    '    return p->tope == TAM_PILA;',
    '}',
  ],
  sacarDePila: [
    'int sacarDePila(tPila *p, void *d, unsigned cantBytes)',
    '{',
    '    unsigned tamInfo;',
    '',
    '    if(p->tope == TAM_PILA)',
    '    {',
    '        return 0;',
    '    }',
    '    memcpy(&tamInfo, p->pila + p->tope, sizeof(unsigned));',
    '    p->tope += sizeof(unsigned);',
    '    memcpy(d, p->pila + p->tope, minimo(cantBytes, tamInfo));',
    '    p->tope += tamInfo;',
    '    return 1;',
    '}',
  ],
  vaciarPila: [
    'void vaciarPila(tPila *p)',
    '{',
    '    p->tope = TAM_PILA;',
    '}',
  ],
};

export const CODIGO_DINAMICA: Record<Primitiva, string[]> = {
  crearPila: [
    'void crearPila(tPila *p)',
    '{',
    '    *p = NULL;',
    '}',
  ],
  pilaLlena: [
    'int pilaLlena(const tPila *p, unsigned cantBytes)',
    '{',
    '    tNodo *aux = (tNodo *)malloc(sizeof(tNodo));',
    '    void  *info = malloc(cantBytes);',
    '',
    '    free(aux);',
    '    free(info);',
    '    return aux == NULL || info == NULL;',
    '}',
  ],
  ponerEnPila: [
    'int ponerEnPila(tPila *p, const void *d, unsigned cantBytes)',
    '{',
    '    tNodo *nue;',
    '',
    '    if((nue = (tNodo *)malloc(sizeof(tNodo))) == NULL ||',
    '       (nue->info = malloc(cantBytes)) == NULL)',
    '    {',
    '        free(nue);',
    '        return 0;',
    '    }',
    '    memcpy(nue->info, d, cantBytes);',
    '    nue->tamInfo = cantBytes;',
    '    nue->sig = *p;',
    '    *p = nue;',
    '    return 1;',
    '}',
  ],
  verTope: [
    'int verTope(const tPila *p, void *d, unsigned cantBytes)',
    '{',
    '    if(*p == NULL)',
    '    {',
    '        return 0;',
    '    }',
    '    memcpy(d, (*p)->info, minimo(cantBytes, (*p)->tamInfo));',
    '    return 1;',
    '}',
  ],
  pilaVacia: [
    'int pilaVacia(const tPila *p)',
    '{',
    '    return *p == NULL;',
    '}',
  ],
  sacarDePila: [
    'int sacarDePila(tPila *p, void *d, unsigned cantBytes)',
    '{',
    '    tNodo *aux = *p;',
    '',
    '    if(aux == NULL)',
    '    {',
    '        return 0;',
    '    }',
    '    *p = aux->sig;',
    '    memcpy(d, aux->info, minimo(cantBytes, aux->tamInfo));',
    '    free(aux->info);',
    '    free(aux);',
    '    return 1;',
    '}',
  ],
  vaciarPila: [
    'void vaciarPila(tPila *p)',
    '{',
    '    while(*p)',
    '    {',
    '        tNodo *aux = *p;',
    '',
    '        *p = aux->sig;',
    '        free(aux->info);',
    '        free(aux);',
    '    }',
    '}',
  ],
};

// ===================== Pila estática =====================
export class PilaEstatica {
  estado: EstadoEstatica = { tope: TAM_PILA, bloques: [] };

  private foto(): EstadoEstatica { return clonar(this.estado); }

  ejecutar(op: Primitiva, valor = 0): Resultado<EstadoEstatica> {
    const s = this.estado;
    const pasos: Paso<EstadoEstatica>[] = [];
    const paso = (linea: number, nota: string) => pasos.push({ linea, nota, estado: this.foto() });
    const vacia = s.tope === TAM_PILA;
    const topeValor = () => s.bloques.find((b) => b.desde === s.tope + TAM_UNSIGNED && b.tipo === 'dato')?.valor;

    switch (op) {
      case 'crearPila':
      case 'vaciarPila':
        s.tope = TAM_PILA;
        s.bloques = [];
        paso(2, 'El tope vuelve al final del vector. Los bytes viejos quedan, pero ya no cuentan.');
        return { pasos, retorno: 'void' };
      case 'pilaVacia':
        paso(2, `tope (${s.tope}) == TAM_PILA (${TAM_PILA}) es ${vacia ? 'verdadero' : 'falso'}.`);
        return { pasos, retorno: vacia ? '1' : '0' };
      case 'pilaLlena': {
        const llena = s.tope < TAM_INT + TAM_UNSIGNED;
        paso(2, `¿Entran ${TAM_INT} bytes del dato + ${TAM_UNSIGNED} del tamaño? Quedan ${s.tope} bytes libres.`);
        return { pasos, retorno: llena ? '1' : '0' };
      }
      case 'ponerEnPila': {
        paso(2, `Se necesitan ${TAM_INT + TAM_UNSIGNED} bytes (dato + tamaño). Libres: ${s.tope}.`);
        if (s.tope < TAM_INT + TAM_UNSIGNED) {
          paso(4, 'No entra: la pila está llena y no se modifica nada.');
          return { pasos, retorno: '0' };
        }
        s.tope -= TAM_INT;
        paso(6, `El tope baja ${TAM_INT} bytes, a ${s.tope}.`);
        s.bloques.push({ desde: s.tope, bytes: TAM_INT, tipo: 'dato', valor });
        s.resaltado = s.tope;
        paso(7, `Se copian los ${TAM_INT} bytes del dato (${valor}) a partir de pila[${s.tope}].`);
        s.tope -= TAM_UNSIGNED;
        paso(8, `El tope baja ${TAM_UNSIGNED} bytes más, a ${s.tope}.`);
        s.bloques.push({ desde: s.tope, bytes: TAM_UNSIGNED, tipo: 'tam', valor: TAM_INT });
        s.resaltado = s.tope;
        paso(9, 'Se guarda el tamaño del dato justo encima: así se sabe cuánto sacar después.');
        delete s.resaltado;
        paso(10, 'Devuelve 1: se pudo apilar.');
        return { pasos, retorno: '1' };
      }
      case 'verTope':
      case 'sacarDePila': {
        paso(op === 'verTope' ? 4 : 4, `¿tope == TAM_PILA? ${vacia ? 'Sí: está vacía.' : 'No: hay datos.'}`);
        if (vacia) {
          paso(6, 'Devuelve 0 y no toca el dato de destino.');
          return { pasos, retorno: '0' };
        }
        const dato = topeValor()!;
        s.resaltado = s.tope;
        paso(8, `Lee el tamaño guardado en pila[${s.tope}]: ${TAM_INT} bytes.`);
        if (op === 'verTope') {
          s.resaltado = s.tope + TAM_UNSIGNED;
          paso(9, `Copia el dato (${dato}) sin mover el tope.`);
          delete s.resaltado;
          paso(11, 'Devuelve 1.');
          return { pasos, retorno: '1', dato };
        }
        s.bloques = s.bloques.filter((b) => b.desde !== s.tope);
        s.tope += TAM_UNSIGNED;
        s.resaltado = s.tope;
        paso(9, `El tope sube ${TAM_UNSIGNED} bytes, a ${s.tope}.`);
        paso(10, `Copia el dato (${dato}) al destino.`);
        s.bloques = s.bloques.filter((b) => b.desde !== s.tope);
        s.tope += TAM_INT;
        delete s.resaltado;
        paso(11, `El tope sube ${TAM_INT} bytes más, a ${s.tope}. Esos bytes quedan libres.`);
        paso(12, 'Devuelve 1.');
        return { pasos, retorno: '1', dato };
      }
    }
  }
}

// ===================== Pila dinámica =====================
let contadorDir = 0;
function nuevaDir(): string {
  contadorDir += 1;
  return `0x${(0x4a20 + contadorDir * 0x30).toString(16)}`;
}

export class PilaDinamica {
  estado: EstadoDinamica = { p: null, nodos: [] };
  /** Simula falta de memoria (para ver el camino de error de malloc). */
  sinMemoria = false;

  private foto(): EstadoDinamica { return clonar(this.estado); }

  ejecutar(op: Primitiva, valor = 0): Resultado<EstadoDinamica> {
    const s = this.estado;
    const pasos: Paso<EstadoDinamica>[] = [];
    const paso = (linea: number, nota: string) => pasos.push({ linea, nota, estado: this.foto() });
    s.liberados = [];

    switch (op) {
      case 'crearPila':
        s.p = null;
        s.nodos = [];
        paso(2, '*p = NULL: la pila arranca vacía.');
        return { pasos, retorno: 'void' };
      case 'pilaVacia':
        paso(2, `*p ${s.p === null ? 'es' : 'no es'} NULL.`);
        return { pasos, retorno: s.p === null ? '1' : '0' };
      case 'pilaLlena':
        paso(2, 'Pide memoria para un nodo de prueba…');
        paso(3, '…y para la información.');
        paso(5, 'La libera enseguida: solo quería saber si había lugar.');
        paso(7, this.sinMemoria ? 'malloc devolvió NULL: no hay memoria.' : 'Hubo memoria: la pila no está llena.');
        return { pasos, retorno: this.sinMemoria ? '1' : '0' };
      case 'ponerEnPila': {
        if (this.sinMemoria) {
          paso(4, 'malloc devuelve NULL: no hay memoria para el nodo.');
          paso(7, 'free(NULL) no hace nada.');
          paso(8, 'Devuelve 0.');
          return { pasos, retorno: '0' };
        }
        const nue: Nodo = { dir: nuevaDir(), info: null, tamInfo: null, sig: null, infoDir: null };
        s.nue = nue;
        paso(4, `malloc reserva un nodo en ${nue.dir}.`);
        nue.infoDir = nuevaDir();
        paso(5, `malloc reserva ${TAM_INT} bytes para la información en ${nue.infoDir}.`);
        nue.info = valor;
        paso(10, `Copia el dato (${valor}) a nue->info.`);
        nue.tamInfo = TAM_INT;
        paso(11, 'Guarda el tamaño.');
        nue.sig = s.p;
        paso(12, `nue->sig apunta al tope actual (${s.p ?? 'NULL'}).`);
        s.p = nue.dir;
        s.nodos.unshift(nue);
        s.nue = null;
        paso(13, `*p ahora apunta al nodo nuevo: es el nuevo tope.`);
        paso(14, 'Devuelve 1.');
        return { pasos, retorno: '1' };
      }
      case 'verTope': {
        paso(2, `¿*p == NULL? ${s.p === null ? 'Sí.' : 'No.'}`);
        if (s.p === null) {
          paso(4, 'Devuelve 0.');
          return { pasos, retorno: '0' };
        }
        const dato = s.nodos[0].info!;
        s.aux = s.p;
        paso(6, `Copia (*p)->info (${dato}) al destino. La pila no cambia.`);
        s.aux = null;
        paso(7, 'Devuelve 1.');
        return { pasos, retorno: '1', dato };
      }
      case 'sacarDePila': {
        s.aux = s.p;
        paso(2, `aux = *p (${s.p ?? 'NULL'}).`);
        if (s.p === null) {
          paso(6, 'Devuelve 0: la pila estaba vacía.');
          return { pasos, retorno: '0' };
        }
        const nodo = s.nodos[0];
        s.p = nodo.sig;
        paso(8, `*p pasa al siguiente nodo (${nodo.sig ?? 'NULL'}).`);
        paso(9, `Copia aux->info (${nodo.info}) al destino.`);
        s.liberados = [nodo.infoDir!];
        nodo.infoDir = null;
        paso(10, 'Libera la información.');
        s.nodos.shift();
        s.liberados = [nodo.dir];
        s.aux = null;
        paso(11, 'Libera el nodo. Sin estos free habría una pérdida de memoria.');
        paso(12, 'Devuelve 1.');
        return { pasos, retorno: '1', dato: nodo.info! };
      }
      case 'vaciarPila': {
        if (s.p === null) {
          paso(2, '*p ya es NULL: no entra al while.');
          return { pasos, retorno: 'void' };
        }
        while (s.p !== null) {
          const nodo = s.nodos[0];
          s.aux = s.p;
          paso(4, `aux = *p (${s.p}).`);
          s.p = nodo.sig;
          paso(6, `*p avanza a ${nodo.sig ?? 'NULL'}.`);
          s.nodos.shift();
          s.liberados = [nodo.dir];
          s.aux = null;
          paso(8, `Libera info y nodo ${nodo.dir}.`);
          s.liberados = [];
        }
        paso(2, '*p es NULL: termina el while.');
        return { pasos, retorno: 'void' };
      }
    }
  }
}
