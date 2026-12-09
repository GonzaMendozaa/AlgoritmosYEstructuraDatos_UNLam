// Franja horizontal de la página de unidad (tema Póster), movida con translate3d en lugar de scroll nativo para
// que vaya a 60 fps. La rueda la recorre hasta la punta y, al llegar, deja seguir el desplazamiento de la página.
export function franjaHorizontal(ventana: HTMLElement, tren: HTMLElement, activo: () => boolean) {
  const reducido = window.matchMedia('(prefers-reduced-motion: reduce)').matches;
  let pos = 0;
  let objetivo = 0;
  let max = 0;
  let corriendo = false;
  let tAnterior = 0;
  const limitar = (x: number) => Math.max(0, Math.min(max, x));
  const medir = () => {
    max = Math.max(0, tren.scrollWidth - ventana.clientWidth);
    objetivo = limitar(objetivo);
    pos = limitar(pos);
    pintar();
  };
  const pintar = () => { tren.style.transform = `translate3d(${(-pos).toFixed(2)}px,0,0)`; };
  function cuadro(t: number) {
    const dt = Math.min(64, tAnterior ? t - tAnterior : 16.7);
    tAnterior = t;
    if (!arrastrando) {
      pos += (objetivo - pos) * (reducido ? 1 : 1 - Math.pow(1 - 0.1, dt / 16.7));
    }
    pintar();
    if (arrastrando || Math.abs(objetivo - pos) > 0.05) {
      requestAnimationFrame(cuadro);
    } else {
      pos = objetivo;
      pintar();
      corriendo = false;
      tAnterior = 0;
    }
  }
  const despertar = () => { if (!corriendo) { corriendo = true; requestAnimationFrame(cuadro); } };
  const ir = (x: number) => { objetivo = limitar(x); despertar(); };

  ventana.addEventListener('wheel', (e) => {
    if (!activo()) return;
    const vertical = Math.abs(e.deltaY) >= Math.abs(e.deltaX);
    // Si debajo del puntero hay algo que se recorre por dentro (un visualizador, un código largo), la rueda es suya.
    if (vertical) {
      for (let n = e.target as HTMLElement | null; n && n !== ventana; n = n.parentElement) {
        if (n.scrollHeight > n.clientHeight + 1) {
          const oy = getComputedStyle(n).overflowY;
          if ((oy === 'auto' || oy === 'scroll') && ((e.deltaY > 0 && n.scrollTop + n.clientHeight < n.scrollHeight - 1) || (e.deltaY < 0 && n.scrollTop > 0))) return;
        }
      }
    }
    const d = vertical ? e.deltaY : e.deltaX;
    if ((d > 0 && objetivo < max - 0.5) || (d < 0 && objetivo > 0.5)) {
      e.preventDefault();
      ir(objetivo + d * (e.deltaMode === 1 ? 28 : 1));
    }
  }, { passive: false });

  let apretado = false;
  let arrastrando = false;
  let movio = false;
  let x0 = 0;
  let pos0 = 0;
  let ultimaX = 0;
  let ultimaT = 0;
  let vel = 0;
  ventana.addEventListener('pointerdown', (e) => {
    if (!activo() || (e.pointerType === 'mouse' && e.button !== 0)) return;
    apretado = true;
    movio = false;
    x0 = ultimaX = e.clientX;
    pos0 = pos;
    ultimaT = performance.now();
    vel = 0;
  });
  ventana.addEventListener('pointermove', (e) => {
    if (!apretado) return;
    const dx = e.clientX - x0;
    if (!arrastrando && Math.abs(dx) > 6) {
      arrastrando = movio = true;
      ventana.setPointerCapture(e.pointerId);
      ventana.classList.add('arrastrando');
      despertar();
    }
    if (arrastrando) {
      const t = performance.now();
      vel = vel * 0.5 + ((ultimaX - e.clientX) / Math.max(1, t - ultimaT)) * 0.5;
      ultimaX = e.clientX;
      ultimaT = t;
      pos = objetivo = limitar(pos0 - dx);
    }
  });
  const soltar = () => {
    apretado = false;
    if (!arrastrando) return;
    arrastrando = false;
    ventana.classList.remove('arrastrando');
    ir(pos + vel * 300);
  };
  ventana.addEventListener('pointerup', soltar);
  ventana.addEventListener('pointercancel', soltar);
  ventana.addEventListener('click', (e) => {
    if (movio) { e.preventDefault(); e.stopPropagation(); movio = false; }
  }, true);
  ventana.addEventListener('dragstart', (e) => e.preventDefault());
  window.addEventListener('resize', medir);
  medir();
  return {
    ir,
    medir,
    // Lleva la franja hasta un elemento (su borde izquierdo queda a un margen del borde de la pantalla).
    irA: (el: HTMLElement) => ir(pos + el.getBoundingClientRect().left - ventana.getBoundingClientRect().left - 48),
  };
}
