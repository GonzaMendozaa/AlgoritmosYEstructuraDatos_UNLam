import { defineCollection } from 'astro:content';
import { glob } from 'astro/loaders';
import { z } from 'astro/zod';

const unidades = defineCollection({
  loader: glob({ pattern: '**/*.{md,mdx}', base: './src/content/unidades' }),
  schema: z.object({
    numero: z.number(),          // 0 = repaso
    titulo: z.string(),
    corto: z.string(),           // nombre corto para chips
    semanas: z.string(),
    resumen: z.string(),
    secciones: z.array(z.object({ id: z.string(), titulo: z.string() })),
    borrador: z.boolean().default(false),
  }),
});

const ejercicios = defineCollection({
  loader: glob({ pattern: '**/*.md', base: './src/content/ejercicios' }),
  schema: z.object({
    numero: z.string(),          // "2.7"
    unidad: z.number(),          // 0 = repaso
    titulo: z.string(),
    resumen: z.string(),
    dificultad: z.union([z.literal(1), z.literal(2), z.literal(3)]),
    solucion: z.string().optional(),   // carpeta en /soluciones
    pistas: z.array(z.string()).default([]),
    explicacion: z.string().optional(),
    prueba: z.object({ entrada: z.string(), salida: z.string() }).optional(),
  }),
});

const examenes = defineCollection({
  loader: glob({ pattern: '**/*.md', base: './src/content/examenes' }),
  schema: z.object({
    titulo: z.string(),
    fecha: z.string().optional(),
    duracionMin: z.number().default(240),
    solucion: z.string().optional(),
  }),
});

const temas = defineCollection({
  loader: glob({ pattern: '**/*.{md,mdx}', base: './src/content/temas' }),
  schema: z.object({
    orden: z.number(),
    titulo: z.string(),
    corto: z.string(),
    resumen: z.string(),
    fuente: z.string(),          // apunte de la cátedra en el que se basa
    unidades: z.array(z.string()).default([]),   // ids de unidades donde se usa
    secciones: z.array(z.object({ id: z.string(), titulo: z.string() })),
  }),
});

export const collections = { unidades, ejercicios, examenes, temas };
