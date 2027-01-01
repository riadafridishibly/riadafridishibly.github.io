// Service worker for /learn/. It caches the compiler, and adds the COOP/COEP
// headers that SharedArrayBuffer needs (the C runtime uses it for stdin, stdout
// and raylib input) to every same-origin response under /learn/.
//
// On riad.run, Cloudflare already sends those headers for /learn/, and
// hugo.toml sets them for `hugo server`, so pages are isolated from the first
// load. Adding them here covers hosting without either, such as GitHub Pages on
// its own, where they take effect from the next page load and
// assets/learn/runtime.js reloads the page once when needed.
//
// The cache holds the compiler (/c-toolchain/clang-<version>/, about 23 MB), so
// it's downloaded once. Only the newest version is kept.

const CACHE = 'c-toolchain';
const TOOLCHAIN = /\/c-toolchain\/(clang-[^/]+)\//;

self.addEventListener('install', () => self.skipWaiting());
self.addEventListener('activate', (e) => e.waitUntil(self.clients.claim()));

function isolate(response) {
  if (!response || response.status === 0 || response.type === 'opaque' || response.type === 'opaqueredirect') return response;
  const headers = new Headers(response.headers);
  headers.set('Cross-Origin-Embedder-Policy', 'require-corp');
  headers.set('Cross-Origin-Opener-Policy', 'same-origin');
  headers.set('Cross-Origin-Resource-Policy', 'same-origin');
  // 101, 103, 204, 205 and 304 responses can't have a body (WebKit passes 304s through).
  const body = [101, 103, 204, 205, 304].includes(response.status) ? null : response.body;
  return new Response(body, { status: response.status, statusText: response.statusText, headers });
}

async function fromToolchainCache(request, version) {
  const cache = await caches.open(CACHE);
  let res = await cache.match(request);
  if (!res) {
    res = await fetch(request);
    if (res.ok) {
      await cache.put(request, res.clone());
      for (const old of await cache.keys()) {
        const m = TOOLCHAIN.exec(new URL(old.url).pathname);
        if (m && m[1] !== version) await cache.delete(old);
      }
    }
  }
  return res;
}

self.addEventListener('fetch', (e) => {
  const url = new URL(e.request.url);
  if (url.origin !== self.location.origin || e.request.method !== 'GET') return;
  if (e.request.cache === 'only-if-cached' && e.request.mode !== 'same-origin') return;

  const m = TOOLCHAIN.exec(url.pathname);
  if (m) {
    e.respondWith(fromToolchainCache(e.request, m[1]).then(isolate));
    return;
  }
  e.respondWith(fetch(e.request).then(isolate));
});
