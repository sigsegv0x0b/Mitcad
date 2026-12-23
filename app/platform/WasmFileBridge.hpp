// SPDX-License-Identifier: MIT
#pragma once

#ifdef __EMSCRIPTEN__

#include <QString>
#include <QStringList>

namespace mitcad::wasmfiles {

// Prepares the in-memory filesystem and hooks writes to browser-backed paths
// (called once before the application starts).
void install();
// Chooses one or more local files in the browser, copies their bytes into the
// in-memory filesystem and returns those paths.
QStringList pickOpenFiles(const QString& filter, bool multiple);
// Chooses a local file to save to (File System Access API where available),
// or a downloadable virtual path in insecure contexts. Returns the virtual
// filesystem path, empty when cancelled.
QString pickSaveFile(const QString& suggestedName, const QString& filter);
// Not supported in the browser build; returns an empty string.
QString pickDirectory(const QString& title);

} // namespace mitcad::wasmfiles

#endif
