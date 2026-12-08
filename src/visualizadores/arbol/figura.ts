// Figura isométrica del árbol binario de búsqueda: un tablero clasificador de fichas.
// Cada nodo es un módulo sobre un pedestal, con su valor en el frente. Los niveles se
// alejan hacia adelante (el nivel 0, la raíz, queda al fondo) y, dentro del tablero, cada
// nodo ocupa la columna de su posición en orden: leído de izquierda a derecha, el árbol
// ya está ordenado. Los rieles del piso unen cada nodo con sus hijos izq y der.
// Una ficha baja desde la raíz y en cada nodo compara: si es menor dobla a la izquierda,
// si es mayor a la derecha, hasta llegar a un lugar vacío (un puntero NULL).
// Se arma con el kit isométrico (src/lib/iso) y se anima con requestAnimationFrame.

import * as k from '../../lib/iso/iso-kit';

type P3 = [number, number, number];

export const MAX_NIVELES = 5;             // niveles 0 a 4 (la figura; el árbol dinámico no tiene máximo)

/** Un nodo ya ubicado: valor, nivel (0 = raíz), columna en orden y valores de sus hijos. */
export interface NodoVista { valor: number; nivel: number; orden: number; izq?: number; der?: number }

export interface VistaArbol {
  /** Dibuja el árbol nuevo moviendo cada nodo a su lugar. 'nuevo' aparece, 'quitado' se va. */
  acomodar(nodos: NodoVista[], opciones?: { nuevo?: number; quitado?: number }): Promise<void>;
  /** La ficha baja comparando con cada valor del camino. */
  bajarFicha(valor: number, camino: number[], final: 'inserta' | 'encuentra' | 'dup' | 'no-esta' | 'sin-lugar', texto: string): Promise<void>;
  /** Se encienden los nodos en el orden de visita; la lectura va mostrando la salida. */
  visitar(orden: number[], texto: string): Promise<void>;
  /** Marca los niveles ocupados en la regla del costado. */
  medir(niveles: number, texto: string): Promise<void>;
  /** Copia el valor de un nodo al asiento d. */
  copiar(valor: number, texto: string): Promise<void>;
  /** El nodo 'quita' sale; si hay reemplazo, su información sube al lugar del eliminado. */
  quitar(valor: number, reemplazo: number | undefined, texto: string): Promise<void>;
  avisar(texto: string, tipo?: 'ok' | 'mal' | ''): void;
  sacudir(): Promise<void>;
}

const AZIMUT = 76;
const ELEVACION = 36;
const ANCHO = 760;
const ALTO = 420;

const BASE = { x: -168, y: -104, w: 336, d: 184, r: 10 };
const BASE_H = 10;
const PATA_H = 5;

const NIVEL_Y0 = -70;
const NIVEL_PASO = 34;
const COL_PASO = 21;
const PEDESTAL_R = 4.6;
const PEDESTAL_H = 6;
const INFO = { x: -7.5, y: -5, w: 15, d: 10, r: 1.4 };
const INFO_H = 10;
const RIEL_H = 1.6;
const VUELO = 46;

const ENTRADA: [number, number] = [-122, -82];
const DESTINO: [number, number] = [122, -82];
const PAD_H = 4;
const REGLA_X = -154;
const POSTE: [number, number] = [0, NIVEL_Y0 - 24];

const nivelY = (n: number) => NIVEL_Y0 + NIVEL_PASO * n;

const EASE = (t: number) => (t < 0.5 ? 4 * t * t * t : 1 - Math.pow(-2 * t + 2, 3) / 2);
const SALIDA = (t: number) => 1 - Math.pow(1 - t, 4);

interface Modulo { g: SVGGElement; cuerpo: SVGGElement; texto: SVGTextElement; pos: P3; valor: number }

