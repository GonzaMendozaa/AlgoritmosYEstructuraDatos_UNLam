// Colores planos de cada unidad para el tema "Póster" (afiches): fondo del afiche y color del texto encima.
export interface ColorAfiche { fondo: string; tinta: string; sello: string }

const UNIDADES: Record<number, ColorAfiche> = {
  0: { fondo: '#ff6f9c', tinta: '#ffffff', sello: '#ffb703' },
  1: { fondo: '#3d8bff', tinta: '#ffffff', sello: '#ffe14d' },
  2: { fondo: '#ffb703', tinta: '#1d1a1a', sello: '#e8264b' },
  3: { fondo: '#2fa83a', tinta: '#ffffff', sello: '#ff3b1f' },
  4: { fondo: '#ff3b1f', tinta: '#ffffff', sello: '#1d1a1a' },
  5: { fondo: '#a9d0d6', tinta: '#1d1a1a', sello: '#ffffff' },
  6: { fondo: '#f37021', tinta: '#ffffff', sello: '#2fa83a' },
};
const TEMAS = ['#3d8bff', '#ff3b1f', '#2fa83a', '#ffb703', '#a9d0d6', '#ff6f9c', '#f37021'];

export function colorUnidad(numero: number): ColorAfiche {
  return UNIDADES[numero] ?? UNIDADES[0];
}

export function colorTema(orden: number): ColorAfiche {
  const fondo = TEMAS[(orden - 1) % TEMAS.length];
  const claro = fondo === '#ffb703' || fondo === '#a9d0d6';
  return { fondo, tinta: claro ? '#1d1a1a' : '#ffffff', sello: '#1d1a1a' };
}

const CLAROS = ['#ffffff', '#ffe14d', '#ffb703', '#a9d0d6'];

export const estiloAfiche = (c: ColorAfiche) =>
  `--afiche:${c.fondo};--afiche-tinta:${c.tinta};--afiche-sello:${c.sello};`
  + `--afiche-sello-tinta:${CLAROS.includes(c.sello) ? '#1d1a1a' : '#ffffff'}`;
