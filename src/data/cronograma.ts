// Cronograma de la guía 2026 (Planificación de actividades). 16 semanas.
export interface Semana {
  numero: number;
  tema: string;
  unidad: string | null; // slug de la unidad, si corresponde
  evaluacion?: boolean;
  corto?: string;         // etiqueta para la línea de tiempo
}

export const cronograma: Semana[] = [
  { numero: 1, tema: 'Repaso: TDA, memoria dinámica, funciones genéricas, recursividad, nodo', unidad: 'u1-tda' },
  { numero: 2, tema: 'Pila dinámica', unidad: 'u2-pila' },
  { numero: 3, tema: 'Pila estática, primitivas coherentes', unidad: 'u2-pila' },
  { numero: 4, tema: 'Cola dinámica', unidad: 'u3-cola' },
  { numero: 5, tema: 'Cola estática, primitivas coherentes', unidad: 'u3-cola' },
  { numero: 6, tema: 'Lista: primitivas de inserción', unidad: 'u4-lista' },
  { numero: 7, tema: 'Lista: eliminación y ordenamiento', unidad: 'u4-lista' },
  { numero: 8, tema: 'Listas circulares, map, filter y reduce', unidad: 'u4-lista' },
  { numero: 9, tema: 'Listas doblemente enlazadas', unidad: 'u4-lista' },
  { numero: 10, tema: 'Funciones recursivas', unidad: 'u5-recursividad' },
  { numero: 11, tema: 'Árbol binario y árbol binario de búsqueda', unidad: 'u6-arbol' },
  { numero: 12, tema: 'Índices sobre árbol binario de búsqueda', unidad: 'u6-arbol' },
  { numero: 13, tema: 'Primera instancia de evaluación', unidad: null, evaluacion: true, corto: 'Parcial' },
  { numero: 14, tema: 'Devolución y posible segunda instancia', unidad: null, evaluacion: true, corto: '2ª inst.' },
  { numero: 15, tema: 'Posible recuperatorio', unidad: null, evaluacion: true, corto: 'Recup.' },
  { numero: 16, tema: 'Posible recuperatorio y notas finales', unidad: null, evaluacion: true, corto: 'Notas' },
];
