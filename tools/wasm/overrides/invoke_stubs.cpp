// Generated invoke wrappers for Qt prebuilt wasm objects (emulated EH).
// Qt 6.12 wasm libs were built with Emscripten emulated exceptions and call
// `invoke_<sig>(tableIndex, args...)` for calls needing landing pads. This
// build uses native WebAssembly exceptions, so Emscripten does not emit its
// JS invoke wrappers; instead these native stubs dispatch through the wasm
// function table (the first argument is the table index of the callee).
#include <cstdint>
#include "SjljJump.hpp"

extern "C" {
__attribute__((used)) double invoke_dii(uintptr_t idx, int32_t a0, int32_t a1) {
  try {
    return reinterpret_cast<double (*)(int32_t, int32_t)>(idx)(a0, a1);
  } catch (const SjljJump&) {
    return 0;
  }
}
__attribute__((used)) double invoke_diii(uintptr_t idx, int32_t a0, int32_t a1, int32_t a2) {
  try {
    return reinterpret_cast<double (*)(int32_t, int32_t, int32_t)>(idx)(a0, a1, a2);
  } catch (const SjljJump&) {
    return 0;
  }
}
__attribute__((used)) double invoke_diiii(uintptr_t idx, int32_t a0, int32_t a1, int32_t a2, int32_t a3) {
  try {
    return reinterpret_cast<double (*)(int32_t, int32_t, int32_t, int32_t)>(idx)(a0, a1, a2, a3);
  } catch (const SjljJump&) {
    return 0;
  }
}
__attribute__((used)) double invoke_diiiii(uintptr_t idx, int32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4) {
  try {
    return reinterpret_cast<double (*)(int32_t, int32_t, int32_t, int32_t, int32_t)>(idx)(a0, a1, a2, a3, a4);
  } catch (const SjljJump&) {
    return 0;
  }
}
__attribute__((used)) float invoke_fi(uintptr_t idx, int32_t a0) {
  try {
    return reinterpret_cast<float (*)(int32_t)>(idx)(a0);
  } catch (const SjljJump&) {
    return 0;
  }
}
__attribute__((used)) int32_t invoke_i(uintptr_t idx) {
  try {
    return reinterpret_cast<int32_t (*)()>(idx)();
  } catch (const SjljJump&) {
    return 0;
  }
}
__attribute__((used)) int32_t invoke_ii(uintptr_t idx, int32_t a0) {
  try {
    return reinterpret_cast<int32_t (*)(int32_t)>(idx)(a0);
  } catch (const SjljJump&) {
    return 0;
  }
}
__attribute__((used)) int32_t invoke_iid(uintptr_t idx, int32_t a0, double a1) {
  try {
    return reinterpret_cast<int32_t (*)(int32_t, double)>(idx)(a0, a1);
  } catch (const SjljJump&) {
    return 0;
  }
}
__attribute__((used)) int32_t invoke_iii(uintptr_t idx, int32_t a0, int32_t a1) {
  try {
    return reinterpret_cast<int32_t (*)(int32_t, int32_t)>(idx)(a0, a1);
  } catch (const SjljJump&) {
    return 0;
  }
}
__attribute__((used)) int32_t invoke_iiii(uintptr_t idx, int32_t a0, int32_t a1, int32_t a2) {
  try {
    return reinterpret_cast<int32_t (*)(int32_t, int32_t, int32_t)>(idx)(a0, a1, a2);
  } catch (const SjljJump&) {
    return 0;
  }
}
__attribute__((used)) int32_t invoke_iiiif(uintptr_t idx, int32_t a0, int32_t a1, int32_t a2, float a3) {
  try {
    return reinterpret_cast<int32_t (*)(int32_t, int32_t, int32_t, float)>(idx)(a0, a1, a2, a3);
  } catch (const SjljJump&) {
    return 0;
  }
}
__attribute__((used)) int32_t invoke_iiiii(uintptr_t idx, int32_t a0, int32_t a1, int32_t a2, int32_t a3) {
  try {
    return reinterpret_cast<int32_t (*)(int32_t, int32_t, int32_t, int32_t)>(idx)(a0, a1, a2, a3);
  } catch (const SjljJump&) {
    return 0;
  }
}
__attribute__((used)) int32_t invoke_iiiiii(uintptr_t idx, int32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4) {
  try {
    return reinterpret_cast<int32_t (*)(int32_t, int32_t, int32_t, int32_t, int32_t)>(idx)(a0, a1, a2, a3, a4);
  } catch (const SjljJump&) {
    return 0;
  }
}
__attribute__((used)) int32_t invoke_iiiiiii(uintptr_t idx, int32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5) {
  try {
    return reinterpret_cast<int32_t (*)(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t)>(idx)(a0, a1, a2, a3, a4, a5);
  } catch (const SjljJump&) {
    return 0;
  }
}
__attribute__((used)) int32_t invoke_iiiiiiif(uintptr_t idx, int32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, float a6) {
  try {
    return reinterpret_cast<int32_t (*)(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, float)>(idx)(a0, a1, a2, a3, a4, a5, a6);
  } catch (const SjljJump&) {
    return 0;
  }
}
__attribute__((used)) int32_t invoke_iiiiiiii(uintptr_t idx, int32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6) {
  try {
    return reinterpret_cast<int32_t (*)(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t)>(idx)(a0, a1, a2, a3, a4, a5, a6);
  } catch (const SjljJump&) {
    return 0;
  }
}
__attribute__((used)) int32_t invoke_iiiiiiiii(uintptr_t idx, int32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7) {
  try {
    return reinterpret_cast<int32_t (*)(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t)>(idx)(a0, a1, a2, a3, a4, a5, a6, a7);
  } catch (const SjljJump&) {
    return 0;
  }
}
__attribute__((used)) int32_t invoke_iiiiiiiiii(uintptr_t idx, int32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7, int32_t a8) {
  try {
    return reinterpret_cast<int32_t (*)(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t)>(idx)(a0, a1, a2, a3, a4, a5, a6, a7, a8);
  } catch (const SjljJump&) {
    return 0;
  }
}
__attribute__((used)) int32_t invoke_iiiiiiiiiii(uintptr_t idx, int32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7, int32_t a8, int32_t a9) {
  try {
    return reinterpret_cast<int32_t (*)(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t)>(idx)(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9);
  } catch (const SjljJump&) {
    return 0;
  }
}
__attribute__((used)) int32_t invoke_iiiiiij(uintptr_t idx, int32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int64_t a5) {
  try {
    return reinterpret_cast<int32_t (*)(int32_t, int32_t, int32_t, int32_t, int32_t, int64_t)>(idx)(a0, a1, a2, a3, a4, a5);
  } catch (const SjljJump&) {
    return 0;
  }
}
__attribute__((used)) int32_t invoke_iiiiijiii(uintptr_t idx, int32_t a0, int32_t a1, int32_t a2, int32_t a3, int64_t a4, int32_t a5, int32_t a6, int32_t a7) {
  try {
    return reinterpret_cast<int32_t (*)(int32_t, int32_t, int32_t, int32_t, int64_t, int32_t, int32_t, int32_t)>(idx)(a0, a1, a2, a3, a4, a5, a6, a7);
  } catch (const SjljJump&) {
    return 0;
  }
}
__attribute__((used)) int32_t invoke_iiij(uintptr_t idx, int32_t a0, int32_t a1, int64_t a2) {
  try {
    return reinterpret_cast<int32_t (*)(int32_t, int32_t, int64_t)>(idx)(a0, a1, a2);
  } catch (const SjljJump&) {
    return 0;
  }
}
__attribute__((used)) int32_t invoke_iij(uintptr_t idx, int32_t a0, int64_t a1) {
  try {
    return reinterpret_cast<int32_t (*)(int32_t, int64_t)>(idx)(a0, a1);
  } catch (const SjljJump&) {
    return 0;
  }
}
__attribute__((used)) int32_t invoke_iiji(uintptr_t idx, int32_t a0, int64_t a1, int32_t a2) {
  try {
    return reinterpret_cast<int32_t (*)(int32_t, int64_t, int32_t)>(idx)(a0, a1, a2);
  } catch (const SjljJump&) {
    return 0;
  }
}
__attribute__((used)) int32_t invoke_iijii(uintptr_t idx, int32_t a0, int64_t a1, int32_t a2, int32_t a3) {
  try {
    return reinterpret_cast<int32_t (*)(int32_t, int64_t, int32_t, int32_t)>(idx)(a0, a1, a2, a3);
  } catch (const SjljJump&) {
    return 0;
  }
}
__attribute__((used)) int32_t invoke_iijiii(uintptr_t idx, int32_t a0, int64_t a1, int32_t a2, int32_t a3, int32_t a4) {
  try {
    return reinterpret_cast<int32_t (*)(int32_t, int64_t, int32_t, int32_t, int32_t)>(idx)(a0, a1, a2, a3, a4);
  } catch (const SjljJump&) {
    return 0;
  }
}
__attribute__((used)) int32_t invoke_iijji(uintptr_t idx, int32_t a0, int64_t a1, int64_t a2, int32_t a3) {
  try {
    return reinterpret_cast<int32_t (*)(int32_t, int64_t, int64_t, int32_t)>(idx)(a0, a1, a2, a3);
  } catch (const SjljJump&) {
    return 0;
  }
}
__attribute__((used)) int32_t invoke_ij(uintptr_t idx, int64_t a0) {
  try {
    return reinterpret_cast<int32_t (*)(int64_t)>(idx)(a0);
  } catch (const SjljJump&) {
    return 0;
  }
}
__attribute__((used)) int32_t invoke_iji(uintptr_t idx, int64_t a0, int32_t a1) {
  try {
    return reinterpret_cast<int32_t (*)(int64_t, int32_t)>(idx)(a0, a1);
  } catch (const SjljJump&) {
    return 0;
  }
}
__attribute__((used)) int64_t invoke_ji(uintptr_t idx, int32_t a0) {
  try {
    return reinterpret_cast<int64_t (*)(int32_t)>(idx)(a0);
  } catch (const SjljJump&) {
    return 0;
  }
}
__attribute__((used)) int64_t invoke_jii(uintptr_t idx, int32_t a0, int32_t a1) {
  try {
    return reinterpret_cast<int64_t (*)(int32_t, int32_t)>(idx)(a0, a1);
  } catch (const SjljJump&) {
    return 0;
  }
}
__attribute__((used)) int64_t invoke_jiii(uintptr_t idx, int32_t a0, int32_t a1, int32_t a2) {
  try {
    return reinterpret_cast<int64_t (*)(int32_t, int32_t, int32_t)>(idx)(a0, a1, a2);
  } catch (const SjljJump&) {
    return 0;
  }
}
__attribute__((used)) int64_t invoke_jiiii(uintptr_t idx, int32_t a0, int32_t a1, int32_t a2, int32_t a3) {
  try {
    return reinterpret_cast<int64_t (*)(int32_t, int32_t, int32_t, int32_t)>(idx)(a0, a1, a2, a3);
  } catch (const SjljJump&) {
    return 0;
  }
}
__attribute__((used)) int64_t invoke_jiiiiiiii(uintptr_t idx, int32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7) {
  try {
    return reinterpret_cast<int64_t (*)(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t)>(idx)(a0, a1, a2, a3, a4, a5, a6, a7);
  } catch (const SjljJump&) {
    return 0;
  }
}
__attribute__((used)) int64_t invoke_jiij(uintptr_t idx, int32_t a0, int32_t a1, int64_t a2) {
  try {
    return reinterpret_cast<int64_t (*)(int32_t, int32_t, int64_t)>(idx)(a0, a1, a2);
  } catch (const SjljJump&) {
    return 0;
  }
}
__attribute__((used)) int64_t invoke_jiiji(uintptr_t idx, int32_t a0, int32_t a1, int64_t a2, int32_t a3) {
  try {
    return reinterpret_cast<int64_t (*)(int32_t, int32_t, int64_t, int32_t)>(idx)(a0, a1, a2, a3);
  } catch (const SjljJump&) {
    return 0;
  }
}
__attribute__((used)) int64_t invoke_jij(uintptr_t idx, int32_t a0, int64_t a1) {
  try {
    return reinterpret_cast<int64_t (*)(int32_t, int64_t)>(idx)(a0, a1);
  } catch (const SjljJump&) {
    return 0;
  }
}
__attribute__((used)) void invoke_v(uintptr_t idx) {
  try {
    reinterpret_cast<void (*)()>(idx)();
  } catch (const SjljJump&) {
  }
}
__attribute__((used)) void invoke_vdiiiiiii(uintptr_t idx, double a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7) {
  try {
    reinterpret_cast<void (*)(double, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t)>(idx)(a0, a1, a2, a3, a4, a5, a6, a7);
  } catch (const SjljJump&) {
  }
}
__attribute__((used)) void invoke_vi(uintptr_t idx, int32_t a0) {
  try {
    reinterpret_cast<void (*)(int32_t)>(idx)(a0);
  } catch (const SjljJump&) {
  }
}
__attribute__((used)) void invoke_vid(uintptr_t idx, int32_t a0, double a1) {
  try {
    reinterpret_cast<void (*)(int32_t, double)>(idx)(a0, a1);
  } catch (const SjljJump&) {
  }
}
__attribute__((used)) void invoke_vidd(uintptr_t idx, int32_t a0, double a1, double a2) {
  try {
    reinterpret_cast<void (*)(int32_t, double, double)>(idx)(a0, a1, a2);
  } catch (const SjljJump&) {
  }
}
__attribute__((used)) void invoke_vidii(uintptr_t idx, int32_t a0, double a1, int32_t a2, int32_t a3) {
  try {
    reinterpret_cast<void (*)(int32_t, double, int32_t, int32_t)>(idx)(a0, a1, a2, a3);
  } catch (const SjljJump&) {
  }
}
__attribute__((used)) void invoke_vii(uintptr_t idx, int32_t a0, int32_t a1) {
  try {
    reinterpret_cast<void (*)(int32_t, int32_t)>(idx)(a0, a1);
  } catch (const SjljJump&) {
  }
}
__attribute__((used)) void invoke_viid(uintptr_t idx, int32_t a0, int32_t a1, double a2) {
  try {
    reinterpret_cast<void (*)(int32_t, int32_t, double)>(idx)(a0, a1, a2);
  } catch (const SjljJump&) {
  }
}
__attribute__((used)) void invoke_viidiiii(uintptr_t idx, int32_t a0, int32_t a1, double a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6) {
  try {
    reinterpret_cast<void (*)(int32_t, int32_t, double, int32_t, int32_t, int32_t, int32_t)>(idx)(a0, a1, a2, a3, a4, a5, a6);
  } catch (const SjljJump&) {
  }
}
__attribute__((used)) void invoke_viif(uintptr_t idx, int32_t a0, int32_t a1, float a2) {
  try {
    reinterpret_cast<void (*)(int32_t, int32_t, float)>(idx)(a0, a1, a2);
  } catch (const SjljJump&) {
  }
}
__attribute__((used)) void invoke_viii(uintptr_t idx, int32_t a0, int32_t a1, int32_t a2) {
  try {
    reinterpret_cast<void (*)(int32_t, int32_t, int32_t)>(idx)(a0, a1, a2);
  } catch (const SjljJump&) {
  }
}
__attribute__((used)) void invoke_viiif(uintptr_t idx, int32_t a0, int32_t a1, int32_t a2, float a3) {
  try {
    reinterpret_cast<void (*)(int32_t, int32_t, int32_t, float)>(idx)(a0, a1, a2, a3);
  } catch (const SjljJump&) {
  }
}
__attribute__((used)) void invoke_viiii(uintptr_t idx, int32_t a0, int32_t a1, int32_t a2, int32_t a3) {
  try {
    reinterpret_cast<void (*)(int32_t, int32_t, int32_t, int32_t)>(idx)(a0, a1, a2, a3);
  } catch (const SjljJump&) {
  }
}
__attribute__((used)) void invoke_viiiii(uintptr_t idx, int32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4) {
  try {
    reinterpret_cast<void (*)(int32_t, int32_t, int32_t, int32_t, int32_t)>(idx)(a0, a1, a2, a3, a4);
  } catch (const SjljJump&) {
  }
}
__attribute__((used)) void invoke_viiiiii(uintptr_t idx, int32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5) {
  try {
    reinterpret_cast<void (*)(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t)>(idx)(a0, a1, a2, a3, a4, a5);
  } catch (const SjljJump&) {
  }
}
__attribute__((used)) void invoke_viiiiiii(uintptr_t idx, int32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6) {
  try {
    reinterpret_cast<void (*)(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t)>(idx)(a0, a1, a2, a3, a4, a5, a6);
  } catch (const SjljJump&) {
  }
}
__attribute__((used)) void invoke_viiiiiiii(uintptr_t idx, int32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7) {
  try {
    reinterpret_cast<void (*)(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t)>(idx)(a0, a1, a2, a3, a4, a5, a6, a7);
  } catch (const SjljJump&) {
  }
}
__attribute__((used)) void invoke_viiiiiiiii(uintptr_t idx, int32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7, int32_t a8) {
  try {
    reinterpret_cast<void (*)(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t)>(idx)(a0, a1, a2, a3, a4, a5, a6, a7, a8);
  } catch (const SjljJump&) {
  }
}
__attribute__((used)) void invoke_viiiiiiiiii(uintptr_t idx, int32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7, int32_t a8, int32_t a9) {
  try {
    reinterpret_cast<void (*)(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t)>(idx)(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9);
  } catch (const SjljJump&) {
  }
}
__attribute__((used)) void invoke_viiiijii(uintptr_t idx, int32_t a0, int32_t a1, int32_t a2, int32_t a3, int64_t a4, int32_t a5, int32_t a6) {
  try {
    reinterpret_cast<void (*)(int32_t, int32_t, int32_t, int32_t, int64_t, int32_t, int32_t)>(idx)(a0, a1, a2, a3, a4, a5, a6);
  } catch (const SjljJump&) {
  }
}
__attribute__((used)) void invoke_viiij(uintptr_t idx, int32_t a0, int32_t a1, int32_t a2, int64_t a3) {
  try {
    reinterpret_cast<void (*)(int32_t, int32_t, int32_t, int64_t)>(idx)(a0, a1, a2, a3);
  } catch (const SjljJump&) {
  }
}
__attribute__((used)) void invoke_viiijii(uintptr_t idx, int32_t a0, int32_t a1, int32_t a2, int64_t a3, int32_t a4, int32_t a5) {
  try {
    reinterpret_cast<void (*)(int32_t, int32_t, int32_t, int64_t, int32_t, int32_t)>(idx)(a0, a1, a2, a3, a4, a5);
  } catch (const SjljJump&) {
  }
}
__attribute__((used)) void invoke_viij(uintptr_t idx, int32_t a0, int32_t a1, int64_t a2) {
  try {
    reinterpret_cast<void (*)(int32_t, int32_t, int64_t)>(idx)(a0, a1, a2);
  } catch (const SjljJump&) {
  }
}
__attribute__((used)) void invoke_viiji(uintptr_t idx, int32_t a0, int32_t a1, int64_t a2, int32_t a3) {
  try {
    reinterpret_cast<void (*)(int32_t, int32_t, int64_t, int32_t)>(idx)(a0, a1, a2, a3);
  } catch (const SjljJump&) {
  }
}
__attribute__((used)) void invoke_viijii(uintptr_t idx, int32_t a0, int32_t a1, int64_t a2, int32_t a3, int32_t a4) {
  try {
    reinterpret_cast<void (*)(int32_t, int32_t, int64_t, int32_t, int32_t)>(idx)(a0, a1, a2, a3, a4);
  } catch (const SjljJump&) {
  }
}
__attribute__((used)) void invoke_viijiii(uintptr_t idx, int32_t a0, int32_t a1, int64_t a2, int32_t a3, int32_t a4, int32_t a5) {
  try {
    reinterpret_cast<void (*)(int32_t, int32_t, int64_t, int32_t, int32_t, int32_t)>(idx)(a0, a1, a2, a3, a4, a5);
  } catch (const SjljJump&) {
  }
}
__attribute__((used)) void invoke_viijiiii(uintptr_t idx, int32_t a0, int32_t a1, int64_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6) {
  try {
    reinterpret_cast<void (*)(int32_t, int32_t, int64_t, int32_t, int32_t, int32_t, int32_t)>(idx)(a0, a1, a2, a3, a4, a5, a6);
  } catch (const SjljJump&) {
  }
}
__attribute__((used)) void invoke_viijj(uintptr_t idx, int32_t a0, int32_t a1, int64_t a2, int64_t a3) {
  try {
    reinterpret_cast<void (*)(int32_t, int32_t, int64_t, int64_t)>(idx)(a0, a1, a2, a3);
  } catch (const SjljJump&) {
  }
}
__attribute__((used)) void invoke_vij(uintptr_t idx, int32_t a0, int64_t a1) {
  try {
    reinterpret_cast<void (*)(int32_t, int64_t)>(idx)(a0, a1);
  } catch (const SjljJump&) {
  }
}
__attribute__((used)) void invoke_viji(uintptr_t idx, int32_t a0, int64_t a1, int32_t a2) {
  try {
    reinterpret_cast<void (*)(int32_t, int64_t, int32_t)>(idx)(a0, a1, a2);
  } catch (const SjljJump&) {
  }
}
__attribute__((used)) void invoke_vijii(uintptr_t idx, int32_t a0, int64_t a1, int32_t a2, int32_t a3) {
  try {
    reinterpret_cast<void (*)(int32_t, int64_t, int32_t, int32_t)>(idx)(a0, a1, a2, a3);
  } catch (const SjljJump&) {
  }
}
__attribute__((used)) void invoke_vijiii(uintptr_t idx, int32_t a0, int64_t a1, int32_t a2, int32_t a3, int32_t a4) {
  try {
    reinterpret_cast<void (*)(int32_t, int64_t, int32_t, int32_t, int32_t)>(idx)(a0, a1, a2, a3, a4);
  } catch (const SjljJump&) {
  }
}
__attribute__((used)) void invoke_vijj(uintptr_t idx, int32_t a0, int64_t a1, int64_t a2) {
  try {
    reinterpret_cast<void (*)(int32_t, int64_t, int64_t)>(idx)(a0, a1, a2);
  } catch (const SjljJump&) {
  }
}
__attribute__((used)) void invoke_vj(uintptr_t idx, int64_t a0) {
  try {
    reinterpret_cast<void (*)(int64_t)>(idx)(a0);
  } catch (const SjljJump&) {
  }
}

__attribute__((used)) double invoke_di(uintptr_t idx, int32_t a0) {
  try {
    return reinterpret_cast<double (*)(int32_t)>(idx)(a0);
  } catch (const SjljJump&) {
    return 0;
  }
}
__attribute__((used)) int32_t invoke_iiid(uintptr_t idx, int32_t a0, int32_t a1, double a2) {
  try {
    return reinterpret_cast<int32_t (*)(int32_t, int32_t, double)>(idx)(a0, a1, a2);
  } catch (const SjljJump&) {
    return 0;
  }
}

}
