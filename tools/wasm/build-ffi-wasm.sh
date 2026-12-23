#!/usr/bin/env bash
# Build core/ffi-wasm (MitCad's Rust bridge with native services stubbed) for
# wasm32-unknown-emscripten.
# Needs: patched OCCT headers (build-occt-wasm.sh), Rust 1.99, EMSDK.
set -euo pipefail

HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "$HERE/../.." && pwd)"
export EMSDK="${EMSDK:-$HOME/emsdk}"
# shellcheck source=/dev/null
source "$EMSDK/emsdk_env.sh" >/dev/null 2>&1
export PATH="$HOME/.local/bin:$PATH"
export PATH="$HOME/.cargo/bin:$PATH"
export CC_wasm32_unknown_emscripten=emcc
export CXX_wasm32_unknown_emscripten=em++
export AR_wasm32_unknown_emscripten=emar
export MITCAD_OCCT_WASM_BUILD="${MITCAD_OCCT_WASM_BUILD:-$ROOT/build/wasm/occt}"

cd "$ROOT"
cargo build --manifest-path "$ROOT/core/ffi-wasm/Cargo.toml" --release --target wasm32-unknown-emscripten
echo "FFI built: $ROOT/core/ffi-wasm/target/wasm32-unknown-emscripten/release/libmitcad_ffi_wasm.a"
