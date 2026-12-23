// SPDX-License-Identifier: MIT
#pragma once

// Thrown by emscripten_longjmp (overrides/wasm_qt_shims.cpp) so the call
// returns into the invoke_* wrapper that called it, as Emscripten's emulated
// exception support does with its JS EmscriptenSjLj exception. The code the
// wrapper returns into (built with Emscripten's setjmp/longjmp support)
// checks __THREW__ and __threwValue and jumps to its setjmp point.
struct SjljJump {};