export function crearFiguraArbol(raiz: HTMLElement, reducido: boolean, opciones: { fig?: string; pista?: string } = {}): VistaArbol {
  const P = k.fitProjection(
    [...k.boxCorners(BASE, -BASE_H - PATA_H, 0), [0, NIVEL_Y0, VUELO + 14], [POSTE[0], POSTE[1], 40]],
    ANCHO, ALTO, { pad: 16, azimuth: AZIMUT, elevation: ELEVACION },
  );
  const en = (p: P3) => k.iso(p, P);
  const S = (paths: k.SolidPaths, style: Parameters<typeof k.solidSvg>[1]) => k.solidSvg(paths, style);
  const L = (d: string, style: Parameters<typeof k.lineSvg>[1]) => k.lineSvg(d, style);
  const D = (pts: k.Flat[], style: Parameters<typeof k.dotsSvg>[1]) => k.dotsSvg(pts, style);
  const profundidad = (pts: [number, number][]) => [...pts].sort((a, b) => k.depthOf([a[0], a[1], 0], P) - k.depthOf([b[0], b[1], 0], P));

  // ---------- partes fijas ----------
  function base() {
    const out = [`<path class="iso-halo" d="${k.haloOf(BASE, -BASE_H - PATA_H, BASE_H, P)}"/>`];
    for (const [x, y] of profundidad(k.corners(BASE, 22))) {
      out.push(S(k.cylinder(x, y, 7, -BASE_H - PATA_H, 1.6, P, 28), { tone: 'lo' }));
      out.push(S(k.cylinder(x, y, 5.4, -BASE_H - PATA_H + 1.6, PATA_H - 1.6, P, 28), { tone: 'mid' }));
    }
    out.push(S(k.slabOf(BASE, -BASE_H, BASE_H, P, 8, 1.6), { tone: 'mid', inner: L(k.sideSeam(BASE, -4, P, 8), { tone: 'faint' }) }));
    out.push(L(k.planOutline(k.insetPlan(BASE, 5), 0, P), { tone: 'lo' }));
    const tornillos = k.corners(BASE, 10);
    out.push(L(tornillos.map(([x, y]) => k.ring(x, y, 2.2, 0, P, 16)).join(''), { tone: 'lo' }));
    out.push(D(tornillos.map(([x, y]) => en([x, y, 0])), { size: 0.5 }));
    // ranuras de cada nivel: las filas donde pueden ir los nodos
    for (let n = 0; n < MAX_NIVELES; n++) {
      out.push(L(k.lineOnTop([-140, nivelY(n) + 8], [150, nivelY(n) + 8], 0, P), { tone: 'faint', free: true }));
    }
    // placa de identificación, adelante a la derecha
    const placa = { x: 100, y: BASE.y + BASE.d - 16, w: 52, d: 9, r: 1.2 };
    out.push(S(k.slabOf(placa, 0, 0.8, P, 4), { tone: 'lo' }));
    out.push(L(k.planOutline(k.insetPlan(placa, 1.4), 0.8, P, 4), { tone: 'faint' }));
    for (const [y, largo] of [[3.2, 34], [5.0, 24], [6.8, 30]] as const) {
      out.push(L(k.lineOnTop([placa.x + 7, placa.y + y], [placa.x + 7 + largo, placa.y + y], 0.8, P), { tone: 'lo', free: true }));
    }
    out.push(D([en([placa.x + 3, placa.y + 4.5, 0.8]), en([placa.x + placa.w - 3, placa.y + 4.5, 0.8])], { size: 0.45 }));
    return out.join('');
  }

  // Regla de niveles a la izquierda: una marca por nivel; las ocupadas se encienden (altura).
  function regla() {
    const plan = { x: REGLA_X - 4, y: nivelY(0) - 10, w: 8, d: NIVEL_PASO * (MAX_NIVELES - 1) + 20, r: 1.2 };
    const out = [S(k.slabOf(plan, 0, 1.2, P, 3), { tone: 'lo', crease: 'none' })];
    const marcas = k.topTicks(nivelY(0) - 8, nivelY(MAX_NIVELES - 1) + 8, NIVEL_PASO / 4, 4, REGLA_X + 4, 1.2, [2, 3.8], P, 'y');
    out.push(L(marcas.minor, { tone: 'lo' }));
    for (let n = 0; n < MAX_NIVELES; n++) {
      out.push(`<g class="marca-nivel" data-nivel="${n}">${S(k.slabOf({ x: REGLA_X - 2.4, y: nivelY(n) - 1.6, w: 4.8, d: 3.2, r: 0.8 }, 1.2, 1, P, 3), { tone: 'mid' })}</g>`);
      out.push(k.faceTextSvg(k.topMatrix([REGLA_X - 9, nivelY(n) + 1.4], 0, P, 'x'), String(n), { size: 4, tone: 'mid', anchor: 'middle' }));
    }
    return out.join('');
  }

  function asiento([cx, cy]: [number, number], rotulo: string) {
    const plan = { x: cx - 16, y: cy - 12, w: 32, d: 24, r: 4 };
    const out = [S(k.slabOf(plan, 0, PAD_H, P, 6, 0.8), { tone: 'mid' })];
    out.push(L(k.planOutline(k.insetPlan(plan, 4), PAD_H, P, 6), { tone: 'lo' }));
    out.push(D(k.corners(plan, 5).map(([x, y]) => en([x, y, PAD_H])), { size: 0.45 }));
    out.push(k.faceTextSvg(k.sideMatrix([cx, plan.y + plan.d], 1.1, P, 'left'), rotulo, { size: 4, tone: 'mid', anchor: 'middle' }));
    return out.join('');
  }

  // Poste "raíz": el puntero al primer nodo. Su brazo llega hasta el lugar de la raíz.
  function poste() {
    const [px, py] = POSTE;
    const out = [S(k.cylinder(px, py, 6, 0, 2, P, 24), { tone: 'lo' })];
    out.push(S(k.cylinder(px, py, 2.6, 2, 30, P, 20), { tone: 'mid' }));
    const brazo = { x: -1.3, y: py, w: 2.6, d: (NIVEL_Y0 + INFO.y) - py - 3, r: 1 };
    out.push(S(k.slabOf(brazo, 24, 2.6, P, 3), { tone: 'mid', crease: 'none' }));
    out.push(`<g class="punta">${S(k.slabOf({ x: -2.4, y: NIVEL_Y0 + INFO.y - 4, w: 4.8, d: 3.4, r: 1 }, 22.6, 5.4, P, 3), { tone: 'hi' })}</g>`);
    const placa = { x: px + 3, y: py - 9, w: 2, d: 18, r: 0.6 };
    out.push(S(k.slabOf(placa, 8, 10, P, 3), { tone: 'hi', crease: 'lo' }));
    out.push(k.faceTextSvg(k.sideMatrix([placa.x + placa.w, py], 11.5, P, 'right'), 'raíz', { size: 3.6, tone: 'mid', anchor: 'middle' }));
    out.push(D([en([px, py, 32])], { size: 0.6 }));
    return out.join('');
  }

  function moduloSvg() {
    const out = [S(k.cylinder(0, 0, PEDESTAL_R + 1.6, 0, 1.4, P, 24), { tone: 'lo' })];
    out.push(S(k.cylinder(0, 0, PEDESTAL_R, 1.4, PEDESTAL_H - 1.4, P, 24), { tone: 'mid', crease: 'none' }));
    out.push(`<g class="cuerpo">${S(k.slabOf(INFO, PEDESTAL_H, INFO_H, P, 4, 0.6), { tone: 'hi', crease: 'lo' })}</g>`);
    out.push(L(k.planOutline(k.insetPlan(INFO, 2.6), PEDESTAL_H + INFO_H, P, 4), { tone: 'faint' }));
    // los dos enchufes de arriba: izq y der
    out.push(D([en([INFO.x + 3.2, 0, PEDESTAL_H + INFO_H]), en([INFO.x + INFO.w - 3.2, 0, PEDESTAL_H + INFO_H])], { size: 0.55 }));
    out.push(`<text class="iso-face-text valor" data-tone="mid" font-size="6" font-weight="600" text-anchor="middle" transform="${k.sideMatrix([0, INFO.y + INFO.d], PEDESTAL_H + 3.4, P, 'left')}"></text>`);
    return out.join('');
  }

  function fichaSvg() {
    return S(k.cylinder(0, 0, 7.5, 0, 4, P, 32, 0.8), { tone: 'hi', crease: 'lo' })
      + L(k.ring(0, 0, 5.6, 4, P, 28), { tone: 'faint' })
      + `<text class="iso-face-text valor" data-tone="hi" font-size="5.6" font-weight="700" text-anchor="middle" transform="${k.topMatrix([0, 2], 4, P, 'x')}"></text>`;
  }

  const ns = 'http://www.w3.org/2000/svg';
  const svg = k.figureSvg({
    width: ANCHO,
    height: ALTO,
    label: 'Tablero clasificador que representa un árbol binario de búsqueda. Cada módulo es un nodo con su valor; '
      + 'la raíz está al fondo y cada nivel queda más adelante. Los rieles del piso unen cada nodo con sus hijos. '
      + 'Una ficha baja desde la raíz y en cada nodo dobla a la izquierda si es menor o a la derecha si es mayor.',
    body: [
      base(),
      regla(),
      poste(),
      '<g data-capa="rieles"></g>',
      '<g data-capa="nodos"></g>',
      asiento(ENTRADA, 'valor'),
      asiento(DESTINO, 'd'),
      '<g data-capa="vuelo"></g>',
    ],
  });

  raiz.innerHTML = `
    <figure class="iso-figure fig-arbol">
      <div class="iso-plate">
        <div class="iso-plate-corners" aria-hidden="true">
          <span class="iso-plate-corner" data-corner="fig">${opciones.fig ?? 'Fig 6.1'}</span>
          <span class="iso-plate-corner" data-corner="title">Árbol binario de búsqueda</span>
          <span class="iso-plate-corner" data-corner="hint">${opciones.pista ?? 'Usá los botones de arriba'}</span>
          <span class="iso-plate-corner" data-corner="readout" data-readout></span>
        </div>
        <div class="iso-stage">${svg}</div>
      </div>
      <p class="fig-mensaje" aria-live="polite"></p>
    </figure>`;

  const raizSvg = raiz.querySelector('svg')!;
  const capaRieles = raizSvg.querySelector<SVGGElement>('[data-capa="rieles"]')!;
  const capaNodos = raizSvg.querySelector<SVGGElement>('[data-capa="nodos"]')!;
  const capaVuelo = raizSvg.querySelector<SVGGElement>('[data-capa="vuelo"]')!;
  const punta = raizSvg.querySelector<SVGGElement>('.punta')!;
  const lectura = raiz.querySelector<HTMLElement>('[data-readout]')!;
  const mensaje = raiz.querySelector<HTMLElement>('.fig-mensaje')!;

  const modulos = new Map<number, Modulo>();
  let nodos: NodoVista[] = [];
  let enDestino: SVGGElement | null = null;
  let textoLectura = '';

  const lugarDe = (n: NodoVista, total: number): P3 => [(n.orden - (total - 1) / 2) * COL_PASO, nivelY(n.nivel), 0];

  function ubicar(m: { g: SVGGElement; pos: P3 }, pos: P3) {
    m.pos = pos;
    m.g.setAttribute('transform', k.translateAlong(P, pos));
  }

  function nuevoModulo(valor: number, pos: P3): Modulo {
    const g = document.createElementNS(ns, 'g');
    g.innerHTML = moduloSvg();
    const m: Modulo = { g, cuerpo: g.querySelector('.cuerpo')!, texto: g.querySelector('text.valor')!, pos, valor };
    m.texto.textContent = String(valor);
    ubicar(m, pos);
    return m;
  }

  function nuevaFicha(valor: number, pos: P3) {
    const g = document.createElementNS(ns, 'g');
    g.innerHTML = fichaSvg();
    g.querySelector('text.valor')!.textContent = String(valor);
    g.querySelector('.iso-solid')?.setAttribute('data-lit', '');
    const f = { g, pos };
    ubicar(f, pos);
    capaVuelo.appendChild(g);
    return f;
  }

  function encender(valores: number[]) {
    for (const m of modulos.values()) {
      const on = valores.includes(m.valor);
      m.cuerpo.firstElementChild?.toggleAttribute('data-lit', on);
      m.texto.setAttribute('data-tone', on ? 'hi' : 'mid');
    }
  }

  // Rieles en el piso: de cada padre baja un tramo, cruza hasta la columna del hijo y llega al hijo.
  function dibujarRieles() {
    const total = nodos.length;
    const porValor = new Map(nodos.map((n) => [n.valor, n]));
    const out: string[] = [];
    const tramos: { plan: k.Plan; prof: number }[] = [];
    for (const n of nodos) {
      const [px, py] = lugarDe(n, total);
      for (const lado of ['izq', 'der'] as const) {
        const v = n[lado];
        if (v === undefined) continue;
        const h = porValor.get(v)!;
        const [hx, hy] = lugarDe(h, total);
        const medio = py + NIVEL_PASO / 2;
        const x0 = Math.min(px, hx), x1 = Math.max(px, hx);
        tramos.push({ plan: { x: px - 1, y: py + 4, w: 2, d: medio - py - 3, r: 0.6 }, prof: medio });
        tramos.push({ plan: { x: x0 - 1, y: medio - 1, w: x1 - x0 + 2, d: 2, r: 0.6 }, prof: medio });
        tramos.push({ plan: { x: hx - 1, y: medio, w: 2, d: hy - medio - 4, r: 0.6 }, prof: hy });
      }
    }
    tramos.sort((a, b) => a.prof - b.prof);
    for (const t of tramos) out.push(S(k.slabOf(t.plan, 0, RIEL_H, P, 2), { tone: 'mid', crease: 'none' }));
    // los punteros NULL: un tapón chico donde podría engancharse un hijo
    const tapones: k.Flat[] = [];
    for (const n of nodos) {
      if (n.nivel >= MAX_NIVELES - 1) continue;
      const [px, py] = lugarDe(n, total);
      if (n.izq === undefined) tapones.push(en([px - 5, py + 9, 0]));
      if (n.der === undefined) tapones.push(en([px + 5, py + 9, 0]));
    }
    out.push(D(tapones, { size: 0.5, tone: 'lo' }));
    capaRieles.innerHTML = out.join('');
  }

  function ordenarCapa() {
    const lista = [...modulos.values()].sort((a, b) => k.depthOf(a.pos, P) - k.depthOf(b.pos, P));
    lista.forEach((m) => capaNodos.appendChild(m.g));
  }

  function actualizarLectura() {
    const n = nodos.length;
    const raizN = nodos.find((x) => x.nivel === 0);
    const altura = n ? Math.max(...nodos.map((x) => x.nivel)) + 1 : 0;
    lectura.textContent = textoLectura || `${n} nodo${n === 1 ? '' : 's'} · altura ${altura} · raíz ${raizN ? raizN.valor : 'NULL'}`;
    punta.firstElementChild?.toggleAttribute('data-lit', n > 0);
  }

  function avisar(texto: string, tipo: 'ok' | 'mal' | '' = '') {
    mensaje.textContent = texto;
    mensaje.dataset.tipo = tipo;
  }

  function animar(ms: number, cuadro: (t: number) => void, curva = EASE) {
    const total = reducido ? 1 : ms;
    return new Promise<void>((listo) => {
      const inicio = performance.now();
      const paso = (ahora: number) => {
        const t = total <= 0 ? 1 : Math.min(1, (ahora - inicio) / total);
        cuadro(curva(t));
        if (t < 1) requestAnimationFrame(paso); else listo();
      };
      requestAnimationFrame(paso);
    });
  }

  const mezclar = (a: P3, b: P3, t: number): P3 => [a[0] + (b[0] - a[0]) * t, a[1] + (b[1] - a[1]) * t, a[2] + (b[2] - a[2]) * t];

  async function viajar(f: { g: SVGGElement; pos: P3 }, puntos: P3[], ms = 360) {
    for (const destino of puntos) {
      const desde = f.pos;
      const largo = Math.hypot(destino[0] - desde[0], destino[1] - desde[1], destino[2] - desde[2]);
      await animar(Math.max(180, ms * Math.min(1.6, largo / 80)), (t) => ubicar(f, mezclar(desde, destino, t)));
    }
  }

  async function parpadear(m: Modulo, ms = 700) {
    await animar(ms, (t) => {
      const on = Math.floor(t * 6) % 2 === 0;
      m.cuerpo.firstElementChild?.toggleAttribute('data-lit', on);
    }, (t) => t);
  }

  async function sacudir(ms = 380) {
    const todos = [...modulos.values()];
    const inicio = todos.map((m) => m.pos);
    await animar(ms, (t) => {
      const dx = Math.sin(t * Math.PI * 4) * (1 - t) * 2;
      todos.forEach((m, i) => ubicar(m, [inicio[i][0] + dx, inicio[i][1], inicio[i][2]]));
    }, (t) => t);
    todos.forEach((m, i) => ubicar(m, inicio[i]));
  }

  async function desvanecer(g: SVGGElement, ms = 240) {
    await animar(ms, (t) => { g.style.opacity = String(1 - t); }, SALIDA);
    g.remove();
  }

  async function dejarEnDestino(g: SVGGElement, f: { g: SVGGElement; pos: P3 }) {
    const viejo = enDestino;
    enDestino = g;
    if (viejo) await desvanecer(viejo, 180);
    await viajar(f, [[f.pos[0], f.pos[1], VUELO], [DESTINO[0], DESTINO[1], VUELO], [DESTINO[0], DESTINO[1], PAD_H]]);
  }

  async function acomodar(nuevos: NodoVista[], op: { nuevo?: number; quitado?: number } = {}) {
    nodos = nuevos;
    const total = nuevos.length;
    capaRieles.style.transition = 'none';
    await animar(140, (t) => { capaRieles.style.opacity = String(1 - t); }, SALIDA);
    // los que ya no están se van
    for (const [v, m] of modulos) {
      if (!nuevos.some((n) => n.valor === v)) {
        modulos.delete(v);
        if (v !== op.quitado) m.g.remove();
      }
    }
    const moviendo: { m: Modulo; desde: P3; hacia: P3 }[] = [];
    const aparecen: Modulo[] = [];
    for (const n of nuevos) {
      const hacia = lugarDe(n, total);
      let m = modulos.get(n.valor);
      if (!m) {
        m = nuevoModulo(n.valor, hacia);
        m.g.style.opacity = '0';
        modulos.set(n.valor, m);
        capaNodos.appendChild(m.g);
        aparecen.push(m);
        continue;
      }
      moviendo.push({ m, desde: m.pos, hacia });
    }
    await animar(moviendo.length ? 460 : 1, (t) => moviendo.forEach((x) => ubicar(x.m, mezclar(x.desde, x.hacia, t))), SALIDA);
    ordenarCapa();
    dibujarRieles();
    if (aparecen.length) {
      const hacia = aparecen.map((m) => m.pos);
      await animar(280, (t) => aparecen.forEach((m, i) => {
        ubicar(m, [hacia[i][0], hacia[i][1], 10 * (1 - t)]);
        m.g.style.opacity = String(t);
      }), SALIDA);
      aparecen.forEach((m) => m.g.style.removeProperty('opacity'));
    }
    await animar(200, (t) => { capaRieles.style.opacity = String(t); }, SALIDA);
    actualizarLectura();
  }

  actualizarLectura();
  avisar('El árbol está vacío: la raíz vale NULL.');

  return {
    acomodar,
    avisar,
    sacudir: () => sacudir(),

    async bajarFicha(valor, camino, final, texto) {
      textoLectura = '';
      const f = nuevaFicha(valor, [ENTRADA[0], ENTRADA[1], PAD_H]);
      f.g.style.opacity = '0';
      await animar(200, (t) => { f.g.style.opacity = String(t); }, SALIDA);
      const total = nodos.length;
      const porValor = new Map(nodos.map((n) => [n.valor, n]));
      await viajar(f, [[ENTRADA[0], ENTRADA[1], VUELO], [0, NIVEL_Y0, VUELO]]);
      for (const v of camino) {
        const n = porValor.get(v)!;
        const [x, y] = lugarDe(n, total);
        await viajar(f, [[x, y, PEDESTAL_H + INFO_H + 8]], 300);
        encender([v]);
        const cmp = valor < v ? 'menor: va a la izquierda' : valor > v ? 'mayor: va a la derecha' : 'igual';
        avisar(`Compara ${valor} con ${v}: es ${cmp}.`);
        await animar(reducido ? 1 : 420, () => {});
      }
      if (final === 'inserta' || final === 'sin-lugar' || final === 'no-esta') {
        const ultimo = camino.length ? porValor.get(camino[camino.length - 1]) : undefined;
        if (ultimo) {
          const [x, y] = lugarDe(ultimo, total);
          const lado = valor < ultimo.valor ? -1 : 1;
          await viajar(f, [[x + lado * 5, y + 9, 10]], 260);
        }
        avisar(texto, final === 'inserta' ? 'ok' : 'mal');
        if (final === 'inserta') {
          await animar(200, (t) => { f.g.style.opacity = String(1 - t); }, SALIDA);
          f.g.remove();
        } else {
          await sacudir();
          await viajar(f, [[f.pos[0], f.pos[1], VUELO], [ENTRADA[0], ENTRADA[1], VUELO], [ENTRADA[0], ENTRADA[1], PAD_H]]);
          await desvanecer(f.g);
          encender([]);
        }
        return;
      }
      const m = modulos.get(camino[camino.length - 1])!;
      avisar(texto, final === 'encuentra' ? 'ok' : 'mal');
      await parpadear(m, 600);
      encender([m.valor]);
      if (final === 'dup') await sacudir();
      await viajar(f, [[f.pos[0], f.pos[1], VUELO], [ENTRADA[0], ENTRADA[1], VUELO], [ENTRADA[0], ENTRADA[1], PAD_H]]);
      await desvanecer(f.g);
    },

    async visitar(orden, texto) {
      if (!orden.length) {
        avisar(texto, 'mal');
        await sacudir();
        return;
      }
      avisar(texto, 'ok');
      const salida: number[] = [];
      for (const v of orden) {
        encender([v]);
        salida.push(v);
        textoLectura = salida.join(' ');
        actualizarLectura();
        await animar(reducido ? 1 : 520, () => {});
      }
      encender([]);
      await animar(reducido ? 1 : 900, () => {});
      textoLectura = '';
      actualizarLectura();
    },

    async medir(niveles, texto) {
      avisar(texto, 'ok');
      const marcas = [...raizSvg.querySelectorAll<SVGGElement>('.marca-nivel')];
      for (let n = 0; n < niveles; n++) {
        marcas[n]?.querySelector('.iso-solid')?.setAttribute('data-lit', '');
        encender(nodos.filter((x) => x.nivel === n).map((x) => x.valor));
        await animar(reducido ? 1 : 420, () => {});
      }
      await animar(reducido ? 1 : 1200, () => {});
      marcas.forEach((m) => m.querySelector('.iso-solid')?.removeAttribute('data-lit'));
      encender([]);
    },

    async copiar(valor, texto) {
      const m = modulos.get(valor);
      if (!m) return;
      avisar(texto, 'ok');
      const f = nuevaFicha(valor, [m.pos[0], m.pos[1], PEDESTAL_H + INFO_H]);
      const g = f.g;
      await dejarEnDestino(g, f);
    },

    async quitar(valor, reemplazo, texto) {
      const m = modulos.get(valor);
      if (!m) return;
      avisar(texto, 'ok');
      encender([valor]);
      await parpadear(m, 500);
      // la información del eliminado va al asiento d
      const f = nuevaFicha(valor, [m.pos[0], m.pos[1], PEDESTAL_H + INFO_H]);
      await dejarEnDestino(f.g, f);
      if (reemplazo !== undefined) {
        const r = modulos.get(reemplazo)!;
        encender([reemplazo]);
        capaVuelo.appendChild(r.g);
        const destino = m.pos;
        await viajar(r, [[r.pos[0], r.pos[1], 30], [destino[0], destino[1], 30]], 340);
        await desvanecer(m.g, 160);
        modulos.delete(valor);
        modulos.delete(reemplazo);
        // el reemplazo ocupa el lugar del eliminado: queda registrado con su propio valor
        modulos.set(reemplazo, r);
        await viajar(r, [destino], 200);
        capaNodos.appendChild(r.g);
      } else {
        await animar(320, (t) => {
          ubicar(m, [m.pos[0], m.pos[1], 20 * t]);
          m.g.style.opacity = String(1 - t);
        }, SALIDA);
        m.g.remove();
        modulos.delete(valor);
      }
      encender([]);
    },
  };
}
