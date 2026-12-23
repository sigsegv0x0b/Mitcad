// WASM override of update/UpdateClient.cpp: the browser build does not check
// for updates or download releases (Qt for WebAssembly has no TLS sockets /
// QSslSocket). The requests finish asynchronously with a failure message.
#include "update/UpdateClient.hpp"

#include <QTimer>
#include <utility>

namespace mitcad {

UpdateClient::UpdateClient(UpdateSource source, QObject* parent)
    : QObject(parent), m_source(std::move(source)) {}

// The update walks live in update/UpdateClient.cpp; the wasm build never runs
// them, the empty definitions make the unique_ptr members complete.
struct UpdateWalk {};
struct UpdateNotesWalk {};

UpdateClient::~UpdateClient() = default;

void UpdateClient::check(UpdateSettings::Channel, const QString&) {
  QTimer::singleShot(0, this, [this] {
    emit failed(QStringLiteral("Update checks are not available in the wasm build"));
  });
}

void UpdateClient::download(const UpdateOffer&, const QString&) {
  QTimer::singleShot(0, this, [this] {
    emit failed(QStringLiteral("Downloads are not available in the wasm build"));
  });
}

void UpdateClient::cancel() {}

void UpdateClient::readReleaseNotes(const QString&) {
  QTimer::singleShot(0, this, [this] {
    emit releaseNotesFailed(QStringLiteral("Release notes are not available in the wasm build"));
  });
}

} // namespace mitcad
