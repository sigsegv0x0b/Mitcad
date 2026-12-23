// SPDX-License-Identifier: MIT
//! WASM stub: remote repositories are not available in the browser build.

use crate::ffi::SyncProgress;
use crate::vcs::{Project, VcsError};

pub struct SyncControl;

pub fn new_sync_control() -> Box<SyncControl> {
    Box::new(SyncControl)
}

impl SyncControl {
    pub fn cancel(&self) {}

    pub fn is_cancelled(&self) -> bool {
        true
    }

    pub fn progress(&self) -> SyncProgress {
        SyncProgress { text: String::new(), percent: -1, cancelled: true }
    }
}

fn unavailable<T>() -> Result<T, VcsError> {
    Err(VcsError("remote repositories are not available in the wasm build".into()))
}

impl Project {
    pub fn command_with(&self, _json: &str, _control: &SyncControl) -> Result<String, VcsError> {
        unavailable()
    }
}

pub fn clone_project(
    _url: &str,
    _dir: &str,
    _control: &SyncControl,
    _text: bool,
) -> Result<String, VcsError> {
    unavailable()
}

pub fn git_info(_text: bool) -> String {
    String::new()
}

pub fn git_info_at(_program: &str) -> String {
    String::new()
}

pub fn describe_remote(_command: &str, _answer: &str) -> Result<String, VcsError> {
    unavailable()
}
