// SPDX-License-Identifier: MIT
#include "WasmFileBridge.hpp"

#ifdef __EMSCRIPTEN__

#include <cstdlib>
#include <cstdint>

#include <emscripten.h>

#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonValue>
#include <QString>
#include <QStringList>

// The JavaScript side is emitted in module scope, where Emscripten's FS and
// string helpers live. Each returns a malloc'd UTF-8 JSON string.
EM_ASYNC_JS(int, wasm_pick_open_files, (int filterPtr, int multiple), {
  const filter = UTF8ToString(filterPtr) || "";
  const acceptList = [];
  {
    const chunks = filter.split(";");
    for (const chunk of chunks) {
      const idx = chunk.indexOf("*.");
      if (idx >= 0) {
        let end = idx + 2;
        while (end < chunk.length) {
          const code = chunk.charCodeAt(end);
          const ok = (code >= 48 && code <= 57) || (code >= 65 && code <= 90) ||
                     (code >= 97 && code <= 122) || code === 95 || code === 43 || code === 45;
          if (!ok) break;
          end++;
        }
        const item = "." + chunk.slice(idx + 2, end).toLowerCase();
        if (item.length > 1 && acceptList.indexOf(item) === -1) acceptList.push(item);
      }
    }
  }
  const accept = acceptList.join(',');
  function ensureDir(path) {
    try { if (!FS.analyzePath(path).exists) FS.mkdirTree(path); } catch (e) {}
  }
  ensureDir('/mitcad-open');
  const id = ++window.__mitcadNextId;
  const dir = '/mitcad-open/' + id;
  ensureDir(dir);
  const paths = window.__mitcadFilePaths = window.__mitcadFilePaths || {};
  async function storeFile(file, handle) {
    let name = (file && file.name) ? String(file.name) : 'file';
    name = name.split('/').join('_');
    const path = dir + '/' + name;
    const bytes = new Uint8Array(await file.arrayBuffer());
    window.__mitcadSuppressSync = (window.__mitcadSuppressSync || 0) + 1;
    try { FS.writeFile(path, bytes); } finally { window.__mitcadSuppressSync--; }
    paths[path] = { name: name, handle: handle || null };
    return path;
  }
  const result = [];
  if (typeof window.showOpenFilePicker === 'function') {
    try {
      const handles = await window.showOpenFilePicker({ multiple: !!multiple });
      for (const handle of handles) {
        const file = await handle.getFile();
        result.push(await storeFile(file, handle));
      }
      return stringToNewUTF8(JSON.stringify({ paths: result }));
    } catch (e) {
      if (e && e.name === 'AbortError') {
        return stringToNewUTF8(JSON.stringify({ paths: [] }));
      }
      // Fall through to the HTML file input (for example when the picker is
      // not permitted in this context).
    }
  }
  const input = document.createElement('input');
  input.type = 'file';
  if (multiple) input.multiple = true;
  if (accept) input.accept = accept;
  input.style.display = 'none';
  document.body.appendChild(input);
  let chosen = [];
  try {
    chosen = await new Promise(function(resolve) {
      let finished = false;
      const finish = function(value) {
        if (finished) return;
        finished = true;
        resolve(value);
      };
      input.addEventListener('change', function() { finish(Array.from(input.files || [])); }, { once: true });
      input.addEventListener('cancel', function() { finish([]); }, { once: true });
      input.click();
    });
  } finally {
    try { document.body.removeChild(input); } catch (e) {}
  }
  for (const file of chosen) {
    result.push(await storeFile(file, null));
  }
  return stringToNewUTF8(JSON.stringify({ paths: result }));
});

EM_ASYNC_JS(int, wasm_pick_save_file, (int namePtr, int filterPtr), {
  let name = (UTF8ToString(namePtr) || 'Untitled').trim();
  if (!name) name = 'Untitled';
  const slash = name.lastIndexOf('/');
  if (slash >= 0) name = name.slice(slash + 1);
  if (!name) name = 'Untitled';
  function ensureDir(path) {
    try { if (!FS.analyzePath(path).exists) FS.mkdirTree(path); } catch (e) {}
  }
  ensureDir('/mitcad-save');
  const paths = window.__mitcadFilePaths = window.__mitcadFilePaths || {};
  let handle = null;
  if (typeof window.showSaveFilePicker === 'function') {
    try {
      handle = await window.showSaveFilePicker({ suggestedName: name });
      if (handle && handle.name) name = handle.name;
    } catch (e) {
      if (e && e.name === 'AbortError') {
        return stringToNewUTF8(JSON.stringify({ path: "" }));
      }
      handle = null; // Not allowed here: fall back to a browser download.
    }
  }
  const id = ++window.__mitcadNextId;
  const dir = '/mitcad-save/' + id;
  ensureDir(dir);
  const safe = name.split('/').join('_');
  const path = dir + '/' + safe;
  paths[path] = { name: safe, handle: handle };
  return stringToNewUTF8(JSON.stringify({ path: path }));
});

