// Figura isométrica de la pila: un dispensador de platos con resorte.
// Cada plato es un elemento. El plato de arriba (el tope) siempre queda a la misma altura:
// al poner, el resorte se comprime y la pila baja; al sacar, el resorte empuja y sube.
// La regla del costado marca cuántos elementos hay (0 a CAPACIDAD).
// A la izquierda está el asiento "valor" (lo que se pone) y a la derecha el asiento "d"
// (la variable donde sacarDePila y verTope copian el dato).
// Se arma con el kit isométrico (src/lib/iso) y se anima con requestAnimationFrame.

import * as k from '../../lib/iso/iso-kit';

export interface VistaConceptual {
  poner(valor: number, ok: boolean): Promise<void>;
  sacar(valor: number | undefined): Promise<void>;
  verTope(valor: number | undefined): Promise<void>;
  vaciar(): Promise<void>;
  consultar(texto: string, resultado: boolean): Promise<void>;
}

type P3 = [number, number, number];

export const CAPACIDAD = 6;               // TAM_PILA 48 bytes / (sizeof(unsigned) + sizeof(int)) = 6

const ANCHO = 680;
const ALTO = 380;

const BASE = { x: -158, y: -50, w: 320, d: 100, r: 8 };
const BASE_H = 10;
const PATA_H = 5;

const PLATO = { x: -24, y: -24, w: 48, d: 48, r: 3 };
const PLATO_H = 7;
const ACCESO = 100;                       // altura de la cara de arriba del tope, siempre la misma
const TAPAS = ACCESO + 10;                // arriba de los postes
const VUELO = ACCESO + 20;                // altura a la que viajan los platos

const POSTES: [number, number][] = [[-32, -32], [32, -32], [-32, 32], [32, 32]];
const ASIENTO_Z = 4;
const VARILLA_TOPE = 46;
const TOPE_GOMA = 50;

const COLUMNA = { x: 44, y: -8, w: 6, d: 8, r: 1 };

const ENTRADA: [number, number] = [-112, 0];
const DESTINO: [number, number] = [118, 0];
const PAD_H = 4;

const platTope = (n: number) => ACCESO - PLATO_H * n;        // cara de arriba de la plataforma

const EASE = (t: number) => (t < 0.5 ? 4 * t * t * t : 1 - Math.pow(-2 * t + 2, 3) / 2);   // in-out
const SALIDA = (t: number) => 1 - Math.pow(1 - t, 4);                                       // out
const RESORTE = (t: number) => 1 - Math.exp(-6 * t) * Math.cos(9 * t);                     // sube y asienta

interface Plato {
  g: SVGGElement;
  cuerpo: SVGGElement;
  texto: SVGTextElement;
  pos: P3;
  valor: number;
}

