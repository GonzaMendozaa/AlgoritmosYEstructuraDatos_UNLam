# Algoritmos y Estructura de Datos (3640, UNLaM)

Sitio de estudio de la materia: teoría por unidad, visualizadores interactivos, los ejercicios de la guía 2026
con solución en C, modelos de examen y un compilador de C que corre en el navegador (sin servidor).

Contenido basado exclusivamente en el material de la cátedra.

## Cómo está armado

| Carpeta | Qué hay |
|---|---|
| `src/content/unidades/` | Teoría de cada unidad (MDX) |
| `src/content/ejercicios/` | Enunciado textual, dificultad, pistas y explicación de cada ejercicio |
| `soluciones/<ejercicio>/` | Solución en C (`.c`, `.h`), `usa` (bibliotecas comunes) y `pruebas/NN.in` + `NN.out` |
| `soluciones/_comun/` | TDA y tipos compartidos: `pilaEstatica`, `pilaDinamica`, `producto` |
| `src/visualizadores/` | Modelos de los visualizadores (sin DOM, se pueden probar aparte) |
| `src/compilador/` | Motor del compilador: [xcc](https://github.com/tyfkda/xcc) en WebAssembly vía `@basthon/xcc-wasm` (MIT) |

## Comandos

```sh
npm install
npm run dev          # sitio en http://localhost:4321/AlgoritmosYEstructuraDatos_UNLam/
npm test             # compila todas las soluciones con gcc y las corre con el compilador del navegador
GENERAR=1 bash scripts/probar-soluciones.sh 2-7   # regenera las salidas esperadas de un ejercicio
```

Cada push a `main` corre las pruebas y, si pasan, publica el sitio en GitHub Pages.
Para que funcione, en **Settings → Pages → Build and deployment → Source** hay que elegir **GitHub Actions**.

## Estilo de las soluciones (cátedra)

Variables al inicio del bloque, llaves siempre, `#define` para tamaños y códigos de retorno, `typedef` para structs,
errores por `stderr`, nombres expresivos, líneas de menos de 120 caracteres y primitivas con los nombres del curso.
