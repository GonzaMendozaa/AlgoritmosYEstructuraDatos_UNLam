// Figura isométrica de la cola: una cinta de rodillos con un tope al frente.
// Cada caja es un elemento con su valor escrito. Las cajas entran por atrás (ult),
// ruedan hasta apoyarse en la anterior y salen por adelante (pri), contra el tope.
// A la izquierda está el asiento "valor" (lo que se pone) y a la derecha el asiento "d".
// Se arma con el kit isométrico (src/lib/iso) y se anima con requestAnimationFrame.

import * as k from '../../lib/iso/iso-kit';

type P3 = [number, number, number];

export const CAPACIDAD = 6;               // TAM_COLA 48 bytes / (sizeof(unsigned) + sizeof(int)) = 6

export interface VistaCola {
  poner(valor: number, ok: boolean): Promise<void>;
  sacar(valor: number | undefined): Promise<void>;
  verPrimero(valor: number | undefined): Promise<void>;
  vaciar(): Promise<void>;
  consultar(texto: string, resultado: boolean): Promise<void>;
}

const ANCHO = 680;
const ALTO = 360;

const BASE = { x: -170, y: -46, w: 340, d: 92, r: 8 };
const BASE_H = 10;
const PATA_H = 5;

const CINTA_Z = 26;                       // altura de la cara de arriba de los rodillos
const CINTA_X0 = -72;
const CINTA_X1 = 78;
const RIEL_Y = 19;
const CAJA = { x: -9, y: -14, w: 18, d: 28, r: 2 };
const CAJA_H = 13;
const PASO = 22;
const FRENTE_X = 62;                      // centro de la caja que está primera
const TOPE_X = FRENTE_X + 11;
const VUELO = CINTA_Z + 44;

const ENTRADA: [number, number] = [-128, 0];
const DESTINO: [number, number] = [128, 0];
const PAD_H = 4;

const lugar = (i: number): P3 => [FRENTE_X - PASO * i, 0, CINTA_Z];

const EASE = (t: number) => (t < 0.5 ? 4 * t * t * t : 1 - Math.pow(-2 * t + 2, 3) / 2);
const SALIDA = (t: number) => 1 - Math.pow(1 - t, 4);

interface Caja {
  g: SVGGElement;
  cuerpo: SVGGElement;
  texto: SVGTextElement;
  pos: P3;
  valor: number;
}

