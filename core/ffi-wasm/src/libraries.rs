// SPDX-License-Identifier: MIT
//! WASM stub: component libraries (git-backed) are not available in the browser build.

use crate::remote::SyncControl;
use crate::vcs::VcsError;

fn unavailable<T>() -> Result<T, VcsError> {
    Err(VcsError("component libraries are not available in the wasm build".into()))
}

pub fn default_libraries_directory() -> String {
    String::new()
}

pub fn configure_libraries(_json: &str) -> Result<String, VcsError> {
    unavailable()
}

pub fn library_command(_json: &str, _control: &SyncControl) -> Result<String, VcsError> {
    unavailable()
}

pub fn describe_library(_command: &str, _answer: &str) -> Result<String, VcsError> {
    unavailable()
}

pub fn describe_parts(_answer: &str) -> Result<String, VcsError> {
    unavailable()
}
