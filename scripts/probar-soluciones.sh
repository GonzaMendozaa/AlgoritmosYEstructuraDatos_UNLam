#!/usr/bin/env bash
# Compila cada solución de /soluciones con gcc y corre sus lotes de prueba.
# Uso: scripts/probar-soluciones.sh [carpeta...]   (sin argumentos: todas)
# Para generar las salidas esperadas la primera vez: GENERAR=1 scripts/probar-soluciones.sh 2-1
set -u
RAIZ="$(cd "$(dirname "$0")/.." && pwd)"
SOL="$RAIZ/soluciones"
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT
fallas=0
carpetas=("$@")
if [ ${#carpetas[@]} -eq 0 ]; then
  for d in "$SOL"/*/; do
    n="$(basename "$d")"
    [ "$n" = "_comun" ] || carpetas+=("$n")
  done
fi
for n in "${carpetas[@]}"; do
  dir="$SOL/$n"
  trabajo="$TMP/$n"
  mkdir -p "$trabajo"
  cp "$dir"/*.c "$dir"/*.h "$trabajo"/ 2>/dev/null
  if [ -f "$dir/usa" ]; then
    for lib in $(cat "$dir/usa"); do cp "$SOL/_comun/$lib"/* "$trabajo"/; done
  fi
  if ! (cd "$trabajo" && gcc -std=c99 -Wall -Wextra -pedantic -Wno-unused-parameter -Werror -o prog *.c -lm 2> compilacion.txt); then
    echo "✗ $n: no compila"; cat "$trabajo/compilacion.txt"; fallas=$((fallas+1)); continue
  fi
  ok=1
  for entrada in "$dir"/pruebas/*.in; do
    [ -e "$entrada" ] || continue
    base="${entrada%.in}"
    (cd "$trabajo" && timeout 10 ./prog < "$entrada" > salida.txt 2> errores.txt)
    if [ "${GENERAR:-0}" = "1" ]; then
      cp "$trabajo/salida.txt" "$base.out"; echo "  generado $(basename "$base").out"; continue
    fi
    if ! diff -u "$base.out" "$trabajo/salida.txt" > "$trabajo/diff.txt"; then
      echo "✗ $n: falla la prueba $(basename "$base")"; head -40 "$trabajo/diff.txt"; ok=0
    fi
  done
  if [ $ok -eq 1 ]; then echo "✓ $n"; else fallas=$((fallas+1)); fi
done
[ $fallas -eq 0 ] || { echo "$fallas solucion(es) con problemas"; exit 1; }
