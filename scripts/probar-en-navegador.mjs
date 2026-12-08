// Corre las soluciones con el mismo motor que usa el sitio (xcc en WebAssembly)
// y compara la salida estándar con las pruebas de gcc. Uso: node scripts/probar-en-navegador.mjs [carpeta...]
import { readFileSync, readdirSync, existsSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';
import { ccWasmURL, runtimeWasmURL, runtimeMap, headers, CRepl } from '@basthon/xcc-wasm';
import { ejecutarProyecto } from '../src/compilador/motor.ts';

const raiz = path.join(path.dirname(fileURLToPath(import.meta.url)), '..');
const sol = path.join(raiz, 'soluciones');
const recursos = {
  ccModule: await WebAssembly.compile(readFileSync(ccWasmURL)),
  runtimeModule: await WebAssembly.compile(readFileSync(runtimeWasmURL)),
  runtimeMap, headers, CRepl,
};
const pedidas = process.argv.slice(2);
const carpetas = pedidas.length ? pedidas : readdirSync(sol).filter((d) => d !== '_comun');
let fallas = 0;
for (const c of carpetas) {
  const dir = path.join(sol, c);
  const archivos = [];
  const leer = (d) => readdirSync(d).filter((f) => /\.(c|h)$/.test(f)).forEach((f) => archivos.push({ nombre: f, contenido: readFileSync(path.join(d, f), 'utf8') }));
  leer(dir);
  if (existsSync(path.join(dir, 'usa'))) readFileSync(path.join(dir, 'usa'), 'utf8').split(/\s+/).filter(Boolean).forEach((l) => leer(path.join(sol, '_comun', l)));
  let datos = [];
  let ok = true;
  const pruebas = existsSync(path.join(dir, 'pruebas')) ? readdirSync(path.join(dir, 'pruebas')).filter((f) => f.endsWith('.in')).sort() : [];
  for (const p of pruebas) {
    const entrada = readFileSync(path.join(dir, 'pruebas', p), 'utf8');
    const esperada = readFileSync(path.join(dir, 'pruebas', p.replace(/\.in$/, '.out')), 'utf8');
    const r = await ejecutarProyecto(recursos, { archivos, entrada, datos });
    datos = r.datos;
    const salida = r.partes.filter((x) => x.tipo === 'out').map((x) => x.texto).join('');
    if (r.estado !== 'ok' || salida !== esperada) {
      ok = false;
      console.log(`✗ ${c} ${p}: ${r.estado}`);
      console.log(r.salida.slice(0, 1500));
      if (r.estado === 'ok') {
        const a = salida.split('\n'), b = esperada.split('\n');
        const i = a.findIndex((l, k) => l !== b[k]);
        console.log(`  primera diferencia en línea ${i + 1}:\n  obtenido: ${JSON.stringify(a[i])}\n  esperado: ${JSON.stringify(b[i])}`);
      }
    }
  }
  if (ok) console.log(`✓ ${c} (${pruebas.length} prueba/s)`); else fallas++;
}
process.exit(fallas ? 1 : 0);
