// La rueda vertical del mouse mueve un contenedor de costado mientras le quede recorrido (tema Póster).
// Mientras gira la rueda se apaga el scroll-snap (si no, cada paso vuelve al afiche anterior) y al soltar
// se vuelve a encender, así queda centrado en el más cercano.
export function ruedaHorizontal(el: HTMLElement) {
  let espera: number | undefined;
  el.addEventListener('wheel', (e) => {
    if (document.documentElement.dataset.tema !== 'poster' || Math.abs(e.deltaX) > Math.abs(e.deltaY)) {
      return;
    }
    const max = el.scrollWidth - el.clientWidth;
    if ((e.deltaY > 0 && el.scrollLeft < max - 1) || (e.deltaY < 0 && el.scrollLeft > 1)) {
      e.preventDefault();
      el.style.scrollSnapType = 'none';
      window.clearTimeout(espera);
      espera = window.setTimeout(() => { el.style.scrollSnapType = ''; }, 180);
      el.scrollLeft = Math.max(0, Math.min(max, el.scrollLeft + e.deltaY));
    }
  }, { passive: false });
}
