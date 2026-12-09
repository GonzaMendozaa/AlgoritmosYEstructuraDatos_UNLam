// Desplazamiento horizontal suave para el tema Póster: la rueda vertical y el arrastre con el mouse mueven
// un objetivo, y el contenedor lo sigue con inercia (interpolación por cuadro). Al soltar, si se pasa `iman`,
// el contenedor se acomoda despacio en el elemento más cercano al centro.
// Con `ciclo` (ancho de una vuelta del contenido, que va repetido tres veces) el recorrido es infinito: al pasar
// de una punta, el contenedor salta en silencio una vuelta entera y el movimiento sigue sin corte.
interface Opciones { iman?: () => number | null; ciclo?: () => number }

export function ruedaHorizontal(el: HTMLElement, opciones: Opciones = {}) {
  let objetivo = el.scrollLeft;
  let actual = el.scrollLeft;
  let animando = false;
  let quieto: number | undefined;
  const esPoster = () => document.documentElement.dataset.tema === 'poster';
  const max = () => el.scrollWidth - el.clientWidth;
  const limitar = (x: number) => (opciones.ciclo ? x : Math.max(0, Math.min(max(), x)));
  // Mantiene el desplazamiento dentro de la vuelta del medio; corre también el objetivo para no perder inercia.
  function envolver() {
    const c = opciones.ciclo?.() ?? 0;
    if (c <= 0) {
      return;
    }
    let corrimiento = 0;
    if (el.scrollLeft < c * 0.5) {
      corrimiento = c;
    } else if (el.scrollLeft > c * 1.5) {
      corrimiento = -c;
    }
    if (corrimiento !== 0) {
      el.scrollLeft += corrimiento;
      actual += corrimiento;
      objetivo += corrimiento;
    }
  }
  if (opciones.ciclo) {
    el.addEventListener('scroll', envolver, { passive: true });
  }

  function cuadro() {
    actual += (objetivo - actual) * 0.085;
    if (Math.abs(objetivo - actual) < 0.4) {
      actual = objetivo;
      animando = false;
    }
    el.scrollLeft = actual;
    envolver();
    if (animando) {
      requestAnimationFrame(cuadro);
    }
  }
  function mover(a: number) {
    objetivo = limitar(a);
    if (!animando) {
      animando = true;
      actual = el.scrollLeft;
      requestAnimationFrame(cuadro);
    }
  }
  function programarIman() {
    window.clearTimeout(quieto);
    if (!opciones.iman) {
      return;
    }
    quieto = window.setTimeout(() => {
      const destino = opciones.iman!();
      if (destino !== null) {
        mover(destino);
      }
    }, 260);
  }

  el.addEventListener('wheel', (e) => {
    if (!esPoster()) {
      return;
    }
    const delta = Math.abs(e.deltaX) > Math.abs(e.deltaY) ? e.deltaX : e.deltaY;
    const base = animando ? objetivo : el.scrollLeft;
    if (opciones.ciclo || (delta > 0 && base < max() - 1) || (delta < 0 && base > 1)) {
      e.preventDefault();
      mover(base + delta * (e.deltaMode === 1 ? 28 : 0.95));
      programarIman();
    }
  }, { passive: false });

  // Arrastre con el mouse (en pantallas táctiles el desplazamiento nativo ya es fluido).
  let arrastrando = false;
  let movio = false;
  let x0 = 0;
  let ultimaX = 0;
  let ultimaT = 0;
  let vel = 0;
  el.addEventListener('pointerdown', (e) => {
    if (e.pointerType !== 'mouse' || e.button !== 0 || !esPoster()) {
      return;
    }
    arrastrando = true;
    movio = false;
    x0 = ultimaX = e.clientX;
    ultimaT = performance.now();
    vel = 0;
    animando = false;
  });
  window.addEventListener('pointermove', (e) => {
    if (!arrastrando) {
      return;
    }
    const dx = e.clientX - x0;
    if (Math.abs(dx) > 5) {
      movio = true;
      el.classList.add('arrastrando');
    }
    if (movio) {
      const t = performance.now();
      const paso = ultimaX - e.clientX;
      vel = vel * 0.6 + (paso / Math.max(1, t - ultimaT)) * 0.4;
      ultimaX = e.clientX;
      ultimaT = t;
      el.scrollLeft = limitar(el.scrollLeft + paso);
      objetivo = actual = el.scrollLeft;
      envolver();
    }
  });
  window.addEventListener('pointerup', () => {
    if (!arrastrando) {
      return;
    }
    arrastrando = false;
    el.classList.remove('arrastrando');
    if (movio) {
      mover(el.scrollLeft + vel * 320);
      programarIman();
    }
  });
  // Si fue un arrastre, el clic que viene después no abre el enlace.
  el.addEventListener('click', (e) => {
    if (movio) {
      e.preventDefault();
      e.stopPropagation();
      movio = false;
    }
  }, true);
  el.addEventListener('dragstart', (e) => e.preventDefault());

  return { ir: (x: number) => mover(x), objetivo: () => (animando ? objetivo : el.scrollLeft) };
}
