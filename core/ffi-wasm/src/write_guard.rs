// SPDX-License-Identifier: MIT
//! WASM stub: the command-line write guard is not used in the browser build.

use crate::ffi::DesignWriteGuard;

pub(crate) fn guard_design_writes(_guard: cxx::UniquePtr<DesignWriteGuard>) {}
