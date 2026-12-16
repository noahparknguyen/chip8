// Applies the saved palette before the page is first drawn, so it never
// flashes the default one. The page loads this as a plain script in its
// head, which runs before anything is drawn. Reading localStorage throws
// when the browser blocks storage, and then the default stays.
try {
    const palette = localStorage.getItem("palette");
    if (palette) {
        document.documentElement.dataset.palette = palette;
    }
} catch {}
