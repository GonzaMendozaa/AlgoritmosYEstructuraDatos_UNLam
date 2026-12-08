// @ts-check
import { defineConfig } from 'astro/config';
import mdx from '@astrojs/mdx';

export default defineConfig({
  site: 'https://gonzamendozaa.github.io',
  base: '/AlgoritmosYEstructuraDatos_UNLam',
  trailingSlash: 'always',
  integrations: [mdx()],
});
