// Symbols Qt for WebAssembly declares but does not implement (thread support
// is disabled there). ParameterField.cpp calls QThread::loopLevel() to tell a
// nested event loop from the main one; the wasm build runs everything on the
// main thread, so the level is always 0.
#include <QtCore/qthread.h>

QT_BEGIN_NAMESPACE

int QThread::loopLevel() const { return 0; }

QT_END_NAMESPACE

// Qt's prebuilt wasm libraries were built with Emscripten's emulated (JS)
// exceptions and reference __resumeException (a JS library function only
// linked in that mode). This build uses native WebAssembly exceptions, so
// a native exception never reaches the emulated landing pads; a call here
// would mean the emulated state was entered, which cannot work.
#include <cstdlib>
extern "C" void __resumeException(void*) { std::abort(); }

// Helpers referenced by Qt's prebuilt wasm objects (built with Emscripten's
// emulated exceptions): libjpeg/libpng/freetype longjmp through
// emscripten_longjmp and some Qt Core objects use llvm_eh_typeid_for. With
// native WebAssembly exceptions longjmp is libc's; forward to it. The typeid
// helper returns the type_info pointer itself (as Emscripten's emulated
// runtime does).
#include <csetjmp>
#include <cstdint>
#include "SjljJump.hpp"
extern "C" void setThrew(uintptr_t threw, int value);
extern "C" void emscripten_longjmp(void* env, int val) {
  // Emscripten's legacy setjmp/longjmp (the mode Qt's prebuilt wasm objects
  // were compiled for): record the jump target and value, then unwind through
  // the invoke_* wrapper around this call (see overrides/invoke_stubs.cpp).
  if (val == 0) val = 1;
  setThrew(reinterpret_cast<uintptr_t>(env), val);
  throw SjljJump();
}
extern "C" void* llvm_eh_typeid_for(void* type) { return type; }

// Emulated-exception catch dispatch helpers referenced by Qt's prebuilt wasm
// objects (one per number of catch type_infos). Never reached with native
// WebAssembly exceptions.
extern "C" void* __cxa_find_matching_catch_2(void*, void*) { std::abort(); }
extern "C" void* __cxa_find_matching_catch_3(void*, void*, void*) { std::abort(); }
extern "C" void* __cxa_find_matching_catch_4(void*, void*, void*, void*) { std::abort(); }
