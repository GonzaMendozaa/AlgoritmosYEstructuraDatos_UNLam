# Web de Algoritmos y Estructura de Datos (3640): diseño

**Fecha:** 2026-12-08 · **Estado:** borrador para revisión de Gonza
**Bocetos:** `/mnt/project-files/web/bocetos/` (1-inicio … 5-compilador)

## 1. Objetivo

Un sitio estático, publicado en GitHub Pages, que reúna toda la materia de principio a fin para estudiar y aprobar:
teoría por unidad con visualizaciones interactivas, todos los ejercicios de la guía con solución en C,
modelos de examen con modo simulacro, y un compilador de C que corre en el navegador.

**Criterio de éxito:** Gonza puede abrir cualquier tema, entenderlo con un visualizador, resolver el ejercicio
en el navegador (o en Code::Blocks) y compararlo con una solución que compila y respeta las prácticas de la cátedra.

## 2. Reglas de contenido

- **Fuente única:** solo el material de `knowledge/` (guía 2026 de ejercicios, apuntes de TDA, Pila, Cola, Lista,
  Lista doble, Recursividad, Árboles/ABB, Archivos 1 y 2, Índices, Punteros, Ordenamiento, Organización del código,
  Errores y buenas prácticas). No se usa información de la web para el contenido.
- **Enunciados literales** de la guía 2026, sin reinterpretar. Si algo es ambiguo, se marca y se pregunta.
- **Si falta material** para un tema, se deja indicado y se pide a Gonza en vez de inventarlo.

## 3. Secciones del sitio

| Sección | Qué tiene | Boceto |
|---|---|---|
| Inicio | Frase principal, figura interactiva, línea de tiempo de 16 semanas del cronograma, tarjeta por unidad con progreso, temas transversales | 1 |
| Unidades (Repaso, 1 a 6) | Índice fijo, teoría en el orden de los apuntes, visualizadores, errores comunes (mal vs. bien), autoevaluación, enlace a ejercicios | 2 |
| Base de la cursada | Páginas cortas de punteros, memoria dinámica, `void*`, ordenamiento, archivos binarios, organización del código, buenas prácticas | 1 (pie) |
| Visualizadores | Galería con todos los visualizadores, también accesibles desde cada unidad | — |
| Ejercicios | Unos 50 ejercicios (Repaso 7, U1 5, U2 7, U3 6, U4 10, U5 9, U6 7), filtros por unidad y dificultad, marca de resuelto | 3 |
| Ejercicio | Enunciado literal, pistas progresivas, lote de prueba, solución oculta en pestañas, "por qué está resuelto así", abrir en compilador, copiar, bajar .zip para Code::Blocks | 4 |
| Modelos de examen | Modelos que pasa Gonza, cargados con solución. Modo simulacro: cronómetro, enunciado + compilador, la solución se habilita al terminar | (nuevo) |
| Compilador | Proyecto multi-archivo, plantillas de TDA, caja de entrada stdin, salida y errores con número de línea | 5 |

**Dificultad** (la asigna Claude y Gonza la puede corregir):
- ● **Básico:** implementar primitivas o funciones aisladas (p. ej. 2.1, 2.2, recursivas simples).
- ●● **Intermedio:** combinar un TDA con lógica propia (p. ej. 2.3, 2.7).
- ●●● **Tipo parcial:** archivos + menú + uno o más TDA (p. ej. 2.4, 2.5, 2.6).

**Progreso** (secciones leídas, ejercicios resueltos, código del compilador): se guarda en `localStorage` del navegador. No hay cuentas ni servidor.

## 4. Visualizadores (primera lista)

Cada uno: controles con las primitivas del curso, animación paso a paso, y el código de la primitiva iluminado línea por línea.

1. Punteros y memoria (stack vs. heap, `malloc`/`free`).
2. Pila estática vs. dinámica, lado a lado.
3. Cola estática (circular en vector) vs. dinámica.
4. Lista simple: insertar/eliminar al inicio, al final, en orden; ordenamiento.
5. Lista circular usada como pila y como cola.
6. Lista doblemente enlazada.
7. Recursividad: pila de llamadas con envoltorio y caso base.
8. Métodos de ordenamiento (burbujeo, selección, inserción) con comparaciones e intercambios.
9. Árbol binario de búsqueda: insertar, buscar, recorridos pre/en/pos orden, altura, hojas.
10. Archivo binario + índice (.idx) sobre ABB: buscar por clave y saltar a la posición.

## 5. Soluciones en C