export function crearFiguraCola(raiz: HTMLElement, reducido: boolean, opciones: { fig?: string; pista?: string } = {}): VistaCola {
  const P = k.fitProjection(
    [...k.boxCorners(BASE, -BASE_H - PATA_H, 0), [0, 0, VUELO + CAJA_H + 2], [ENTRADA[0], 0, VUELO + CAJA_H], [DESTINO[0], 0, VUELO + CAJA_H]],
    ANCHO, ALTO, { pad: 18, azimuth: 60 },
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
    const regla = { x: -66, y: BASE.y + BASE.d - 12, w: 140, d: 6, r: 1 };
    out.push(S(k.slabOf(regla, 0, 0.6, P, 3), { tone: 'lo', crease: 'none' }));
    const marcas = k.topTicks(regla.x + 4, regla.x + regla.w - 4, 4, 5, regla.y + 0.8, 0.6, [1.8, 3.2], P);
    out.push(L(marcas.minor, { tone: 'lo' }), L(marcas.major, { tone: 'mid' }));
    return out.join('');
  }

  function asiento([cx, cy]: [number, number], rotulo: string) {
    const plan = { x: cx - 26, y: cy - 26, w: 52, d: 52, r: 4 };
    const out = [S(k.slabOf(plan, 0, PAD_H, P, 6, 0.8), { tone: 'mid' })];
    out.push(L(k.planOutline(k.insetPlan(plan, 4), PAD_H, P, 6), { tone: 'lo' }));
    out.push(D(k.corners(plan, 6).map(([x, y]) => en([x, y, PAD_H])), { size: 0.45 }));
    out.push(k.faceTextSvg(k.sideMatrix([cx, plan.y + plan.d], 1.1, P, 'left'), rotulo, { size: 4, tone: 'mid', anchor: 'middle' }));
    return out.join('');
  }

  function pata(x: number, y: number) {
    return S(k.slabOf({ x: x - 2.5, y: y - 2.5, w: 5, d: 5, r: 1 }, 0, CINTA_Z - 6, P, 3, 0.4), { tone: 'mid' })
      + S(k.slabOf({ x: x - 4, y: y - 4, w: 8, d: 8, r: 1.4 }, 0, 2, P, 3), { tone: 'lo' });
  }

  function riel(y: number) {
    const plan = { x: CINTA_X0, y: y - 2, w: CINTA_X1 - CINTA_X0, d: 4, r: 1 };
    const out = [S(k.slabOf(plan, CINTA_Z - 6, 8, P, 3, 0.5), { tone: 'mid', inner: L(k.sideSeam(plan, CINTA_Z - 2, P, 3), { tone: 'faint' }) })];
    const tornillos: k.Flat[] = [];
    for (let x = CINTA_X0 + 6; x < CINTA_X1; x += PASO / 2) tornillos.push(en([x, y, CINTA_Z + 2]));
    out.push(D(tornillos, { size: 0.4, tone: 'lo' }));
    return out.join('');
  }

  function rodillos() {
    const out: string[] = [];
    for (let x = CINTA_X0 + 5; x < CINTA_X1 - 3; x += 7) {
      out.push(S(k.slabOf({ x: x - 1.6, y: -RIEL_Y + 2, w: 3.2, d: (RIEL_Y - 2) * 2, r: 1.5 }, CINTA_Z - 3, 3, P, 4), { tone: 'mid', crease: 'none' }));
    }
    return out.join('');
  }

  function tope() {
    const plan = { x: TOPE_X, y: -RIEL_Y, w: 5, d: RIEL_Y * 2, r: 1.2 };
    return S(k.slabOf(plan, CINTA_Z - 6, 6 + 9, P, 3, 0.5), { tone: 'mid' })
      + S(k.slabOf({ x: TOPE_X - 1.2, y: -12, w: 1.4, d: 24, r: 0.6 }, CINTA_Z + 1, 7, P, 3), { tone: 'lo' })
      + D([en([TOPE_X + 2.5, -RIEL_Y + 3, CINTA_Z + 9]), en([TOPE_X + 2.5, RIEL_Y - 3, CINTA_Z + 9])], { size: 0.45 });
  }

  function entradaGuia() {
    const plan = { x: CINTA_X0 - 6, y: -RIEL_Y, w: 5, d: RIEL_Y * 2, r: 1.2 };
    return S(k.slabOf(plan, CINTA_Z - 6, 8, P, 3, 0.5), { tone: 'mid' });
  }

  function cajaSvg() {
    const out = [`<g class="cuerpo">${S(k.slabOf(CAJA, 0, CAJA_H, P, 4, 0.6), { tone: 'hi', crease: 'lo' })}</g>`];
    out.push(L(k.planOutline(k.insetPlan(CAJA, 3), CAJA_H, P, 4), { tone: 'faint' }));
    out.push(`<text class="iso-face-text valor" data-tone="mid" font-size="6" font-weight="600" text-anchor="middle" transform="${k.sideMatrix([0, CAJA.y + CAJA.d], 3.6, P, 'left')}"></text>`);
    return out.join('');
  }

  const ns = 'http://www.w3.org/2000/svg';
  const patas: [number, number][] = [[CINTA_X0 + 4, -RIEL_Y], [CINTA_X1 - 4, -RIEL_Y], [CINTA_X0 + 4, RIEL_Y], [CINTA_X1 - 4, RIEL_Y]];
  const svg = k.figureSvg({
    width: ANCHO,
    height: ALTO,
    label: 'Cinta de rodillos que representa una cola. Cada caja es un elemento con su valor al frente. '
      + 'Las cajas entran por atrás y salen por adelante, contra el tope. A la izquierda está el asiento del valor a poner y a la derecha el de la variable d.',
    body: [
      base(),
      asiento(ENTRADA, 'valor'),
      asiento(DESTINO, 'd'),
      patas.filter(([, y]) => y < 0).map(([x, y]) => pata(x, y)).join(''),
      riel(-RIEL_Y),
      rodillos(),
      entradaGuia(),
      '<g data-capa="cola"></g>',
      tope(),
      patas.filter(([, y]) => y > 0).map(([x, y]) => pata(x, y)).join(''),
      riel(RIEL_Y),
      '<g data-capa="vuelo"></g>',
    ],
  });

  raiz.innerHTML = `
    <figure class="iso-figure fig-pila">
      <div class="iso-plate">
        <div class="iso-plate-corners" aria-hidden="true">
          <span class="iso-plate-corner" data-corner="fig">${opciones.fig ?? 'Fig 3.1'}</span>
          <span class="iso-plate-corner" data-corner="title">Cola · FIFO</span>
          <span class="iso-plate-corner" data-corner="hint">${opciones.pista ?? 'Usá los botones de arriba'}</span>
          <span class="iso-plate-corner" data-corner="readout" data-readout></span>
        </div>
        <div class="iso-stage">${svg}</div>
      </div>
      <p class="fig-mensaje" aria-live="polite"></p>
    </figure>`;

  const raizSvg = raiz.querySelector('svg')!;
  const capaCola = raizSvg.querySelector<SVGGElement>('[data-capa="cola"]')!;
  const capaVuelo = raizSvg.querySelector<SVGGElement>('[data-capa="vuelo"]')!;
  const lectura = raiz.querySelector<HTMLElement>('[data-readout]')!;
  const mensaje = raiz.querySelector<HTMLElement>('.fig-mensaje')!;

  const cola: Caja[] = [];            // cola[0] = primero (pri), último = ult
  let enDestino: Caja | null = null;

  function ubicar(c: Caja, pos: P3) {
    c.pos = pos;
    c.g.setAttribute('transform', k.translateAlong(P, pos));
  }

  function nuevaCaja(valor: number, pos: P3): Caja {
    const g = document.createElementNS(ns, 'g');
    g.innerHTML = cajaSvg();
    const c: Caja = { g, cuerpo: g.querySelector('.cuerpo')!, texto: g.querySelector('text')!, pos, valor };
    c.texto.textContent = String(valor);
    ubicar(c, pos);
    return c;
  }

  function encender(c: Caja | null) {
    raizSvg.querySelectorAll('.cuerpo > .iso-solid[data-lit]').forEach((s) => s.removeAttribute('data-lit'));
    raizSvg.querySelectorAll('text.valor[data-tone="hi"]').forEach((t) => t.setAttribute('data-tone', 'mid'));
    c?.cuerpo.firstElementChild?.setAttribute('data-lit', '');
    c?.texto.setAttribute('data-tone', 'hi');
  }

  function actualizarLectura() {
    const n = cola.length;
    lectura.textContent = `${n} de ${CAPACIDAD} · primero ${n ? cola[0].valor : '–'} · d = ${enDestino ? enDestino.valor : '–'}`;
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

  async function recorrer(c: Caja, puntos: P3[], ms = 440) {
    for (const destino of puntos) {
      const desde = c.pos;
      const largo = Math.hypot(destino[0] - desde[0], destino[1] - desde[1], destino[2] - desde[2]);
      await animar(Math.max(220, ms * Math.min(1.5, largo / 90)), (t) => ubicar(c, mezclar(desde, destino, t)));
    }
  }

  // Las cajas ruedan hacia adelante hasta su lugar (con un pequeño rebote al apoyarse).
  async function avanzar(ms = 520) {
    const desde = cola.map((c) => c.pos);
    await animar(ms, (t) => cola.forEach((c, i) => ubicar(c, mezclar(desde[i], lugar(i), t))), SALIDA);
  }

  async function aparecer(c: Caja, ms = 220) {
    await animar(ms, (t) => { c.g.style.opacity = String(t); }, SALIDA);
    c.g.style.removeProperty('opacity');
  }

  async function desvanecer(c: Caja, ms = 240) {
    await animar(ms, (t) => { c.g.style.opacity = String(1 - t); }, SALIDA);
    c.g.remove();
  }

  async function sacudir(ms = 420) {
    const inicio = cola.map((c) => c.pos);
    await animar(ms, (t) => {
      const dx = Math.sin(t * Math.PI * 4) * (1 - t) * 2.2;
      cola.forEach((c, i) => ubicar(c, [inicio[i][0] + dx, inicio[i][1], inicio[i][2]]));
    }, (t) => t);
    cola.forEach((c, i) => ubicar(c, inicio[i]));
  }

  async function dejarEnDestino(c: Caja) {
    const viejo = enDestino;
    enDestino = c;
    if (viejo) await desvanecer(viejo, 200);
    await recorrer(c, [[DESTINO[0], DESTINO[1], VUELO], [DESTINO[0], DESTINO[1], PAD_H]]);
  }

  // En el SVG las cajas se pintan de atrás hacia adelante: primero la última (ult).
  function ordenarCapa() {
    [...cola].reverse().forEach((c) => capaCola.appendChild(c.g));
  }

  actualizarLectura();
  avisar('La cola está vacía: no hay cajas sobre la cinta.');

  return {
    async poner(valor, ok) {
      const c = nuevaCaja(valor, [ENTRADA[0], ENTRADA[1], PAD_H + 6]);
      c.g.style.opacity = '0';
      capaVuelo.appendChild(c.g);
      encender(c);
      await Promise.all([aparecer(c), recorrer(c, [[ENTRADA[0], ENTRADA[1], PAD_H]], 200)]);
      const atras: P3 = [CINTA_X0 + 2, 0, CINTA_Z];
      await recorrer(c, [[ENTRADA[0], ENTRADA[1], VUELO], [atras[0], 0, VUELO], [atras[0], 0, CINTA_Z + 6]]);
      if (!ok) {
        avisar(`Cola llena: no entra otro int, ponerEnCola devuelve 0 y ${valor} no se guarda.`, 'mal');
        await sacudir();
        await recorrer(c, [[atras[0], 0, VUELO], [ENTRADA[0], ENTRADA[1], VUELO], [ENTRADA[0], ENTRADA[1], PAD_H]]);
        await desvanecer(c);
        encender(cola[0] ?? null);
        return;
      }
      await recorrer(c, [atras], 200);
      cola.push(c);
      ordenarCapa();
      avisar(`${valor} entra por el final (ult) y rueda hasta quedar detrás del anterior. El primero no cambia${cola.length === 1 ? ': como estaba vacía, también es el primero' : ''}.`, 'ok');
      await avanzar(Math.max(420, 900 - cola.length * 60));
      encender(cola[0]);
      actualizarLectura();
    },

    async sacar(valor) {
      const primero = cola[0];
      if (valor === undefined || !primero) {
        avisar('Cola vacía: sacarDeCola devuelve 0 y no toca d.', 'mal');
        await sacudir();
        return;
      }
      cola.shift();
      encender(primero);
      capaVuelo.appendChild(primero.g);
      avisar(`Sale el primero (${primero.valor}): se copia en d. Los demás avanzan un lugar.`, 'ok');
      await recorrer(primero, [[primero.pos[0], 0, VUELO]], 380);
      await Promise.all([avanzar(), dejarEnDestino(primero)]);
      encender(cola[0] ?? null);
      actualizarLectura();
    },

    async verPrimero(valor) {
      const primero = cola[0];
      if (valor === undefined || !primero) {
        avisar('Cola vacía: verPrimeroCola devuelve 0 y no toca d.', 'mal');
        await sacudir();
        return;
      }
      const copia = nuevaCaja(primero.valor, [...primero.pos] as P3);
      copia.g.style.opacity = '0';
      capaVuelo.appendChild(copia.g);
      encender(copia);
      avisar(`verPrimeroCola copia ${primero.valor} en d, pero la caja se queda primera en la cola.`, 'ok');
      await Promise.all([aparecer(copia, 240), recorrer(copia, [[primero.pos[0], 0, CINTA_Z + 18]], 260)]);
      await recorrer(copia, [[primero.pos[0], 0, VUELO]], 240);
      await dejarEnDestino(copia);
      encender(primero);
      actualizarLectura();
    },

    async vaciar() {
      if (!cola.length) {
        avisar('vaciarCola: no había nada que liberar.', 'ok');
        return;
      }
      avisar('vaciarCola libera todos los elementos, del primero al último. d no cambia.', 'ok');
      const todas = [...cola];
      await Promise.all(todas.map(async (c, i) => {
        await animar(i * 90, () => {});
        const desde = c.pos;
        await animar(420, (t) => {
          ubicar(c, [desde[0], desde[1], desde[2] + 24 * t]);
          c.g.style.opacity = String(1 - t);
        }, SALIDA);
        c.g.remove();
      }));
      cola.length = 0;
      encender(null);
      actualizarLectura();
    },

    async consultar(texto, resultado) {
      avisar(texto, resultado ? 'mal' : 'ok');
      const primero = cola[0];
      if (!primero) {
        await sacudir(300);
        return;
      }
      await animar(900, (t) => {
        const on = Math.floor(t * 6) % 2 === 0;
        primero.cuerpo.firstElementChild?.toggleAttribute('data-lit', on);
      }, (t) => t);
      encender(primero);
    },
  };
}
