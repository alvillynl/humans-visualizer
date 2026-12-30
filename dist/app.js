const WORLD_WIDTH = 4000;
const WORLD_HEIGHT = 4000;

const canvas = document.getElementById('canvas');
const ctx = canvas.getContext('2d', { alpha: false });
const container = document.getElementById('container');
const statsEl = document.getElementById('stats');
const countInput = document.getElementById('countInput');

canvas.width = WORLD_WIDTH;
canvas.height = WORLD_HEIGHT;

let wasmExports = null;
let wasmMemory = null;

let scale = 1, translateX = 0, translateY = 0;
let isDragging = false, startX = 0, startY = 0;

function updateTransform() {
    canvas.style.transform = `translate(${translateX}px, ${translateY}px) scale(${scale})`;
}

container.addEventListener('wheel', (e) => {
    e.preventDefault();
    const factor = e.deltaY > 0 ? 0.9 : 1.1;
    const newScale = Math.max(0.05, Math.min(80, scale * factor));

    const rect = container.getBoundingClientRect();
    const mx = e.clientX - rect.left;
    const my = e.clientY - rect.top;

    translateX = mx - (mx - translateX) * (newScale / scale);
    translateY = my - (my - translateY) * (newScale / scale);
    scale = newScale;
    updateTransform();
}, { passive: false });

container.addEventListener('mousedown', (e) => {
    isDragging = true;
    startX = e.clientX - translateX;
    startY = e.clientY - translateY;
});
window.addEventListener('mousemove', (e) => {
    if (!isDragging) return;
    translateX = e.clientX - startX;
    translateY = e.clientY - startY;
    updateTransform();
});
window.addEventListener('mouseup', () => isDragging = false);

function calculatePersonSize(count) {
    const grid_n = Math.ceil(Math.sqrt(count));
    let size = Math.floor((Math.min(WORLD_WIDTH, WORLD_HEIGHT) * 0.85) / (grid_n * 1.4));
    return Math.max(2, Math.min(size, 1500));
}

function centerView() {
    scale = Math.min(window.innerWidth / WORLD_WIDTH, window.innerHeight / WORLD_HEIGHT) * 0.95;
    translateX = (window.innerWidth - WORLD_WIDTH * scale) / 2;
    translateY = (window.innerHeight - WORLD_HEIGHT * scale) / 2;
    updateTransform();
}

function render(count) {
    const t0 = performance.now();
    const personSize = calculatePersonSize(count);

    wasmExports.generate_people(WORLD_WIDTH, WORLD_HEIGHT, count, (Date.now() >>> 0) || 1, personSize);

    const ptr = wasmExports.get_buffer();
    const buf = new Uint8ClampedArray(wasmMemory.buffer, ptr, WORLD_WIDTH * WORLD_HEIGHT * 4);
    ctx.putImageData(new ImageData(buf, WORLD_WIDTH, WORLD_HEIGHT), 0, 0);

    const dt = (performance.now() - t0).toFixed(1);
    statsEl.textContent = `${count.toLocaleString('ru-RU')} people · ${personSize}px · ${dt} ms`;
}

(async () => {
    try {
        const module = await WebAssembly.instantiateStreaming(fetch('humans.wasm'));
        wasmExports = module.instance.exports;
        wasmMemory = module.instance.exports.memory;
        wasmExports.init_buffer(WORLD_WIDTH, WORLD_HEIGHT);

        centerView();
        render(parseInt(countInput.value) || 1);
    } catch (err) {
        console.error('Wasm load failed:', err);
        statsEl.textContent = 'Ошибка загрузки Wasm';
    }
})();

document.getElementById('generateBtn').addEventListener('click', () => {
    render(parseInt(countInput.value) || 1);
});
countInput.addEventListener('keypress', (e) => {
    if (e.key === 'Enter') document.getElementById('generateBtn').click();
});
window.addEventListener('resize', centerView);
