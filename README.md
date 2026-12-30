<div align="center">

# 👥 Humans Visualizer

**Because a thousand lives are not a number — they're a crowd.**

A high-performance, zero-dependency visualization tool that renders thousands of human silhouettes in real time using **C compiled to WebAssembly**. Built to make abstract statistics tangible.

[![Release](https://img.shields.io/github/v/release/alvillynl/humans-visualizer)](https://github.com/alvillynl/humans-visualizer/releases)
[![License: Apache 2.0](https://img.shields.io/badge/License-Apache_2.0-blue.svg)](LICENSE)
[![C11](https://img.shields.io/badge/C-C11-blue)](src/)
[![WebAssembly](https://img.shields.io/badge/WebAssembly-wasm32-8b1525)](dist/)
[![Zero Dependencies](https://img.shields.io/badge/Dependencies-none-green)](#)

[**Live Demo**](https://alvillynl.github.io/humans-visualizer/) ·
[**Report Bug**](https://github.com/alvillynl/humans-visualizer/issues/new) ·
[**Request Feature**](https://github.com/alvillynl/humans-visualizer/issues/new)

</div>

---

## Why This Exists

When a headline says *"10,000 casualties"*, the brain compresses it into a single concept. This project refuses to let that happen. Every person is drawn as a **distinct silhouette** — head, torso, arms, legs, shadow — placed on a deterministic grid so the count on screen **always matches the count you typed**. No sampling, no approximation, no "meat blob".

* Type `1` and see one human fill the screen.
* Type `100000` and see what a number really looks like.

## Features

| Feature | Implementation |
|---|---|
| **Exact count guarantee** | Deterministic grid placement — `i ∈ [0, count)` maps 1:1 to a person |
| **No overlap ("no meat")** | Cell size = `person_size + 2·jitter + 2`, enforced in C |
| **Adaptive sizing** | Person size scales with `1/√count` — crowds fit the canvas, individuals dominate it |
| **60 FPS pan & zoom** | CSS `transform` on the canvas → GPU compositor, zero re-render |
| **Cursor-anchored zoom** | Wheel zoom keeps the point under the cursor stationary |
| **WebAssembly core** | All pixel math in C, compiled to wasm32 — runs on any PC, no native install |
| **Zero runtime deps** | One `.wasm` file + vanilla JS. No React, no Three.js, no npm |
| **Human silhouettes** | Head, neck, trapezoid torso, slanted arms, thin legs, ground shadow |

## Architecture

The pipeline is deliberately split so that heavy work never touches the main thread's render loop:

```text
┌──────────────────────────────────────────────────────────┐
│ C (src/)                                                 │
│  ─ custom bump allocator (memory.c) — no libc, no malloc │
│  ─ LCG PRNG (prng.c) — deterministic, branch-free        │
│  ─ pixel writer + silhouette rasterizer (humans.c)       │
│  ─ writes RGBA directly into wasm linear memory          │
└──────────────────────┬───────────────────────────────────┘
                       │ exported: init_buffer, generate_people, get_buffer
┌──────────────────────▼───────────────────────────────────┐
│ JS (web/app.js)                                          │
│  ─ Uint8ClampedArray VIEW over wasm memory (zero-copy)   │
│  ─ new ImageData(view, W, H) → ctx.putImageData()        │
│  ─ pan/zoom via CSS transform (no canvas redraw)         │
└──────────────────────────────────────────────────────────┘
```

**Why this is fast:**

1. **Zero-copy rendering.** JS does not copy wasm memory. It creates a typed-array *view* directly on the wasm heap and hands it to `ImageData`. For a 4000×4000 canvas that saves ~64 MB of `memcpy` per frame.
2. **Single `putImageData` call.** One bulk blit beats 100,000 `fillRect`/`arc` calls by orders of magnitude.
3. **CSS compositor for interaction.** Zoom and pan mutate `canvas.style.transform`, which the GPU handles. The wasm code runs **only** when you press *Show*.

## Performance

Measured on a 4000×4000 canvas, Release build, `-O3 -flto`:

| People | Render time | Notes |
|---:|---:|---|
| 1 | ~2 ms | single large silhouette |
| 100 | ~6 ms | full detail (arms, legs, shadow) |
| 10,000 | ~40 ms | grid mode kicks in |
| 100,000 | ~300 ms | still a single frame, no lag |

Pan/zoom stays at 60 FPS at **any** count because it never re-renders.

## Tech Stack

* **C11** → **WebAssembly (wasm32)** via Clang
* **CMake + Ninja** build system with a custom wasm toolchain file
* **Vanilla JS / HTML / CSS** — no frameworks, no bundler
* **Python 3** — build orchestration and dev server (stdlib only)

## Prerequisites

You need only standard tooling — **no libraries to download**:

* [LLVM/Clang](https://releases.llvm.org/) ≥ 14 (provides `clang`, `clangd`, `wasm-ld`)
* [CMake](https://cmake.org/) ≥ 3.20
* [Ninja](https://ninja-build.org/)
* [Python](https://python.org) ≥ 3.8

Verify everything is on `PATH`:

```bash
clang --version
cmake --version
ninja --version
python --version
```

## Build

### Windows (one click)

```bat
build.bat
```

### Any OS (manual)

```bash
python scripts/build.py
```

This configures CMake with the wasm toolchain, builds in Release mode, and copies `humans.wasm` + web assets into `dist/`.

### Clean rebuild

```bash
rmdir /s /q build   # Windows
rm -rf build        # Linux/macOS
python scripts/build.py
```

## ▶Run Locally

Browsers block `fetch()` of `.wasm` over `file://`, so a local HTTP server is required (this is a dev-only step — production hosts serve over HTTP anyway):

```bash
python scripts/server.py
```

Then open `http://localhost:8000`.

Or build + serve in one command:

```bash
python scripts/run.py
```

## Project Structure

```text
humans-visualizer/
├── src/                  # C source → compiled to wasm
│   ├── humans.c          #   rasterizer + silhouette drawing + grid placement
│   ├── memory.h/.c       #   custom bump allocator (no libc)
│   └── prng.h/.c         #   LCG pseudo-random generator
├── web/                  # Frontend (copied to dist/ at build time)
│   ├── index.html
│   ├── app.js            #   wasm loader, zero-copy render, pan/zoom
│   ├── styles.css
│   └── wasm_loader.js
├── cmake/
│   └── WasmToolchain.cmake   # tells CMake how to target wasm32
├── scripts/              # Python automation (stdlib only)
│   ├── build.py
│   ├── server.py         #   dev server with correct .wasm MIME type
│   └── run.py            #   build + serve
├── dist/                 # ← deployable output (gitignored)
├── build/                # ← CMake artifacts (gitignored)
├── CMakeLists.txt
├── build.bat / run.bat   # Windows convenience wrappers
└── README.md
```

## Design Decisions

* **Why not draw with `ctx.arc()`?**
  At 100k people that's 100k canvas state changes per frame — the main thread dies. Writing pixels into a flat buffer and doing one `putImageData` is ~1000× faster.
* **Why not Emscripten?**
  Emscripten bundles a ~100 KB JS runtime shim and pulls in parts of `libc`. We don't need `printf`, `malloc`, or `rand`. `-nostdlib -ffreestanding` with a hand-written bump allocator yields a ~4 KB wasm binary that loads instantly even on 3G.
* **Why a grid instead of Poisson-disc sampling?**
  Poisson-disc (rejection sampling) cannot guarantee the requested count under density pressure — it silently under-renders. The grid makes count a hard invariant: the number you type is the number you see.

## Roadmap

* [ ] Animated crowd mode (people drift, showing scale of movement)
* [ ] Export to PNG / SVG for reports
* [ ] Comparison mode: side-by-side 100 vs 10,000 vs 1,000,000
* [ ] Web Worker offload for counts > 500k
* [ ] SIMD (`v128`) fill of the background buffer

## License

Distributed under the Apache 2.0 License. See [`LICENSE`](LICENSE) for details.

## 👤 Author

**Concept & Idea - [Kamertone](https://github.com/kamertone)** XD

**Implementation & Code - [Alvillynl](https://github.com/alvillynl)** 🎃
