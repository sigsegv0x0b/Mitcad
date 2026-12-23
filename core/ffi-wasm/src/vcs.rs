// SPDX-License-Identifier: MIT
//! WASM stub: version history (git) is not available in the browser build.

use std::fmt;

use crate::Document;

#[derive(Debug)]
pub struct VcsError(pub String);

impl fmt::Display for VcsError {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        f.write_str(&self.0)
    }
}

impl std::error::Error for VcsError {}

fn unavailable<T>() -> Result<T, VcsError> {
    Err(VcsError("version history (git) is not available in the wasm build".into()))
}

/// A project with version history (never constructed in the wasm build).
pub struct Project;

pub fn open_project(_path: &str) -> Result<Box<Project>, VcsError> {
    unavailable()
}

pub fn init_project_history(_dir: &str, _author: &str) -> Result<String, VcsError> {
    unavailable()
}

pub fn create_project_repository(_dir: &str) -> Result<Box<Project>, VcsError> {
    unavailable()
}

pub fn git_repository_root(_path: &str) -> String {
    String::new()
}

pub fn load_version(_project: &Project, _rev: &str, _path: &str) -> Result<Box<Document>, VcsError> {
    unavailable()
}

impl Project {
    pub fn command(&self, _json: &str) -> Result<String, VcsError> {
        unavailable()
    }

    pub fn command_text(&self, _json: &str) -> Result<String, VcsError> {
        unavailable()
    }
}
