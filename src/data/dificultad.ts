export const DIFICULTADES = {
  1: { etiqueta: 'Básico', puntos: '●', descripcion: 'Implementar primitivas o funciones aisladas.' },
  2: { etiqueta: 'Intermedio', puntos: '●●', descripcion: 'Combinar un TDA con lógica propia.' },
  3: { etiqueta: 'Tipo parcial', puntos: '●●●', descripcion: 'Archivos + menú + uno o más TDA.' },
} as const;

export type Dificultad = keyof typeof DIFICULTADES;
