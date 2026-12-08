// Figura isométrica de la lista: una vía con vagones enganchados.
// Cada vagón es un nodo: el cajón grande es la información (con su valor escrito) y el
// bloque de atrás es el campo sig, con el enganche que llega al vagón siguiente.
// El último vagón no tiene enganche (sig == NULL). A la izquierda de la vía, el poste
// "lista" apunta siempre al primer vagón. Adelante están los asientos "valor" y "d".
// Se arma con el kit isométrico (src/lib/iso) y se anima con requestAnimationFrame.

import * as k from '../../lib/iso/iso-kit';

type P3 = [number, number, number];

export const CAPACIDAD = 7;               // lugares de la vía (la lista dinámica no tiene máximo: es la figura)

export interface VistaLista {
  poner(pos: number, valor: number, resultado: 'ok' | 'dup' | 'llena', texto: string): Promise<void>;
  sacar(pos: number, valor: number | undefined, texto: string): Promise<void>;
  ver(pos: number, valor: number | undefined, texto: string): Promise<void>;
  buscar(hasta: number, encontrado: boolean, texto: string): Promise<void>;
  ordenar(orden: number[], texto: string): Promise<void>;
  recorrer(texto: string): Promise<void>;
  vaciar(texto: string): Promise<void>;
  consultar(texto: string, resultado: boolean): Promise<void>;
}

const AZIMUT = 68;
const ANCHO = 720;
const ALTO = 400;

const BASE = { x: -158, y: -30, w: 316, d: 88, r: 8 };
const BASE_H = 10;
const PATA_H = 5;

const PASO = 34;
const X0 = -100;                          // centro del primer vagón
const VIA_X0 = X0 - 26;
const VIA_X1 = X0 + PASO * (CAPACIDAD - 1) + 26;
const RIEL_Y = 8;
const RIEL_Z = 7;                        // altura de la cara de arriba de los rieles
const INFO = { x: -12, y: -11, w: 20, d: 22, r: 2 };
const INFO_H = 14;
const SIG = { x: 9, y: -7, w: 6, d: 14, r: 1.2 };
const SIG_H = 9;
const CHASIS = { x: -14, y: -12, w: 30, d: 24, r: 2 };
const CHASIS_Z = 4;
const CHASIS_H = 3;
const ENGANCHE = { x: 15, y: -1.4, w: PASO - 29, d: 2.8, r: 1 };
const VUELO = RIEL_Z + 52;

const ASIENTO_Y = 38;
const ENTRADA: [number, number] = [-62, ASIENTO_Y];
const DESTINO: [number, number] = [62, ASIENTO_Y];
const PAD_H = 4;
const POSTE: [number, number] = [VIA_X0 - 14, 0];

const lugar = (i: number): P3 => [X0 + PASO * i, 0, RIEL_Z];

const EASE = (t: number) => (t < 0.5 ? 4 * t * t * t : 1 - Math.pow(-2 * t + 2, 3) / 2);
const SALIDA = (t: number) => 1 - Math.pow(1 - t, 4);

interface Vagon {
  g: SVGGElement;
  cuerpo: SVGGElement;
  enganche: SVGGElement;
  texto: SVGTextElement;
  pos: P3;
  valor: number;
}

