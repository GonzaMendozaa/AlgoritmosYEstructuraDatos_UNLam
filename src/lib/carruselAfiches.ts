// Carrusel infinito de afiches (tema Póster), movido solo con transformaciones: nada de scroll nativo, así el
// navegador compone cada cuadro en la GPU sin recalcular la página. Cada afiche se ubica con translate3d según
// su distancia (módulo la vuelta completa) a la posición actual; la rueda, el arrastre (mouse o dedo) y las
// flechas mueven un objetivo, y la posición lo sigue con un amortiguado independiente de los fps.
interface Opciones {
  reducido: boolean;
  activo: () => boolean;
  inicial?: number;
  alCentro?: (i: number) => void;
}

export function carruselAfiches(pista: HTMLElement, items: HTMLElement[], op: Opciones) {
  const n = items.length;
  let W = 1;
  let L = 1;
  let pos = 0;
  let objetivo = 0;
  let ultimo = 0;
  let ola = 0;
  let corriendo = false;
  let tAnterior = 0;
  let centro = -1;
  let iman: number | undefined;
  const fuera = items.map(() => false);
  const mod = (a: number, m: number) => ((a % m) + m) % m;

  function medir() {
    const ancho = items[0].offsetWidth;
    const viejo = W;
    W = ancho + Math.max(16, Math.min(38, window.innerWidth * 0.022));
    L = W * n;
    pos = (pos / viejo) * W;
    objetivo = (objetivo / viejo) * W;
    ultimo = pos;
  }

  function pintar() {
    const borde = window.innerWidth / 2 + W;
    const giro = (-ola * 0.35).toFixed(2);
    const piel = (-ola * 0.06).toFixed(2);
    for (let i = 0; i < n; i++) {
      let x = mod(i * W - pos, L);
      if (x > L / 2) {
        x -= L;
      }
      const afuera = Math.abs(x) > borde;
      if (afuera !== fuera[i]) {
        fuera[i] = afuera;
        items[i].classList.toggle('fuera', afuera);
      }
      if (!afuera) {
        items[i].style.transform = `translate3d(${x.toFixed(2)}px,0,0) perspective(1600px) rotateY(${giro}deg) skewY(${piel}deg)`;
      }
    }
    const c = mod(Math.round(pos / W), n);
    if (c !== centro) {
      centro = c;
      items.forEach((it, i) => it.classList.toggle('centro', i === c));
      op.alCentro?.(c);
    }
  }

  function cuadro(t: number) {
    const dt = Math.min(64, tAnterior ? t - tAnterior : 16.7);
    tAnterior = t;
    if (!arrastrando) {
      const k = op.reducido ? 1 : 1 - Math.pow(1 - 0.11, dt / 16.7);
      pos += (objetivo - pos) * k;
    }
    const v = ((pos - ultimo) * 16.7) / dt;
    ultimo = pos;
    ola += (Math.max(-40, Math.min(40, op.reducido ? 0 : v)) - ola) * 0.14;
    pintar();
    if (arrastrando || Math.abs(objetivo - pos) > 0.05 || Math.abs(ola) > 0.01) {
      requestAnimationFrame(cuadro);
    } else {
      pos = objetivo;
      ola = 0;
      pintar();
      corriendo = false;
      tAnterior = 0;
    }
  }
  function despertar() {
    if (!corriendo) {
      corriendo = true;
      requestAnimationFrame(cuadro);
    }
  }
  const acomodar = (x: number) => Math.round(x / W) * W;
  function ir(x: number) {
    objetivo = x;
    despertar();
  }
  function programarIman() {
    window.clearTimeout(iman);
    iman = window.setTimeout(() => ir(acomodar(objetivo)), 200);
  }

  // Rueda: vertical u horizontal, siempre mueve el carrusel mientras el puntero está encima.
  pista.addEventListener('wheel', (e) => {
    if (!op.activo()) {
      return;
    }
    e.preventDefault();
    const d = Math.abs(e.deltaX) > Math.abs(e.deltaY) ? e.deltaX : e.deltaY;
    ir(objetivo + d * (e.deltaMode === 1 ? 28 : 0.95));
    programarIman();
  }, { passive: false });

  // Arrastre con mouse o dedo (el gesto vertical en el celular sigue desplazando la página: touch-action pan-y).
  let apretado = false;
  let arrastrando = false;
  let movio = false;
  let x0 = 0;
  let pos0 = 0;
  let ultimaX = 0;
  let ultimaT = 0;
  let vel = 0;
  pista.addEventListener('pointerdown', (e) => {
    if (!op.activo() || (e.pointerType === 'mouse' && e.button !== 0)) {
      return;
    }
    apretado = true;
    movio = false;
    x0 = ultimaX = e.clientX;
    pos0 = pos;
    ultimaT = performance.now();
    vel = 0;
  });
  pista.addEventListener('pointermove', (e) => {
    if (!apretado) {
      return;
    }
    const dx = e.clientX - x0;
    if (!arrastrando && Math.abs(dx) > 6) {
      arrastrando = true;
      movio = true;
      pista.setPointerCapture(e.pointerId);
      pista.classList.add('arrastrando');
      window.clearTimeout(iman);
      despertar();
    }
    if (arrastrando) {
      const t = performance.now();
      vel = vel * 0.5 + ((ultimaX - e.clientX) / Math.max(1, t - ultimaT)) * 0.5;
      ultimaX = e.clientX;
      ultimaT = t;
      pos = pos0 - dx;
      objetivo = pos;
    }
  });
  const soltar = () => {
    apretado = false;
    if (!arrastrando) {
      return;
    }
    arrastrando = false;
    pista.classList.remove('arrastrando');
    ir(acomodar(pos + vel * 260));
  };
  pista.addEventListener('pointerup', soltar);
  pista.addEventListener('pointercancel', soltar);
  pista.addEventListener('click', (e) => {
    if (movio) {
      e.preventDefault();
      e.stopPropagation();
      movio = false;
    }
  }, true);
  pista.addEventListener('dragstart', (e) => e.preventDefault());

  function iniciar() {
    medir();
    pos = objetivo = ultimo = (op.inicial ?? 0) * W;
    pintar();
  }
  window.addEventListener('resize', () => {
    medir();
    pos = objetivo = acomodar(objetivo);
    pintar();
  });
  iniciar();

  return {
    // Avanza o retrocede de a un afiche desde donde va a quedar el carrusel.
    paso: (dir: number) => ir(acomodar(objetivo) + dir * W),
    reiniciar: iniciar,
    centro: () => centro,
  };
}
