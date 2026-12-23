// SPDX-License-Identifier: MIT
//! WASM stub: MitCad Cloud is not available in the browser build.

use crate::remote::SyncControl;

pub fn cloud_command(_json: &str, _control: &SyncControl) -> String {
    r#"{"error":"MitCad Cloud is not available in the wasm build"}"#.to_string()
}

pub fn cloud_set_app_version(_version: &str) -> bool {
    false
}

pub fn cloud_test_server(_port: u16, _address_file: &str, _scenario: &str) -> Result<(), String> {
    Err("cloud test server is not available in the wasm build".into())
}
