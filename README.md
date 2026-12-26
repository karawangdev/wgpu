<p align="center">
  <img src="assets/wgpu-logo.svg" width="430" alt="wgpu — KarawangDev" />
</p>

# wgpu

Ultra-light native **GPU-accelerated UI** runtime for **Wang** (`extern fn` + SDL2) — no WebView, no Chromium, no browser engine.

## Quick Start

```bash
wgpu init my-app
wgpu dev my-app
wgpu build my-app
```

Or build the interactive demo directly:

```bash
make
./wgpu-demo
```

Press `ESC` or close the window to quit.

## Benchmarks (Apple Silicon macOS)

| Metric | `wgpu` | `wview` | Tauri v2 | Electron |
| :--- | :--- | :--- | :--- | :--- |
| **Binary / dist** | **`34 KB`** | `69 KB` | `6.00 MB` | `259 MB` |
| **Clean build** | **`< 1 s`** | `1.27 s` | `57.3 s+` | `23 s` |
| **Main process RSS** | **`67.5 MB`** | `71.0 MB` | `78.7 MB` | `95.4 MB` |
| **Browser helpers** | **0 (none)** | 3 WebKit | 3 WebKit | Chromium |

## License
AGPL-3.0 (see [LICENSE](LICENSE) and [TRADEMARKS.md](TRADEMARKS.md))
