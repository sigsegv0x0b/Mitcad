// SPDX-License-Identifier: MIT
//! WASM stub: local and cloud projects are not available in the browser build.

use crate::remote::SyncControl;
use crate::vcs::VcsError;

fn unavailable<T>() -> Result<T, VcsError> {
    Err(VcsError("projects are not available in the wasm build".into()))
}

pub fn projects_command(_json: &str, _control: &SyncControl) -> Result<String, VcsError> {
    unavailable()
}

pub fn projects_command_text(_json: &str, _control: &SyncControl) -> Result<String, VcsError> {
    unavailable()
}
