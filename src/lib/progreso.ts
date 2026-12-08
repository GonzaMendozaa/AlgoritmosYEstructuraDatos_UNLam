// Progreso del alumno guardado en el navegador (localStorage). Sin cuentas ni servidor.
const CLAVE = 'aeyd3640:progreso:v1';

interface Progreso {
  resueltos: string[];          // ids de ejercicios
  leidas: string[];             // "unidad#seccion"
}

function leer(): Progreso {
  try {
    const crudo = localStorage.getItem(CLAVE);
    if (crudo) {
      const p = JSON.parse(crudo);
      return { resueltos: p.resueltos ?? [], leidas: p.leidas ?? [] };
    }
  } catch {
    /* almacenamiento no disponible: se trabaja sin progreso */
  }
  return { resueltos: [], leidas: [] };
}

function guardar(p: Progreso): void {
  try {
    localStorage.setItem(CLAVE, JSON.stringify(p));
  } catch {
    /* ignorar */
  }
  window.dispatchEvent(new CustomEvent('progreso-cambio'));
}

export function estaResuelto(id: string): boolean {
  return leer().resueltos.includes(id);
}

export function marcarResuelto(id: string, valor: boolean): void {
  const p = leer();
  const set = new Set(p.resueltos);
  if (valor) set.add(id); else set.delete(id);
  guardar({ ...p, resueltos: [...set] });
}

export function resueltos(): string[] {
  return leer().resueltos;
}

export function marcarLeida(clave: string): void {
  const p = leer();
  if (!p.leidas.includes(clave)) guardar({ ...p, leidas: [...p.leidas, clave] });
}

export function leidas(): string[] {
  return leer().leidas;
}
