// Arma URLs respetando el "base" del sitio (GitHub Pages sirve desde /<repo>/).
export function url(ruta: string): string {
  const base = import.meta.env.BASE_URL.replace(/\/$/, '');
  const limpia = ruta.startsWith('/') ? ruta : `/${ruta}`;
  return `${base}${limpia}`;
}
