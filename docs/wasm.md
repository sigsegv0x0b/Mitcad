# WebAssembly (browser) build

MitCad runs in the browser as a single-threaded WebAssembly application using
Qt for WebAssembly (Widgets), OCCT 8.0.1 and WebGL2.  The viewer draws through
OCCT's own WebGL2 context on a hidden canvas and reads frames back into a
QWidget; no `QOpenGLWidget` is created on wasm.

The browser build is experimental.  It requires a browser with WebAssembly
**JSPI** support (recent Chromium/Chrome; Firefox and Safari were not tested),
because Qt's modal dialogs and waits suspend the wasm stack through JavaScript
Promise Integration.

## Prerequisites

- **Emscripten 5.0.5** (`emsdk install 5.0.5 && emsdk activate 5.0.5`).
- **Qt 6.12.0** for WebAssembly (`wasm_singlethread`) and the matching host Qt
  (for moc/rcc).  `QT_WASM_DIR` defaults to
  `$HOME/Qt/6.12.0/wasm_singlethread` and `QT_HOST_PATH` to
  `$HOME/Qt/6.12.0/macos`.
- **Rust 1.99.0** (pinned by `rust-toolchain.toml`) with the
  `wasm32-unknown-emscripten` target:

  ```bash
  rustup target add wasm32-unknown-emscripten
  ```

- CMake 3.25+, Ninja, `patch`, and a C++ compiler for the host tools.
- An **unmodified OCCT 8.0.1 source tree** (`MITCAD_OCCT_SRC`).  The build
  script copies it to `build/wasm/occt-src` and applies
  `tools/wasm/patches/occt-8.0.1-wasm.patch`, which:
  - splits the very large fillet builder sources so they compile in parallel
    and fixes the legacy wasm-EH `br_table` codegen failures;
  - adds the WebGL2/WebAssembly OCCT view adjustments (MSAA depth resolve).

## Build

From the repository root:

```bash
export EMSDK="$HOME/emsdk"
export QT_WASM_DIR="$HOME/Qt/6.12.0/wasm_singlethread"
export QT_HOST_PATH="$HOME/Qt/6.12.0/macos"
export MITCAD_OCCT_SRC="/path/to/OCCT-8_0_1"   # unmodified OCCT 8.0.1 source

tools/wasm/build-wasm.sh
```

`MITCAD_WASM_JOBS` controls the number of parallel compile jobs (default 6).
The build runs these steps in order (each script can also be run separately):

1. `tools/wasm/build-occt-wasm.sh` — copies and patches OCCT, then configures
   and builds it as static wasm32 libraries into `build/wasm/occt`
   (`include/opencascade`, `lin32/clang/lib/libTK*.a`).
2. `tools/wasm/build-geometry-wasm.sh` — compiles MitCad's `geometry/`,
   `geometry/io` and `geometry/analysis` C++ facade with Emscripten and archives
   it as `build/wasm/geometry/libmitcad_geometry_wasm.a`.
3. `tools/wasm/build-ffi-wasm.sh` — builds `core/ffi-wasm`, the wasm variant of
   the Rust/C++ bridge (git/cloud/network services stubbed), producing
   `core/ffi-wasm/target/wasm32-unknown-emscripten/release/libmitcad_ffi_wasm.a`
   and the generated CXX bridge headers.
4. `tools/wasm/build-app-wasm.sh` — configures `tools/wasm/CMakeLists.txt` with
   Qt's `qt-cmake` and builds the Qt application into `build/wasm/app`.

The app build links with `-sJSPI=1`, native WebAssembly exceptions, an 8 MB
stack, 768 MiB initial / 2 GiB maximum memory, and `-sMAX_WEBGL_VERSION=2`.
The custom loading screen is `tools/wasm/shell.html`; the wasm-specific
Qt/OCCT shims are `tools/wasm/shim/` and `tools/wasm/overrides/`.

## Run locally

```bash
python3 tools/wasm/serve.py build/wasm/app 8798
# then open http://127.0.0.1:8798/mitcad.html
```

`serve.py` sets the `application/wasm` MIME type, disables caching and adds the
COOP/COEP headers.  To expose it on the LAN, pass the bind address as the third
argument (`python3 tools/wasm/serve.py build/wasm/app 8798 0.0.0.0`) and open
`http://<this-machine-ip>:8798/mitcad.html`.

### File saving and opening

- On **HTTPS or localhost** (a secure context), Open/Save use the browser's
  File System Access API and write back to the chosen local file.
- On plain **HTTP** (for example a LAN IP), browsers disable that API.  Open
  still uses a file picker input, while Save/Export download the file to the
  browser's Downloads folder.  Chrome may ask to allow multiple downloads.
- Up to ~16 WebGL contexts can be alive per browser process; reloading the page
  many times quickly may exhaust them until the browser is restarted.

### Building with HTTPS (optional)

HTTPS makes the browser expose the native save-file picker.  For a self-signed
local test certificate:

```bash
openssl req -x509 -newkey rsa:2048 -nodes -keyout key.pem -out cert.pem \
  -days 365 -subj "/CN=localhost"
python3 tools/wasm/serve.py build/wasm/app 8443 0.0.0.0 cert.pem key.pem
```

## Limitations

- Single-threaded: model jobs, previews, queries and display meshing run inline
  on the UI thread; background evaluation and worker threads are disabled.
- The wasm module is large (~354 MiB raw, ~92 MB gzip).  Serving it with gzip or
  Brotli compression and a server that reports the encoded length works; the
  loader shows download progress.
- Desktop-only integrations (MitCad Cloud setup, component libraries, local MCP
  link, updates, helper processes) are stubbed or unavailable in the browser.
- Project folder management and directory pickers are not implemented in the
  browser build.

## Prebuilt preview

Run the prebuilt browser build directly at:

**https://sigsegv0x0b.github.io/Mitcad/**

The same build is attached to the
[wasm preview release](https://github.com/sigsegv0x0b/Mitcad/releases/tag/v0.95.0-wasm-preview.1)
as `mitcad-0.95.0-wasm-preview.zip`. Download and unzip it, then serve the
folder with any static web server (it needs the `application/wasm` MIME type;
`tools/wasm/serve.py` from this branch works out of the box):

```bash
python3 tools/wasm/serve.py mitcad-web 8798
```