- **Estilo de la cátedra** (Errores y buenas prácticas + Organización del código): variables al inicio del bloque,
  llaves siempre, `#define` para tamaños y códigos de retorno (sin números mágicos), `typedef` para structs,
  `fprintf(stderr, ...)` para errores, nombres expresivos en camelCase, líneas de menos de 120 caracteres,
  sin lógica en macros, floats comparados con tolerancia, menús que vuelven a mostrarse hasta elegir salir.
- **Primitivas con los nombres del curso** (`crearPila`, `ponerEnPila`, `sacarDePila`, `verTope`, `pilaVacia`,
  `pilaLlena`, `vaciarPila`, y sus equivalentes de Cola, Lista y Árbol), genéricas con `void*` y `cantBytes`.
- **Organización:** `tda.h` / `tda.c` / `main.c` (+ archivos del tipo de dato cuando el enunciado lo pide), igual
  que un proyecto de Code::Blocks. El .zip incluye las bibliotecas del TDA, porque olvidarlas es un error marcado por la cátedra.
- **Verificación:** cada solución vive como archivos reales en el repositorio. GitHub Actions las compila todas
  con `gcc -Wall -Wextra -std=c99` y corre su lote de prueba (entrada → salida esperada) en cada cambio. Si una
  falla, el sitio no se publica.

## 6. Compilador en el navegador

- **Elegido:** xcc/wcc (licencia MIT), un compilador de C que compila a WebAssembly dentro del navegador, con
  libc propia (`stdio`, `stdlib`, `string`, `math`) y sistema de archivos virtual. Corre en un Web Worker, sin servidor:
  sirve para GitHub Pages. Se descarga una vez y queda en caché.
- **Multi-archivo:** se escriben todos los archivos del proyecto en el sistema virtual y se compila `cc *.c`.
- **Entrada:** la caja de stdin se carga antes de ejecutar. Si el `scanf` interactivo funciona bien, se agrega como mejora.
- **Archivos binarios:** el proyecto puede incluir archivos de datos (p. ej. `datos`) y el programa puede crearlos,
  leerlos y descargarlos.
- **Límites conocidos:** algunos `goto` no están soportados (no se usan en la materia), y los mensajes de error
  pueden diferir de los de gcc.
- **Plan B:** si en la prueba real no compila los proyectos de la materia, el botón pasa a "Copiar / bajar para
  Code::Blocks" y el resto del sitio no cambia.

## 7. Arquitectura

- **Astro** (sitio estático) + TypeScript. Contenido en archivos Markdown/MDX:
  `src/content/unidades/*.mdx`, `src/content/ejercicios/<id>/{enunciado.md, pistas.md, meta.json}`,
  `src/content/examenes/<id>/…`.
- **Soluciones:** `soluciones/<id>/*.{h,c}` + `soluciones/<id>/pruebas/*.{in,out}`. El sitio las lee en el build
  (una sola copia del código: la que se prueba es la que se muestra).
- **Visualizadores:** componentes independientes en `src/visualizadores/`, cada uno con un modelo (estado y primitivas
  en TS, sin dependencias de UI) y una vista SVG. Se pueden probar por separado.
- **Compilador:** `src/compilador/` con el editor (CodeMirror), el worker de wcc y el sistema de archivos.
- **Deploy:** GitHub Actions → build → compilar y probar soluciones → publicar en GitHub Pages.

## 8. Etapas

1. **Esqueleto en grises:** Astro, navegación, las 8 secciones vacías y el estilo de boceto. Deploy funcionando.
2. **Prueba real del compilador** con la solución de Pila dinámica multi-archivo. Se confirma o se pasa al plan B.
3. **Unidad 2 completa como molde:** teoría, visualizador de Pila, sus 7 ejercicios con solución probada.
   **Punto de revisión con Gonza.**
4. **Resto de las unidades** (Repaso, 1, 3, 4, 5, 6) y temas transversales, siguiendo el molde.
5. **Modelos de examen y modo simulacro**, cuando Gonza pase los modelos.
6. **Estética:** dirección visual tomando como referencia la estética de Snitch (awwwards), figura isométrica
   interactiva del inicio, tipografía, movimiento. Se acuerda aparte antes de aplicarla.
7. **Revisión final y publicación.**

## 9. Fuera de alcance

- Cuentas de usuario, sincronización entre dispositivos, ranking.
- Corrección automática del código de Gonza contra la solución (solo se compara la salida con el lote de prueba).
- Contenido de otras fuentes que no estén en `knowledge/`.

## 10. Pendientes de Gonza

- Crear un repositorio **público** en GitHub (Pages gratis requiere repo público) y conectarlo al proyecto.
- Pasar los modelos de examen cuando los tenga.
