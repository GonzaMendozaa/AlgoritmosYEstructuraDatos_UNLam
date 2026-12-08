// Lee las soluciones en C desde /soluciones en el build.
// La misma copia que se compila y prueba con gcc (scripts/probar-soluciones.sh)
// es la que se muestra en el sitio.
//
// soluciones/<carpeta>/*.c, *.h        archivos propios del ejercicio
// soluciones/<carpeta>/usa             bibliotecas comunes que usa (una por línea)
// soluciones/_comun/<biblioteca>/*     TDA y tipos compartidos (pilaEstatica, pilaDinamica, producto…)
// soluciones/<carpeta>/pruebas/NN.in   entrada de cada prueba; NN.out es la salida esperada

const fuentes = import.meta.glob('/soluciones/**/*.{c,h}', { query: '?raw', import: 'default', eager: true }) as Record<string, string>;
const usas = import.meta.glob('/soluciones/*/usa', { query: '?raw', import: 'default', eager: true }) as Record<string, string>;
const pruebas = import.meta.glob('/soluciones/*/pruebas/*.{in,out}', { query: '?raw', import: 'default', eager: true }) as Record<string, string>;

export interface ArchivoC {
  nombre: string;
  contenido: string;
  origen: string;        // "ejercicio" o el nombre de la biblioteca común
}

export interface Prueba {
  nombre: string;
  entrada: string;
  salida: string;
}

const orden = (n: string) => (n === 'main.c' ? 3 : n.endsWith('.h') ? 0 : 1);

function archivosDeCarpeta(ruta: string, origen: string): ArchivoC[] {
  return Object.entries(fuentes)
    .filter(([r]) => r.startsWith(ruta) && !r.slice(ruta.length).includes('/'))
    .map(([r, contenido]) => ({ nombre: r.slice(ruta.length), contenido, origen }));
}

export function bibliotecasDe(carpeta: string): string[] {
  const texto = usas[`/soluciones/${carpeta}/usa`] ?? '';
  return texto.split(/\s+/).filter(Boolean);
}

export function archivosDeSolucion(carpeta: string): ArchivoC[] {
  const propios = archivosDeCarpeta(`/soluciones/${carpeta}/`, 'ejercicio');
  const comunes = bibliotecasDe(carpeta).flatMap((b) => archivosDeCarpeta(`/soluciones/_comun/${b}/`, b));
  return [...propios, ...comunes].sort(
    (a, b) => orden(a.nombre) - orden(b.nombre) || (a.origen === 'ejercicio' ? 0 : 1) - (b.origen === 'ejercicio' ? 0 : 1) || a.nombre.localeCompare(b.nombre),
  );
}

export function pruebasDeSolucion(carpeta: string): Prueba[] {
  const prefijo = `/soluciones/${carpeta}/pruebas/`;
  return Object.keys(pruebas)
    .filter((r) => r.startsWith(prefijo) && r.endsWith('.in'))
    .sort()
    .map((r) => ({
      nombre: r.slice(prefijo.length, -3),
      entrada: pruebas[r],
      salida: pruebas[r.replace(/\.in$/, '.out')] ?? '',
    }));
}