namespace mitcad::wasmfiles {
namespace {

QStringList parsePaths(const QByteArray& json, bool multiple) {
  QStringList paths;
  const QJsonDocument document = QJsonDocument::fromJson(json);
  const QJsonObject object = document.object();
  if (object.contains(QStringLiteral("path"))) {
    const QString path = object.value(QStringLiteral("path")).toString();
    if (!path.isEmpty()) {
      paths << path;
    }
    return paths;
  }
  for (const QJsonValue& value : object.value(QStringLiteral("paths")).toArray()) {
    const QString path = value.toString();
    if (!path.isEmpty() && (multiple || paths.isEmpty())) {
      paths << path;
    }
  }
  return paths;
}

QStringList pickOpen(const QByteArray& filter, bool multiple) {
  const int pointer = wasm_pick_open_files(reinterpret_cast<int>(filter.constData()), multiple ? 1 : 0);
  if (pointer == 0) {
    return {};
  }
  const char* text = reinterpret_cast<const char*>(static_cast<std::intptr_t>(pointer));
  const QByteArray json(text);
  std::free(reinterpret_cast<void*>(static_cast<std::intptr_t>(pointer)));
  return parsePaths(json, multiple);
}

} // namespace

void install() {
  EM_ASM({
    (function() {
    if (window.__mitcadWasmFilesInstalled) return;
    window.__mitcadWasmFilesInstalled = true;
    function ensureDir(path) {
      try {
        if (!FS.analyzePath(path).exists) {
          FS.mkdirTree(path);
        }
      } catch (e) {
        console.warn('MitCad file setup failed for ' + path + ': ' + e);
      }
    }
    ['/Documents', '/Downloads', '/mitcad-open', '/mitcad-save', '/home/web_user/Documents', '/home/web_user/Downloads'].forEach(ensureDir);
    window.__mitcadFilePaths = window.__mitcadFilePaths || {};
    window.__mitcadNextId = window.__mitcadNextId || 0;
    window.__mitcadSuppressSync = window.__mitcadSuppressSync || 0;
    const paths = window.__mitcadFilePaths;
    const pending = new Map();
    function baseName(path) {
      const index = path.lastIndexOf('/');
      return index >= 0 ? path.slice(index + 1) : path;
    }
    function watched(path) {
      return typeof path === 'string' && (
        paths[path] ||
        path.indexOf('/mitcad-open/') === 0 ||
        path.indexOf('/mitcad-save/') === 0 ||
        path.indexOf('/Documents/') === 0 ||
        path.indexOf('/Downloads/') === 0 ||
        path.indexOf('/home/web_user/Documents/') === 0 ||
        path.indexOf('/home/web_user/Downloads/') === 0);
    }
    function downloadData(data, name, path) {
      try {
        const blob = new Blob([data], { type: 'application/octet-stream' });
        const url = URL.createObjectURL(blob);
        const link = document.createElement('a');
        link.href = url;
        link.download = name;
        link.style.display = 'none';
        document.body.appendChild(link);
        link.click();
        document.body.removeChild(link);
        setTimeout(() => URL.revokeObjectURL(url), 30000);
        if (!paths[path]) paths[path] = { name: name };
      } catch (e) {
        console.error('MitCad: could not download file:', e);
      }
    }
    function syncNow(path) {
      pending.delete(path);
      if (window.__mitcadSuppressSync > 0) return;
      if (!FS.analyzePath(path).exists) return;
      let data;
      try { data = FS.readFile(path); } catch (e) { return; }
      const entry = paths[path] || {};
      const name = entry.name || baseName(path);
      if (entry.handle && typeof entry.handle.createWritable === 'function') {
        entry.handle.createWritable()
          .then(writable => writable.write(data).then(() => writable.close()))
          .catch(error => {
            console.error('MitCad: could not save local file:', error);
            downloadData(data, name, path);
          });
        return;
      }
      downloadData(data, name, path);
    }
    function scheduleSync(path) {
      if (!watched(path) || window.__mitcadSuppressSync > 0) return;
      if (pending.has(path)) clearTimeout(pending.get(path));
      pending.set(path, setTimeout(() => syncNow(path), 120));
    }
    const originalWrite = FS.write;
    FS.write = function(stream) {
      const result = originalWrite.apply(this, arguments);
      try {
        if (stream && (result === undefined || result >= 0)) stream.__mitcadWritten = true;
      } catch (e) {}
      return result;
    };
    const originalClose = FS.close;
    FS.close = function(stream) {
      const path = stream && stream.path;
      const written = stream && stream.__mitcadWritten;
      const result = originalClose.apply(this, arguments);
      if (written) scheduleSync(path);
      return result;
    };
    const originalRename = FS.rename;
    FS.rename = function(oldPath, newPath) {
      const result = originalRename.apply(this, arguments);
      if (typeof oldPath === 'string' && pending.has(oldPath)) {
        clearTimeout(pending.get(oldPath));
        pending.delete(oldPath);
      }
      if (typeof newPath === 'string') scheduleSync(newPath);
      return result;
    };
    })();
  });
}

QStringList pickOpenFiles(const QString& filter, bool multiple) {
  return pickOpen(filter.toUtf8(), multiple);
}

QString pickSaveFile(const QString& suggestedName, const QString& filter) {
  const QByteArray name = suggestedName.toUtf8();
  const QByteArray filterBytes = filter.toUtf8();
  const int pointer = wasm_pick_save_file(reinterpret_cast<int>(name.constData()),
                                          reinterpret_cast<int>(filterBytes.constData()));
  if (pointer == 0) {
    return {};
  }
  const char* text = reinterpret_cast<const char*>(static_cast<std::intptr_t>(pointer));
  const QByteArray json(text);
  std::free(reinterpret_cast<void*>(static_cast<std::intptr_t>(pointer)));
  const QStringList paths = parsePaths(json, false);
  return paths.isEmpty() ? QString() : paths.first();
}

QString pickDirectory(const QString&) { return {}; }

} // namespace mitcad::wasmfiles

#endif