export function crearFiguraLista(raiz: HTMLElement, reducido: boolean, opciones: { fig?: string; pista?: string } = {}): VistaLista {
  const P = k.fitProjection(
    [...k.boxCorners(BASE, -BASE_H - PATA_H, 0), [0, 0, VUELO + INFO_H + 4], [POSTE[0], 0, 40]],
    ANCHO, ALTO, { pad: 18, azimuth: AZIMUT },
  );
  const en = (p: P3) => k.iso(p, P);
  const S = (paths: k.SolidPaths, style: Parameters<typeof k.solidSvg>[1]) => k.solidSvg(paths, style);
  const L = (d: string, style: Parameters<typeof k.lineSvg>[1]) => k.lineSvg(d, style);
  const D = (pts: k.Flat[], style: Parameters<typeof k.dotsSvg>[1]) => k.dotsSvg(pts, style);
  const profundidad = (pts: [number, number][]) => [...pts].sort((a, b) => k.depthOf([a[0], a[1], 0], P) - k.depthOf([b[0], b[1], 0], P));

  function base() {
    const out = [`<path class="iso-halo" d="${k.haloOf(BASE, -BASE_H - PATA_H, BASE_H, P)}"/>`];
    for (const [x, y] of profundidad(k.corners(BASE, 20))) {
      out.push(S(k.cylinder(x, y, 7, -BASE_H - PATA_H, 1.6, P, 28), { tone: 'lo' }));
      out.push(S(k.cylinder(x, y, 5.4, -BASE_H - PATA_H + 1.6, PATA_H - 1.6, P, 28), { tone: 'mid' }));
    }
    out.push(S(k.slabOf(BASE, -BASE_H, BASE_H, P, 8, 1.6), { tone: 'mid', inner: L(k.sideSeam(BASE, -4, P, 8), { tone: 'faint' }) }));
    out.push(L(k.planOutline(k.insetPlan(BASE, 5), 0, P), { tone: 'lo' }));
    const tornillos = k.corners(BASE, 10);
    out.push(L(tornillos.map(([x, y]) => k.ring(x, y, 2.2, 0, P, 16)).join(''), { tone: 'lo' }));
    out.push(D(tornillos.map(([x, y]) => en([x, y, 0])), { size: 0.5 }));
    // regla con una marca por lugar de la vía (las posiciones de la lista)
    const regla = { x: VIA_X0 + 8, y: -RIEL_Y - 20, w: VIA_X1 - VIA_X0 - 16, d: 6, r: 1 };
    out.push(S(k.slabOf(regla, 0, 0.6, P, 3), { tone: 'lo', crease: 'none' }));
    const marcas = k.topTicks(X0 - PASO / 2, X0 + PASO * (CAPACIDAD - 0.5), PASO / 4, 4, regla.y + 0.8, 0.6, [1.8, 3.4], P);
    out.push(L(marcas.minor, { tone: 'lo' }), L(marcas.major, { tone: 'mid' }));
    return out.join('');
  }

  function asiento([cx, cy]: [number, number], rotulo: string) {
    const plan = { x: cx - 22, y: cy - 12, w: 44, d: 24, r: 4 };
    const out = [S(k.slabOf(plan, 0, PAD_H, P, 6, 0.8), { tone: 'mid' })];
    out.push(L(k.planOutline(k.insetPlan(plan, 4), PAD_H, P, 6), { tone: 'lo' }));
    out.push(D(k.corners(plan, 5).map(([x, y]) => en([x, y, PAD_H])), { size: 0.45 }));
    out.push(k.faceTextSvg(k.sideMatrix([cx, plan.y + plan.d], 1.1, P, 'left'), rotulo, { size: 4, tone: 'mid', anchor: 'middle' }));
    return out.join('');
  }

  function durmientes() {
    const out: string[] = [];
    for (let x = VIA_X0 + 4; x <= VIA_X1 - 4; x += 8.5) {
      out.push(S(k.slabOf({ x: x - 2, y: -RIEL_Y - 6, w: 4, d: (RIEL_Y + 6) * 2, r: 0.8 }, 0, 3, P, 3), { tone: 'lo', crease: 'none' }));
    }
    return out.join('');
  }

  function riel(y: number) {
    const plan = { x: VIA_X0, y: y - 1.6, w: VIA_X1 - VIA_X0, d: 3.2, r: 0.8 };
    const out = [S(k.slabOf(plan, 3, RIEL_Z - 3, P, 3, 0.4), { tone: 'mid', inner: L(k.sideSeam(plan, RIEL_Z - 2, P, 3), { tone: 'faint' }) })];
    const clavos: k.Flat[] = [];
    for (let x = VIA_X0 + 4; x <= VIA_X1 - 4; x += 8.5) clavos.push(en([x, y + (y > 0 ? 2.6 : -2.6), 3]));
    out.push(D(clavos, { size: 0.35, tone: 'lo' }));
    return out.join('');
  }

  function topes() {
    const fin = { x: VIA_X1, y: -RIEL_Y - 4, w: 5, d: (RIEL_Y + 4) * 2, r: 1.2 };
    return S(k.slabOf(fin, 0, RIEL_Z + 7, P, 3, 0.5), { tone: 'mid' })
      + D([en([VIA_X1 + 2.5, -RIEL_Y, RIEL_Z + 7]), en([VIA_X1 + 2.5, RIEL_Y, RIEL_Z + 7])], { size: 0.45 });
  }

  // Poste "lista": el puntero al primer nodo. El brazo llega hasta el frente del primer lugar.
  function poste() {
    const [px, py] = POSTE;
    const out = [S(k.cylinder(px, py, 6, 0, 2, P, 24), { tone: 'lo' })];
    out.push(S(k.cylinder(px, py, 2.6, 2, 30, P, 20), { tone: 'mid' }));
    const brazo = { x: px, y: -1.3, w: (X0 + INFO.x) - px - 3, d: 2.6, r: 1 };
    out.push(S(k.slabOf(brazo, 24, 2.6, P, 3), { tone: 'mid', crease: 'none' }));
    out.push(`<g class="punta">${S(k.slabOf({ x: X0 + INFO.x - 4, y: -2.4, w: 3.4, d: 4.8, r: 1 }, 22.6, 5.4, P, 3), { tone: 'hi' })}</g>`);
    const placa = { x: px - 9, y: 3, w: 18, d: 2, r: 0.6 };
    out.push(S(k.slabOf(placa, 8, 10, P, 3), { tone: 'hi', crease: 'lo' }));
    out.push(k.faceTextSvg(k.sideMatrix([px, placa.y + placa.d], 11.5, P, 'left'), 'lista', { size: 3.6, tone: 'mid', anchor: 'middle' }));
    out.push(D([en([px, py, 32])], { size: 0.6 }));
    return out.join('');
  }

  function vagonSvg() {
    const out = [S(k.slabOf({ x: -10, y: -9, w: 6, d: 18, r: 1 }, 1.5, CHASIS_Z - 1.5, P, 3), { tone: 'lo', crease: 'none' })];
    out.push(S(k.slabOf({ x: 4, y: -9, w: 6, d: 18, r: 1 }, 1.5, CHASIS_Z - 1.5, P, 3), { tone: 'lo', crease: 'none' }));
    out.push(S(k.slabOf(CHASIS, CHASIS_Z, CHASIS_H, P, 4, 0.5), { tone: 'mid' }));
    out.push(`<g class="enganche">${S(k.slabOf(ENGANCHE, CHASIS_Z + 0.6, 1.8, P, 3), { tone: 'mid', crease: 'none' })}`
      + D([en([ENGANCHE.x + ENGANCHE.w - 1, 0, CHASIS_Z + 2.4])], { size: 0.5 }) + '</g>');
    out.push(`<g class="cuerpo">${S(k.slabOf(INFO, CHASIS_Z + CHASIS_H, INFO_H, P, 4, 0.6), { tone: 'hi', crease: 'lo' })}</g>`);
    out.push(L(k.planOutline(k.insetPlan(INFO, 3), CHASIS_Z + CHASIS_H + INFO_H, P, 4), { tone: 'faint' }));
    out.push(S(k.slabOf(SIG, CHASIS_Z + CHASIS_H, SIG_H, P, 3, 0.4), { tone: 'mid' }));
    out.push(D([en([SIG.x + SIG.w / 2, 0, CHASIS_Z + CHASIS_H + SIG_H])], { size: 0.5 }));
    out.push(`<text class="iso-face-text valor" data-tone="mid" font-size="6" font-weight="600" text-anchor="middle" transform="${k.sideMatrix([INFO.x + INFO.w / 2, INFO.y + INFO.d], CHASIS_Z + CHASIS_H + 4, P, 'left')}"></text>`);
    out.push(k.faceTextSvg(k.sideMatrix([SIG.x + SIG.w / 2, SIG.y + SIG.d], CHASIS_Z + CHASIS_H + 3, P, 'left'), 'sig', { size: 2.4, tone: 'lo', anchor: 'middle' }));
    return out.join('');
  }

  const ns = 'http://www.w3.org/2000/svg';
  const svg = k.figureSvg({
    width: ANCHO,
    height: ALTO,
    label: 'Vía con vagones enganchados que representa una lista simplemente enlazada. Cada vagón es un nodo: '
      + 'el cajón con el número es la información y el bloque sig lleva el enganche al vagón siguiente. '
      + 'El poste lista apunta al primero. Adelante están el asiento del valor a poner y el de la variable d.',
    body: [
      base(),
      durmientes(),
      riel(-RIEL_Y),
      poste(),
      riel(RIEL_Y),
      '<g data-capa="lista"></g>',
      topes(),
      asiento(ENTRADA, 'valor'),
      asiento(DESTINO, 'd'),
      '<g data-capa="vuelo"></g>',
    ],
  });

  raiz.innerHTML = `
    <figure class="iso-figure fig-pila">
      <div class="iso-plate">
        <div class="iso-plate-corners" aria-hidden="true">
          <span class="iso-plate-corner" data-corner="fig">${opciones.fig ?? 'Fig 4.1'}</span>
          <span class="iso-plate-corner" data-corner="title">Lista · nodos enlazados</span>
          <span class="iso-plate-corner" data-corner="hint">${opciones.pista ?? 'Usá los botones de arriba'}</span>
          <span class="iso-plate-corner" data-corner="readout" data-readout></span>
        </div>
        <div class="iso-stage">${svg}</div>
      </div>
      <p class="fig-mensaje" aria-live="polite"></p>
    </figure>`;

  const raizSvg = raiz.querySelector('svg')!;
  const capaLista = raizSvg.querySelector<SVGGElement>('[data-capa="lista"]')!;
  const capaVuelo = raizSvg.querySelector<SVGGElement>('[data-capa="vuelo"]')!;
  const punta = raizSvg.querySelector<SVGGElement>('.punta')!;
  const lectura = raiz.querySelector<HTMLElement>('[data-readout]')!;
  const mensaje = raiz.querySelector<HTMLElement>('.fig-mensaje')!;

  const lista: Vagon[] = [];           // lista[0] = primero
  let enDestino: Vagon | null = null;

  function ubicar(v: Vagon, pos: P3) {
    v.pos = pos;
    v.g.setAttribute('transform', k.translateAlong(P, pos));
  }

  function nuevoVagon(valor: number, pos: P3): Vagon {
    const g = document.createElementNS(ns, 'g');
    g.innerHTML = vagonSvg();
    const v: Vagon = { g, cuerpo: g.querySelector('.cuerpo')!, enganche: g.querySelector('.enganche')!, texto: g.querySelector('text.valor')!, pos, valor };
    v.texto.textContent = String(valor);
    ubicar(v, pos);
    return v;
  }

  function encender(v: Vagon | null) {
    raizSvg.querySelectorAll('.cuerpo > .iso-solid[data-lit]').forEach((s) => s.removeAttribute('data-lit'));
    raizSvg.querySelectorAll('text.valor[data-tone="hi"]').forEach((t) => t.setAttribute('data-tone', 'mid'));
    v?.cuerpo.firstElementChild?.setAttribute('data-lit', '');
    v?.texto.setAttribute('data-tone', 'hi');
  }

  // El último no tiene enganche: su sig es NULL. El poste se enciende si hay un primero.
  function enganchar() {
    lista.forEach((v, i) => { v.enganche.style.opacity = i < lista.length - 1 ? '1' : '0'; });
    punta.firstElementChild?.toggleAttribute('data-lit', lista.length > 0);
  }

  function actualizarLectura() {
    const n = lista.length;
    lectura.textContent = `${n} nodo${n === 1 ? '' : 's'} · primero ${n ? lista[0].valor : 'NULL'} · d = ${enDestino ? enDestino.valor : '–'}`;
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

  async function recorrer(v: Vagon, puntos: P3[], ms = 440) {
    for (const destino of puntos) {
      const desde = v.pos;
      const largo = Math.hypot(destino[0] - desde[0], destino[1] - desde[1], destino[2] - desde[2]);
      await animar(Math.max(220, ms * Math.min(1.5, largo / 90)), (t) => ubicar(v, mezclar(desde, destino, t)));
    }
  }

  // Todos los vagones ruedan a su lugar según su posición en la lista.
  async function acomodar(ms = 520, saltear: Vagon | null = null) {
    const vagones = lista.filter((v) => v !== saltear);
    const desde = vagones.map((v) => v.pos);
    const hacia = vagones.map((v) => lugar(lista.indexOf(v)));
    await animar(ms, (t) => vagones.forEach((v, i) => ubicar(v, mezclar(desde[i], hacia[i], t))), SALIDA);
  }

  async function aparecer(v: Vagon, ms = 220) {
    await animar(ms, (t) => { v.g.style.opacity = String(t); }, SALIDA);
    v.g.style.removeProperty('opacity');
  }

  async function desvanecer(v: Vagon, ms = 240) {
    await animar(ms, (t) => { v.g.style.opacity = String(1 - t); }, SALIDA);
    v.g.remove();
  }

  async function sacudir(ms = 420) {
    const inicio = lista.map((v) => v.pos);
    await animar(ms, (t) => {
      const dx = Math.sin(t * Math.PI * 4) * (1 - t) * 2.2;
      lista.forEach((v, i) => ubicar(v, [inicio[i][0] + dx, inicio[i][1], inicio[i][2]]));
    }, (t) => t);
    lista.forEach((v, i) => ubicar(v, inicio[i]));
  }

  async function parpadear(v: Vagon, ms = 700) {
    await animar(ms, (t) => {
      const on = Math.floor(t * 6) % 2 === 0;
      v.cuerpo.firstElementChild?.toggleAttribute('data-lit', on);
    }, (t) => t);
  }

  async function dejarEnDestino(v: Vagon) {
    const viejo = enDestino;
    enDestino = v;
    if (viejo) await desvanecer(viejo, 200);
    await recorrer(v, [[DESTINO[0], DESTINO[1], VUELO], [DESTINO[0], DESTINO[1], PAD_H]]);
  }

  // Se pintan de atrás hacia adelante: el primero queda más lejos del observador.
  function ordenarCapa() {
    lista.forEach((v) => capaLista.appendChild(v.g));
  }

  // act recorre la lista: se enciende cada nodo hasta el índice 'hasta' (incluido).
  async function pasarPor(hasta: number, ms = 300) {
    for (let i = 0; i <= hasta && i < lista.length; i++) {
      encender(lista[i]);
      await animar(ms, () => {});
    }
  }

  enganchar();
  actualizarLectura();
  avisar('La lista está vacía: lista vale NULL y no hay vagones en la vía.');

  return {
    async poner(pos, valor, resultado, texto) {
      const v = nuevoVagon(valor, [ENTRADA[0], ENTRADA[1], PAD_H + 6]);
      v.g.style.opacity = '0';
      capaVuelo.appendChild(v.g);
      encender(v);
      await Promise.all([aparecer(v), recorrer(v, [[ENTRADA[0], ENTRADA[1], PAD_H]], 200)]);
      const arriba: P3 = [lugar(pos)[0], 0, VUELO];
      await recorrer(v, [[ENTRADA[0], ENTRADA[1], VUELO], arriba]);
      if (resultado !== 'ok') {
        avisar(texto, 'mal');
        if (resultado === 'dup' && lista[pos]) await parpadear(lista[pos], 600);
        else await sacudir();
        await recorrer(v, [[ENTRADA[0], ENTRADA[1], VUELO], [ENTRADA[0], ENTRADA[1], PAD_H]]);
        await desvanecer(v);
        encender(lista[0] ?? null);
        return;
      }
      lista.splice(pos, 0, v);
      avisar(texto, 'ok');
      await acomodar(460, v);                            // se abre el hueco
      await recorrer(v, [lugar(pos)], 320);
      ordenarCapa();
      enganchar();
      encender(v);
      actualizarLectura();
    },

    async sacar(pos, valor, texto) {
      const v = lista[pos];
      if (valor === undefined || !v) {
        avisar(texto, 'mal');
        await sacudir();
        return;
      }
      lista.splice(pos, 1);
      encender(v);
      capaVuelo.appendChild(v.g);
      v.enganche.style.opacity = '0';
      avisar(texto, 'ok');
      await recorrer(v, [[v.pos[0], 0, VUELO]], 380);
      await Promise.all([acomodar(), dejarEnDestino(v)]);
      enganchar();
      encender(lista[0] ?? null);
      actualizarLectura();
    },

    async ver(pos, valor, texto) {
      const v = lista[pos];
      if (valor === undefined || !v) {
        avisar(texto, 'mal');
        await sacudir();
        return;
      }
      if (pos > 0) await pasarPor(pos, 220);
      const copia = nuevoVagon(v.valor, [...v.pos] as P3);
      copia.enganche.style.opacity = '0';
      copia.g.style.opacity = '0';
      capaVuelo.appendChild(copia.g);
      encender(copia);
      avisar(texto, 'ok');
      await Promise.all([aparecer(copia, 240), recorrer(copia, [[v.pos[0], 0, RIEL_Z + 20]], 260)]);
      await dejarEnDestino(copia);
      encender(v);
      actualizarLectura();
    },

    async buscar(hasta, encontrado, texto) {
      if (!lista.length) {
        avisar(texto, 'mal');
        await sacudir(300);
        return;
      }
      avisar('Se recorre la lista desde el primero, siguiendo los enganches…');
      await pasarPor(Math.min(hasta, lista.length - 1), 320);
      avisar(texto, encontrado ? 'ok' : 'mal');
      if (encontrado) await parpadear(lista[hasta]);
      else { encender(null); await sacudir(300); }
      encender(encontrado ? lista[hasta] : lista[0]);
    },

    async ordenar(orden, texto) {
      avisar(texto, 'ok');
      if (lista.length < 2) return;
      const viejos = [...lista];
      const nuevos = orden.map((i) => viejos[i]);
      lista.splice(0, lista.length, ...nuevos);
      const desde = lista.map((v) => v.pos);
      await animar(260, (t) => lista.forEach((v, i) => ubicar(v, [desde[i][0], 0, RIEL_Z + 16 * t])), SALIDA);
      lista.forEach((v) => capaVuelo.appendChild(v.g));
      const arriba = lista.map((v) => v.pos);
      await animar(700, (t) => lista.forEach((v, i) => ubicar(v, mezclar(arriba[i], [lugar(i)[0], 0, RIEL_Z + 16], t))));
      await animar(260, (t) => lista.forEach((v, i) => ubicar(v, [lugar(i)[0], 0, RIEL_Z + 16 * (1 - t)])), SALIDA);
      ordenarCapa();
      enganchar();
      encender(lista[0] ?? null);
      actualizarLectura();
    },

    async recorrer(texto) {
      if (!lista.length) {
        avisar(texto, 'mal');
        await sacudir(300);
        return;
      }
      avisar(texto, 'ok');
      await pasarPor(lista.length - 1, 340);
      encender(lista[0]);
    },

    async vaciar(texto) {
      avisar(texto, 'ok');
      if (!lista.length) return;
      const todos = [...lista];
      await Promise.all(todos.map(async (v, i) => {
        await animar(i * 90, () => {});
        const desde = v.pos;
        await animar(420, (t) => {
          ubicar(v, [desde[0], desde[1], desde[2] + 24 * t]);
          v.g.style.opacity = String(1 - t);
        }, SALIDA);
        v.g.remove();
      }));
      lista.length = 0;
      enganchar();
      encender(null);
      actualizarLectura();
    },

    async consultar(texto, resultado) {
      avisar(texto, resultado ? 'mal' : 'ok');
      const primero = lista[0];
      if (!primero) {
        await sacudir(300);
        return;
      }
      await parpadear(primero, 900);
      encender(primero);
    },
  };
}