export function crearFiguraPila(raiz: HTMLElement, reducido: boolean, opciones: { fig?: string; pista?: string } = {}): VistaConceptual {
  const P = k.fitProjection(
    [
      ...k.boxCorners(BASE, -BASE_H - PATA_H, 0),
      [0, 0, VUELO + PLATO_H + 2],
      [ENTRADA[0], 0, VUELO + PLATO_H],
      [DESTINO[0], 0, VUELO + PLATO_H],
    ],
    ANCHO, ALTO, { pad: 18, azimuth: 60 },
  );
  const en = (p: P3) => k.iso(p, P);
  const S = (paths: k.SolidPaths, style: Parameters<typeof k.solidSvg>[1]) => k.solidSvg(paths, style);
  const L = (d: string, style: Parameters<typeof k.lineSvg>[1]) => k.lineSvg(d, style);
  const D = (pts: k.Flat[], style: Parameters<typeof k.dotsSvg>[1]) => k.dotsSvg(pts, style);
  const profundidad = (pts: [number, number][]) => [...pts].sort((a, b) => k.depthOf([a[0], a[1], 0], P) - k.depthOf([b[0], b[1], 0], P));

  // ---------- partes fijas ----------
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
    // regla a lo largo del borde de adelante
    const regla = { x: -60, y: BASE.y + BASE.d - 14, w: 140, d: 7, r: 1 };
    out.push(S(k.slabOf(regla, 0, 0.6, P, 3), { tone: 'lo', crease: 'none' }));
    const marcas = k.topTicks(regla.x + 4, regla.x + regla.w - 4, 4, 5, regla.y + 0.8, 0.6, [2, 3.6], P);
    out.push(L(marcas.minor, { tone: 'lo' }), L(marcas.major, { tone: 'mid' }));
    out.push(D([en([regla.x + 2, regla.y + 3.5, 0.6]), en([regla.x + regla.w - 2, regla.y + 3.5, 0.6])], { size: 0.45 }));
    // placa de identificación
    const placa = { x: 92, y: BASE.y + BASE.d - 16, w: 40, d: 10, r: 1.2 };
    out.push(S(k.slabOf(placa, 0, 0.8, P, 4), { tone: 'lo' }));
    out.push(L(k.planOutline(k.insetPlan(placa, 1.4), 0.8, P, 4), { tone: 'faint' }));
    for (const [y, largo] of [[3.6, 26], [5.4, 18], [7.2, 22]] as const) {
      out.push(L(k.lineOnTop([placa.x + 6, placa.y + y], [placa.x + 6 + largo, placa.y + y], 0.8, P), { tone: 'lo', free: true }));
    }
    out.push(D([en([placa.x + 3, placa.y + 5, 0.8]), en([placa.x + placa.w - 3, placa.y + 5, 0.8])], { size: 0.45 }));
    return out.join('');
  }

  function asiento([cx, cy]: [number, number], rotulo: string) {
    const plan = { x: cx - 30, y: cy - 30, w: 60, d: 60, r: 4 };
    const out = [S(k.slabOf(plan, 0, PAD_H, P, 6, 0.8), { tone: 'mid' })];
    out.push(L(k.planOutline(k.insetPlan(plan, 4), PAD_H, P, 6), { tone: 'lo' }));
    const t = k.corners(plan, 6);
    out.push(D(t.map(([x, y]) => en([x, y, PAD_H])), { size: 0.45 }));
    out.push(k.faceTextSvg(k.sideMatrix([cx, plan.y + plan.d], 1.1, P, 'left'), rotulo, { size: 4, tone: 'mid', anchor: 'middle' }));
    return out.join('');
  }

  function poste([x, y]: [number, number]) {
    const out = [S(k.cylinder(x, y, 4.6, 0, 3, P, 24), { tone: 'mid' })];
    out.push(S(k.cylinder(x, y, 2.6, 3, TAPAS - 3, P, 20), {
      tone: 'mid', crease: 'none',
      inner: L([30, 60, ACCESO].map((z) => k.sideArc(x, y, 2.6, z, P, 12)).join(''), { tone: 'faint' }),
    }));
    out.push(S(k.cylinder(x, y, 3.4, TAPAS, 2, P, 20), { tone: 'mid' }));
    out.push(D([en([x, y, TAPAS + 2])], { size: 0.45, tone: 'hi' }));
    return out.join('');
  }

  function centro() {
    const out = [S(k.cylinder(0, 0, 12, 0, ASIENTO_Z, P, 40, 0.6), { tone: 'mid' })];
    out.push(L(k.ring(0, 0, 9, ASIENTO_Z, P, 32), { tone: 'faint' }));
    out.push(D(k.circleRing(0, 0, 10.5, 6).map(([x, y]) => en([x, y, ASIENTO_Z])), { size: 0.4, tone: 'lo' }));
    return out.join('');
  }

  function varilla() {
    return S(k.cylinder(0, 0, 2.2, ASIENTO_Z, VARILLA_TOPE - ASIENTO_Z, P, 16), { tone: 'mid', crease: 'none' })
      + S(k.cylinder(0, 0, 3.4, VARILLA_TOPE, TOPE_GOMA - VARILLA_TOPE, P, 20), { tone: 'lo' });
  }

  function columna() {
    const out = [S(k.slabOf(COLUMNA, 0, ACCESO + 4, P, 3, 0.4), { tone: 'mid' })];
    out.push(S(k.slabOf(k.insetPlan(COLUMNA, -1), ACCESO + 4, 2, P, 3, 0.4), { tone: 'mid' }));
    const cara = COLUMNA.y + COLUMNA.d;
    const borde = COLUMNA.x + COLUMNA.w;
    const marcas: string[] = [];
    const mayores: string[] = [];
    for (let c = 0; c <= CAPACIDAD; c++) {
      const z = platTope(c) - 2;
      const largo = c === 0 || c === CAPACIDAD ? 3.6 : 2.2;
      (largo > 3 ? mayores : marcas).push(k.segment([borde, cara, z], [borde - largo, cara, z], P));
    }
    out.push(L(marcas.join(''), { tone: 'lo' }), L(mayores.join(''), { tone: 'mid' }));
    out.push(D([en([COLUMNA.x + 3, COLUMNA.y + 4, ACCESO + 6])], { size: 0.45 }));
    return out.join('');
  }

  // ---------- partes que se mueven (armadas en reposo, en z = 0) ----------
  function plataforma() {
    const out = [S(k.cylinder(0, 0, 10, -6, 3, P, 32), { tone: 'lo' })];
    out.push(S(k.cylinder(0, 0, 4, -3, 3, P, 20), { tone: 'mid' }));
    const plan = k.insetPlan(PLATO, -2);
    out.push(S(k.slabOf(plan, -3, 3, P, 6, 0.6), { tone: 'mid' }));
    out.push(L(k.planOutline(k.insetPlan(plan, 4), 0, P, 6), { tone: 'faint' }));
    out.push(D(k.corners(plan, 4).map(([x, y]) => en([x, y, 0])), { size: 0.4, tone: 'lo' }));
    return out.join('');
  }

  function brazo() {
    const plan = { x: 26, y: 1, w: 21, d: 6, r: 1 };
    const out = [S(k.slabOf(plan, -3, 2, P, 3, 0.4), { tone: 'mid' })];
    out.push(S(k.slabOf({ x: 43, y: 0.6, w: 4.4, d: 6.8, r: 0.8 }, -3.4, 2.8, P, 3), { tone: 'hi', lit: true }));
    out.push(D([en([30, 4, -1])], { size: 0.4, tone: 'lo' }));
    return out.join('');
  }

  function platoSvg() {
    const pie = k.insetPlan(PLATO, 4);
    const out = [S(k.slabOf(pie, 0, 1, P, 4), { tone: 'lo', crease: 'none' })];
    out.push(`<g class="cuerpo">${S(k.slabOf(PLATO, 1, PLATO_H - 1, P, 5, 0.6), { tone: 'hi', crease: 'lo' })}</g>`);
    out.push(L(k.planOutline(k.insetPlan(PLATO, 4), PLATO_H, P, 5), { tone: 'faint' }));
    out.push(`<text class="iso-face-text valor" data-tone="mid" font-size="5.4" font-weight="600" text-anchor="middle" transform="${k.sideMatrix([0, PLATO.y + PLATO.d], 1.9, P, 'left')}"></text>`);
    return out.join('');
  }

  function resorte(z0: number, z1: number) {
    const vueltas = 7;
    const r = 8.6;
    const [vx, vy] = k.towardViewer(P);
    const pasos = vueltas * 28;
    const atras: k.Flat[][] = [];
    const adelante: k.Flat[][] = [];
    let actual: k.Flat[] = [];
    let frente: boolean | null = null;
    for (let i = 0; i <= pasos; i++) {
      const t = (i / pasos) * vueltas * Math.PI * 2;
      const p: P3 = [Math.cos(t) * r, Math.sin(t) * r, z0 + ((z1 - z0) * i) / pasos];
      const f = Math.cos(t) * vx + Math.sin(t) * vy > 0;
      if (frente !== null && f !== frente) {
        actual.push(en(p));
        (frente ? adelante : atras).push(actual);
        actual = [];
      }
      frente = f;
      actual.push(en(p));
    }
    (frente ? adelante : atras).push(actual);
    const d = (ls: k.Flat[][]) => ls.map((l) => k.pathOf(l)).join('');
    return { atras: d(atras), adelante: d(adelante) };
  }

  // ---------- armado ----------
  const ns = 'http://www.w3.org/2000/svg';
  const [frenteX, frenteY] = k.towardViewer(P);
  const postesAtras = POSTES.filter(([x, y]) => x * frenteX + y * frenteY < 10);
  const postesAdelante = POSTES.filter(([x, y]) => x * frenteX + y * frenteY >= 10);

  const svg = k.figureSvg({
    width: ANCHO,
    height: ALTO,
    label: 'Dispensador de platos con resorte que representa una pila. Cada plato es un elemento con su valor escrito al frente. '
      + 'El plato de arriba es el tope. A la izquierda está el asiento del valor a poner y a la derecha el asiento de la variable d.',
    body: [
      base(),
      asiento(ENTRADA, 'valor'),
      asiento(DESTINO, 'd'),
      centro(),
      profundidad(postesAtras).map(poste).join(''),
      columna(),
      '<g data-parte="resorte-atras"></g>',
      varilla(),
      '<g data-parte="resorte-adelante"></g>',
      `<g data-parte="plataforma">${plataforma()}</g>`,
      '<g data-capa="pila"></g>',
      profundidad(postesAdelante).map(poste).join(''),
      `<g data-parte="brazo">${brazo()}</g>`,
      '<g data-capa="vuelo"></g>',
    ],
  });

  raiz.innerHTML = `
    <figure class="iso-figure fig-pila">
      <div class="iso-plate">
        <div class="iso-plate-corners" aria-hidden="true">
          <span class="iso-plate-corner" data-corner="fig">${opciones.fig ?? 'Fig 2.1'}</span>
          <span class="iso-plate-corner" data-corner="title">Pila · LIFO</span>
          <span class="iso-plate-corner" data-corner="hint">${opciones.pista ?? 'Usá los botones de arriba'}</span>
          <span class="iso-plate-corner" data-corner="readout" data-readout></span>
        </div>
        <div class="iso-stage">${svg}</div>
      </div>
      <p class="fig-mensaje" aria-live="polite"></p>
    </figure>`;

  const raizSvg = raiz.querySelector('svg')!;
  const q = <T extends Element>(sel: string) => raizSvg.querySelector<T>(sel)!;
  const capaPila = q<SVGGElement>('[data-capa="pila"]');
  const capaVuelo = q<SVGGElement>('[data-capa="vuelo"]');
  const gPlataforma = q<SVGGElement>('[data-parte="plataforma"]');
  const gBrazo = q<SVGGElement>('[data-parte="brazo"]');
  const resAtras = q<SVGGElement>('[data-parte="resorte-atras"]');
  const resAdelante = q<SVGGElement>('[data-parte="resorte-adelante"]');
  const lectura = raiz.querySelector<HTMLElement>('[data-readout]')!;
  const mensaje = raiz.querySelector<HTMLElement>('.fig-mensaje')!;

  const pila: Plato[] = [];          // pila[0] = fondo, último = tope
  let enDestino: Plato | null = null;
  let plataformaZ = platTope(0);

  function moverPlataforma(z: number) {
    plataformaZ = z;
    const t = k.translateAlong(P, [0, 0, z]);
    gPlataforma.setAttribute('transform', t);
    gBrazo.setAttribute('transform', t);
    const { atras, adelante } = resorte(ASIENTO_Z, z - 6);
    resAtras.innerHTML = L(atras, { tone: 'lo' });
    resAdelante.innerHTML = L(adelante, { tone: 'mid' });
  }

  function ubicar(p: Plato, pos: P3) {
    p.pos = pos;
    p.g.setAttribute('transform', k.translateAlong(P, pos));
  }

  function nuevoPlato(valor: number, pos: P3): Plato {
    const g = document.createElementNS(ns, 'g');
    g.innerHTML = platoSvg();
    const plato: Plato = { g, cuerpo: g.querySelector('.cuerpo')!, texto: g.querySelector('text')!, pos, valor };
    plato.texto.textContent = String(valor);
    ubicar(plato, pos);
    return plato;
  }

  function encender(p: Plato | null) {
    raizSvg.querySelectorAll('.cuerpo > .iso-solid[data-lit]').forEach((s) => s.removeAttribute('data-lit'));
    raizSvg.querySelectorAll('text.valor[data-tone="hi"]').forEach((t) => t.setAttribute('data-tone', 'mid'));
    p?.cuerpo.firstElementChild?.setAttribute('data-lit', '');
    p?.texto.setAttribute('data-tone', 'hi');
  }

  function actualizarLectura() {
    const n = pila.length;
    const d = enDestino ? String(enDestino.valor) : '–';
    lectura.textContent = `${n} de ${CAPACIDAD} · tope ${n ? pila[n - 1].valor : '–'} · d = ${d}`;
  }

  function avisar(texto: string, tipo: 'ok' | 'mal' | '' = '') {
    mensaje.textContent = texto;
    mensaje.dataset.tipo = tipo;
  }

  // Interpola en el tiempo y llama a cada cuadro con el avance ya suavizado.
  function animar(ms: number, cuadro: (t: number) => void, curva = EASE) {
    const total = reducido ? 1 : ms;
    return new Promise<void>((listo) => {
      const inicio = performance.now();
      const paso = (ahora: number) => {
        const t = Math.min(1, (ahora - inicio) / total);
        cuadro(curva(t));
        if (t < 1) requestAnimationFrame(paso); else listo();
      };
      requestAnimationFrame(paso);
    });
  }

  const mezclar = (a: P3, b: P3, t: number): P3 => [a[0] + (b[0] - a[0]) * t, a[1] + (b[1] - a[1]) * t, a[2] + (b[2] - a[2]) * t];

  // Lleva un plato por un camino de puntos, un tramo por vez.
  async function recorrer(p: Plato, puntos: P3[], ms = 460) {
    for (const destino of puntos) {
      const desde = p.pos;
      const largo = Math.hypot(destino[0] - desde[0], destino[1] - desde[1], destino[2] - desde[2]);
      await animar(Math.max(240, ms * Math.min(1.4, largo / 90)), (t) => ubicar(p, mezclar(desde, destino, t)));
    }
  }

  // Mueve la plataforma (y los platos apilados) a la altura que corresponde a n elementos.
  async function asentar(n: number, ms = 620, curva = RESORTE) {
    const desde = plataformaZ;
    const hasta = platTope(n);
    await animar(ms, (t) => {
      const z = desde + (hasta - desde) * t;
      moverPlataforma(z);
      pila.forEach((p, i) => ubicar(p, [0, 0, z + PLATO_H * i]));
    }, curva);
  }

  async function aparecer(p: Plato, ms = 220) {
    await animar(ms, (t) => { p.g.style.opacity = String(t); }, SALIDA);
    p.g.style.removeProperty('opacity');
  }

  async function desvanecer(p: Plato, ms = 260) {
    await animar(ms, (t) => { p.g.style.opacity = String(1 - t); }, SALIDA);
    p.g.remove();
  }

  async function sacudir(ms = 420) {
    const z0 = plataformaZ;
    await animar(ms, (t) => {
      const dz = Math.sin(t * Math.PI * 4) * (1 - t) * 2.4;
      moverPlataforma(z0 + dz);
      pila.forEach((p, i) => ubicar(p, [0, 0, z0 + dz + PLATO_H * i]));
    }, (t) => t);
    moverPlataforma(z0);
  }

  async function dejarEnDestino(p: Plato) {
    const viejo = enDestino;
    enDestino = p;
    if (viejo) await desvanecer(viejo, 200);
    await recorrer(p, [[DESTINO[0], DESTINO[1], VUELO], [DESTINO[0], DESTINO[1], PAD_H]]);
  }

  moverPlataforma(platTope(0));
  actualizarLectura();
  avisar('La pila está vacía: la plataforma está arriba y el resorte estirado.');

  return {
    async poner(valor, ok) {
      const p = nuevoPlato(valor, [ENTRADA[0], ENTRADA[1], PAD_H + 6]);
      p.g.style.opacity = '0';
      capaVuelo.appendChild(p.g);
      encender(p);
      await Promise.all([aparecer(p), recorrer(p, [[ENTRADA[0], ENTRADA[1], PAD_H]], 200)]);
      await recorrer(p, [[ENTRADA[0], ENTRADA[1], VUELO], [0, 0, VUELO], [0, 0, TAPAS + 2]]);
      capaPila.appendChild(p.g);
      if (!ok) {
        await recorrer(p, [[0, 0, ACCESO]], 300);
        avisar(`Pila llena: no entra otro int, ponerEnPila devuelve 0 y ${valor} no se guarda.`, 'mal');
        await sacudir();
        await recorrer(p, [[0, 0, TAPAS + 2]], 300);
        capaVuelo.appendChild(p.g);
        await recorrer(p, [[0, 0, VUELO], [ENTRADA[0], ENTRADA[1], VUELO], [ENTRADA[0], ENTRADA[1], PAD_H]]);
        await desvanecer(p);
        encender(pila[pila.length - 1] ?? null);
        return;
      }
      await recorrer(p, [[0, 0, ACCESO]], 300);
      pila.push(p);
      avisar(`Se copia ${valor} y queda arriba de todo: es el nuevo tope. El resorte baja un lugar.`, 'ok');
      await asentar(pila.length);
      actualizarLectura();
    },

    async sacar(valor) {
      const tope = pila[pila.length - 1];
      if (valor === undefined || !tope) {
        avisar('Pila vacía: sacarDePila devuelve 0 y no toca d.', 'mal');
        await sacudir();
        return;
      }
      pila.pop();
      encender(tope);
      avisar(`Sale el tope (${tope.valor}): se copia en d y se libera su lugar.`, 'ok');
      await recorrer(tope, [[0, 0, TAPAS + 2]], 380);
      capaVuelo.appendChild(tope.g);
      await recorrer(tope, [[0, 0, VUELO]], 240);
      await Promise.all([asentar(pila.length, 700), dejarEnDestino(tope)]);
      encender(pila[pila.length - 1] ?? null);
      actualizarLectura();
    },

    async verTope(valor) {
      const tope = pila[pila.length - 1];
      if (valor === undefined || !tope) {
        avisar('Pila vacía: verTope devuelve 0 y no toca d.', 'mal');
        await sacudir();
        return;
      }
      const copia = nuevoPlato(tope.valor, [...tope.pos] as P3);
      copia.g.style.opacity = '0';
      capaPila.appendChild(copia.g);
      encender(copia);
      avisar(`verTope copia ${tope.valor} en d, pero el plato se queda en la pila.`, 'ok');
      await Promise.all([aparecer(copia, 260), recorrer(copia, [[0, 0, ACCESO + 6]], 260)]);
      await recorrer(copia, [[0, 0, TAPAS + 2]], 300);
      capaVuelo.appendChild(copia.g);
      await recorrer(copia, [[0, 0, VUELO]], 240);
      await dejarEnDestino(copia);
      encender(tope);
      actualizarLectura();
    },

    async vaciar() {
      if (!pila.length) {
        avisar('vaciarPila: no había nada que liberar.', 'ok');
        return;
      }
      avisar('vaciarPila libera todos los elementos, del tope hacia abajo. d no cambia.', 'ok');
      const todos = [...pila].reverse();
      await Promise.all(todos.map(async (p, i) => {
        await animar(i * 90, () => {});
        const desde = p.pos;
        await animar(420, (t) => {
          ubicar(p, [desde[0], desde[1], desde[2] + 26 * t]);
          p.g.style.opacity = String(1 - t);
        }, SALIDA);
        p.g.remove();
      }));
      pila.length = 0;
      await asentar(0, 700);
      encender(null);
      actualizarLectura();
    },

    async consultar(texto, resultado) {
      avisar(texto, resultado ? 'mal' : 'ok');
      const brazo = gBrazo.querySelector('[data-lit]');
      await animar(900, (t) => {
        const on = Math.floor(t * 6) % 2 === 0;
        brazo?.toggleAttribute('data-lit', on);
      }, (t) => t);
      brazo?.setAttribute('data-lit', '');
    },
  };
}
