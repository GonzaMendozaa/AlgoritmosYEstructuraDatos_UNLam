// Vista conceptual animada de la pila: qué hace cada primitiva, sin detalles de memoria.
// Los datos entran desde la variable "valor", se apilan arriba y salen del tope hacia la
// variable de destino. Usa la Web Animations API (solo transform y opacity).

const EASE_MOVER = 'cubic-bezier(0.77, 0, 0.175, 1)';   // movimiento en pantalla
const EASE_SALIDA = 'cubic-bezier(0.23, 1, 0.32, 1)';   // entradas/salidas
const DURACION = 560;

export interface VistaConceptual {
  poner(valor: number, ok: boolean): Promise<void>;
  sacar(valor: number | undefined): Promise<void>;
  verTope(valor: number | undefined): Promise<void>;
  vaciar(): Promise<void>;
  consultar(texto: string, resultado: boolean): Promise<void>;
}

export function crearVistaConceptual(raiz: HTMLElement, reducido: boolean): VistaConceptual {
  raiz.innerHTML = `
    <div class="vc-origen"><span class="vc-rotulo">valor a poner</span><div class="vc-caja vc-entrada">–</div></div>
    <div class="vc-pila-envoltura">
      <span class="vc-tope-rotulo">tope ↓</span>
      <div class="vc-pila" aria-label="Contenido de la pila"></div>
      <div class="vc-base"></div>
      <span class="vc-mensaje" aria-live="polite"></span>
    </div>
    <div class="vc-destino"><span class="vc-rotulo">variable destino (d)</span><div class="vc-caja vc-salida">–</div></div>`;
  const pila = raiz.querySelector<HTMLElement>('.vc-pila')!;
  const entrada = raiz.querySelector<HTMLElement>('.vc-entrada')!;
  const salida = raiz.querySelector<HTMLElement>('.vc-salida')!;
  const mensaje = raiz.querySelector<HTMLElement>('.vc-mensaje')!;
  const dur = (ms: number) => (reducido ? 1 : ms);

  const tope = () => pila.firstElementChild as HTMLElement | null;   // el tope es el primero (arriba)

  function avisar(texto: string, tipo: 'ok' | 'mal' | '' = '') {
    mensaje.textContent = texto;
    mensaje.className = `vc-mensaje ${tipo}`;
    mensaje.animate([{ opacity: 0 }, { opacity: 1 }], { duration: dur(180), easing: 'ease-out' });
  }

  function delta(desde: DOMRect, hasta: DOMRect) {
    return { x: desde.left - hasta.left, y: desde.top - hasta.top };
  }

  function sacudir(el: HTMLElement) {
    if (reducido) return el.animate([{ opacity: 0.4 }, { opacity: 1 }], { duration: 300 }).finished;
    return el.animate(
      [{ transform: 'translateX(0)' }, { transform: 'translateX(-6px)' }, { transform: 'translateX(6px)' },
        { transform: 'translateX(-3px)' }, { transform: 'translateX(0)' }],
      { duration: 320, easing: 'ease-out' }).finished;
  }

  function resaltar(el: HTMLElement) {
    el.animate([{ outlineColor: 'rgba(34,34,34,0)' }, { outlineColor: 'rgba(34,34,34,1)' }, { outlineColor: 'rgba(34,34,34,0)' }],
      { duration: dur(900), easing: 'ease-out' });
  }

  // Mueve una copia visual de "el" hasta "destino" (las dos cajas quedan donde están).
  async function volarCopia(el: HTMLElement, destino: HTMLElement, quitarOriginal: boolean) {
    const r1 = el.getBoundingClientRect();
    const r2 = destino.getBoundingClientRect();
    const copia = el.cloneNode(true) as HTMLElement;
    copia.classList.add('vc-volando');
    Object.assign(copia.style, { left: `${r1.left}px`, top: `${r1.top}px`, width: `${r1.width}px`, height: `${r1.height}px` });
    document.body.append(copia);
    if (quitarOriginal) el.style.visibility = 'hidden';
    const dx = r2.left + r2.width / 2 - (r1.left + r1.width / 2);
    const dy = r2.top + r2.height / 2 - (r1.top + r1.height / 2);
    await copia.animate(
      [{ transform: 'translate(0, 0)' }, { transform: `translate(${dx * 0.35}px, ${dy * 0.35 - 30}px)`, offset: 0.4 },
        { transform: `translate(${dx}px, ${dy}px)` }],
      { duration: dur(DURACION), easing: EASE_MOVER, fill: 'forwards' }).finished;
    copia.remove();
  }

  async function quitarDePila(el: HTMLElement) {
    const restantes = [...pila.children].filter((x) => x !== el) as HTMLElement[];
    const antes = restantes.map((x) => x.getBoundingClientRect());
    el.remove();
    // FLIP: los que quedan se reacomodan suavemente.
    restantes.forEach((x, i) => {
      const d = delta(antes[i], x.getBoundingClientRect());
      if (d.y) x.animate([{ transform: `translateY(${d.y}px)` }, { transform: 'translateY(0)' }], { duration: dur(260), easing: EASE_SALIDA });
    });
  }

  return {
    async poner(valor, ok) {
      entrada.textContent = String(valor);
      if (!ok) {
        avisar('No hay lugar: ponerEnPila devuelve 0 y la pila no cambia.', 'mal');
        await sacudir(pila);
        return;
      }
      const plato = document.createElement('div');
      plato.className = 'vc-plato';
      plato.textContent = String(valor);
      const r0 = entrada.getBoundingClientRect();
      const antes = [...pila.children].map((x) => (x as HTMLElement).getBoundingClientRect());
      pila.prepend(plato);
      [...pila.children].slice(1).forEach((x, i) => {
        const d = delta(antes[i], (x as HTMLElement).getBoundingClientRect());
        if (d.y) (x as HTMLElement).animate([{ transform: `translateY(${d.y}px)` }, { transform: 'translateY(0)' }], { duration: dur(300), easing: EASE_SALIDA });
      });
      const d = delta(r0, plato.getBoundingClientRect());
      avisar(`Se copia ${valor} y queda en el tope.`, 'ok');
      await plato.animate(
        reducido
          ? [{ opacity: 0 }, { opacity: 1 }]
          : [{ transform: `translate(${d.x}px, ${d.y}px) scale(0.96)`, opacity: 0.6 },
            { transform: `translate(${d.x * 0.5}px, ${Math.min(d.y, 0) - 40}px)`, opacity: 1, offset: 0.55 },
            { transform: 'translate(0, 0) scale(1)', opacity: 1 }],
        { duration: dur(DURACION), easing: EASE_MOVER }).finished;
      resaltar(plato);
    },

    async sacar(valor) {
      const t = tope();
      if (!t || valor === undefined) {
        avisar('Pila vacía: sacarDePila devuelve 0 y no toca d.', 'mal');
        await sacudir(raiz.querySelector('.vc-base')!);
        return;
      }
      avisar(`Sale el tope (${valor}): se copia en d y se elimina de la pila.`, 'ok');
      await volarCopia(t, salida, true);
      salida.textContent = String(valor);
      resaltar(salida);
      await quitarDePila(t);
    },

    async verTope(valor) {
      const t = tope();
      if (!t || valor === undefined) {
        avisar('Pila vacía: verTope devuelve 0.', 'mal');
        await sacudir(raiz.querySelector('.vc-base')!);
        return;
      }
      avisar(`Se copia el tope (${valor}) en d. La pila no cambia.`, 'ok');
      resaltar(t);
      await volarCopia(t, salida, false);
      salida.textContent = String(valor);
      resaltar(salida);
    },

    async vaciar() {
      const todos = [...pila.children] as HTMLElement[];
      if (!todos.length) { avisar('Ya estaba vacía.'); return; }
      avisar('Se eliminan todos los elementos, del tope hacia abajo.', 'ok');
      await Promise.all(todos.map((el, i) => el.animate(
        reducido ? [{ opacity: 1 }, { opacity: 0 }] : [{ transform: 'translateX(0)', opacity: 1 }, { transform: 'translateX(48px)', opacity: 0 }],
        { duration: dur(260), delay: reducido ? 0 : i * 70, easing: EASE_SALIDA, fill: 'forwards' }).finished));
      pila.innerHTML = '';
    },

    async consultar(texto, resultado) {
      avisar(texto, resultado ? 'ok' : '');
      const objetivo = (tope() ?? raiz.querySelector('.vc-base')) as HTMLElement;
      resaltar(objetivo);
    },
  };
}
