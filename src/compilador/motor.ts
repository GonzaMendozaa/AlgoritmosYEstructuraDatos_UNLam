// Motor del compilador en el navegador: compila y ejecuta un proyecto C de varios archivos
// con xcc compilado a WebAssembly (paquete @basthon/xcc-wasm, licencia MIT). Sin servidor.
//
// Cada .c se compila como una "celda" del REPL de xcc, en orden: primero los .c que no son
// main.c y al final main.c. Después se llama a main(). Los .h y los archivos de datos se
// escriben en el sistema de archivos en memoria, así que #include "pila.h" y fopen("datos")
// funcionan igual que en Code::Blocks.
//
// Este archivo no usa el DOM: corre en un Web Worker y también en node (para las pruebas).

export interface ArchivoFuente {
  nombre: string;
  contenido: string;
}

export interface ArchivoDatos {
  nombre: string;
  bytes: Uint8Array;
}

export interface PedidoEjecucion {
  archivos: ArchivoFuente[];
  entrada: string;
  datos?: ArchivoDatos[];
}

export interface ResultadoEjecucion {
  estado: 'ok' | 'error-compilacion' | 'error-ejecucion';
  salida: string;            // stdout y stderr intercalados, en orden
  partes: { tipo: 'out' | 'err'; texto: string }[];
  codigoSalida: number | null;
  datos: ArchivoDatos[];     // archivos que quedaron en el sistema de archivos del programa
}

export interface Recursos {
  ccModule: WebAssembly.Module;
  runtimeModule: WebAssembly.Module;
  runtimeMap: string;
  headers: Record<string, string>;
  // Clase CRepl del paquete (se pasa para no atar este archivo a cómo se carga el paquete).
  CRepl: {
    create(op: unknown): Promise<{
      fs: { writeFile(p: string, d: Uint8Array | string): void; readFile(p: string): Uint8Array | undefined; files: Map<string, unknown> };
      run(code: string): Promise<{ status: 'ok' | 'error' | 'exception'; result?: string }>;
    }>;
  };
}

const ES_FUENTE = /\.(c|h)$/i;

// Arreglo para la libc de xcc: puts("") no escribe el salto de línea (fputs("") devuelve EOF).
// Se redirige puts a una versión propia, definida en una celda previa invisible.
const ARREGLO_STDIO = `
#ifndef __AEYD_PUTS_FIX
#define __AEYD_PUTS_FIX
int __aeyd_puts(const char *s);
#define puts(s) __aeyd_puts(s)
#endif
`;
const CELDA_ARREGLOS = `#include <stdio.h>
int __aeyd_puts(const char *s)
{
    fputs(s, stdout);       /* en xcc, fputs("") devuelve EOF aunque no haya error */
    return fputc('\\n', stdout);
}
`;

function headersConArreglos(headers: Record<string, string>): Record<string, string> {
  return { ...headers, 'stdio.h': `${headers['stdio.h']}\n${ARREGLO_STDIO}` };
}

function ordenarFuentes(archivos: ArchivoFuente[]): ArchivoFuente[] {
  const c = archivos.filter((a) => /\.c$/i.test(a.nombre));
  const sinMain = c.filter((a) => a.nombre.toLowerCase() !== 'main.c');
  const main = c.filter((a) => a.nombre.toLowerCase() === 'main.c');
  return [...sinMain.sort((a, b) => a.nombre.localeCompare(b.nombre)), ...main];
}

export async function ejecutarProyecto(r: Recursos, pedido: PedidoEjecucion): Promise<ResultadoEjecucion> {
  const partes: { tipo: 'out' | 'err'; texto: string }[] = [];
  const agregar = (tipo: 'out' | 'err', texto: string) => {
    const ultima = partes[partes.length - 1];
    if (ultima && ultima.tipo === tipo) ultima.texto += texto;
    else partes.push({ tipo, texto });
  };
  // La entrada se entrega de a una línea, como la leería scanf/fgets desde el teclado.
  const lineas = pedido.entrada.length ? pedido.entrada.split(/(?<=\n)/) : [];
  let siguiente = 0;
  let codigoSalida: number | null = null;
  const fuentes = ordenarFuentes(pedido.archivos);
  const nombres = ['(arreglos)', ...fuentes.map((f) => f.nombre), '(ejecución)'];

  const repl = await r.CRepl.create({
    ccModule: r.ccModule,
    runtimeModule: r.runtimeModule,
    runtimeMap: r.runtimeMap,
    headers: headersConArreglos(r.headers),
    stdout: (t: string) => agregar('out', t),
    stderr: (t: string) => {
      // El REPL nombra cada archivo "cell[N]": se traduce al nombre real del archivo.
      t = t.replace(/cell\[(\d+)\]/g, (m, n) => nombres[Number(n) - 1] ?? m);
      const salidaExit = /^exit\((-?\d+)\)\s*$/.exec(t);
      if (salidaExit) { codigoSalida = Number(salidaExit[1]); return; }
      agregar('err', t);
    },
    stdin: () => (siguiente < lineas.length ? lineas[siguiente++] : null),
  });

  for (const a of pedido.archivos) {
    if (/\.h$/i.test(a.nombre)) repl.fs.writeFile(a.nombre, a.contenido);
  }
  for (const d of pedido.datos ?? []) repl.fs.writeFile(d.nombre, d.bytes);

  if (!fuentes.some((f) => f.nombre.toLowerCase() === 'main.c')) {
    agregar('err', 'Falta main.c: el proyecto necesita un archivo main.c con la función main.\n');
    return { estado: 'error-compilacion', salida: unir(partes), partes, codigoSalida: null, datos: [] };
  }
  const arreglo = await repl.run(CELDA_ARREGLOS);
  if (arreglo.status !== "ok") agregar("err", "[interno] no se pudo preparar stdio\n");
  for (const f of fuentes) {
    const res = await repl.run(`${f.contenido}\n`);
    if (res.status !== 'ok') {
      return { estado: 'error-compilacion', salida: unir(partes), partes, codigoSalida: null, datos: [] };
    }
  }
  const res = await repl.run('main()');
  if (codigoSalida === null && res.result) {
    const m = /\)\s*(-?\d+)/.exec(res.result);
    if (m) codigoSalida = Number(m[1]);
  }
  const datos: ArchivoDatos[] = [];
  for (const [ruta] of repl.fs.files) {
    const nombre = ruta.replace(/^\/(home\/[^/]*\/)?/, '').replace(/^\.\//, '');
    if (ruta.startsWith('/usr/') || ruta.startsWith('/tmp/') || ES_FUENTE.test(nombre)) continue;
    const bytes = repl.fs.readFile(ruta);
    if (bytes) datos.push({ nombre, bytes });
  }
  return {
    estado: res.status === 'exception' ? 'error-ejecucion' : 'ok',
    salida: unir(partes),
    partes,
    codigoSalida,
    datos,
  };
}

function unir(partes: { texto: string }[]): string {
  return partes.map((p) => p.texto).join('');
}
