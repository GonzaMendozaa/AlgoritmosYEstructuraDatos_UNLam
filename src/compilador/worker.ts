// Web Worker del compilador: carga xcc (WebAssembly) una sola vez y ejecuta proyectos.
// Corre aparte del hilo de la página, así un bucle infinito no congela el sitio
// (la página puede terminar el worker y crear otro).
import { ccWasmURL, runtimeWasmURL, runtimeMap, headers, CRepl } from '@basthon/xcc-wasm';
import { ejecutarProyecto, type PedidoEjecucion, type Recursos } from './motor';

let recursos: Promise<Recursos> | null = null;

async function compilarWasm(ruta: URL): Promise<WebAssembly.Module> {
  const respuesta = await fetch(ruta);
  if (!respuesta.ok) throw new Error(`No se pudo descargar ${ruta.pathname} (${respuesta.status})`);
  return WebAssembly.compile(await respuesta.arrayBuffer());
}

function cargar(): Promise<Recursos> {
  if (!recursos) {
    recursos = (async () => ({
      ccModule: await compilarWasm(ccWasmURL),
      runtimeModule: await compilarWasm(runtimeWasmURL),
      runtimeMap,
      headers,
      CRepl: CRepl as unknown as Recursos['CRepl'],
    }))();
  }
  return recursos;
}

self.onmessage = async (e: MessageEvent) => {
  const { tipo, pedido } = e.data as { tipo: 'precargar' | 'ejecutar'; pedido?: PedidoEjecucion };
  try {
    const r = await cargar();
    if (tipo === 'precargar') {
      self.postMessage({ tipo: 'listo' });
      return;
    }
    const resultado = await ejecutarProyecto(r, pedido!);
    self.postMessage({ tipo: 'resultado', resultado });
  } catch (error) {
    self.postMessage({ tipo: 'fallo', mensaje: error instanceof Error ? error.message : String(error) });
  }
};
