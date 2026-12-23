// SPDX-License-Identifier: MIT
//! WASM stub: live updates (MQTT) are not available in the browser build.

use crate::vcs::VcsError;

pub struct LiveHub;

pub fn new_live_hub() -> Box<LiveHub> {
    Box::new(LiveHub)
}

impl LiveHub {
    pub fn command(&self, _json: &str) -> Result<String, VcsError> {
        Err(VcsError("live updates are not available in the wasm build".into()))
    }

    pub fn events(&self, _timeout_ms: u32) -> String {
        String::new()
    }
}
