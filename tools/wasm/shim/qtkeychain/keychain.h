// WASM compatibility shim for <qtkeychain/keychain.h>: no OS keychain in the
// browser. Jobs finish asynchronously: reads report EntryNotFound, writes and
// deletes report NoBackendAvailable.
#pragma once

#include <QtCore/qobject.h>
#include <QtCore/qstring.h>
#include <QtCore/qtimer.h>

QT_BEGIN_NAMESPACE

namespace QKeychain {

enum Error {
    NoError = 0,
    EntryNotFound = 1,
    CouldNotDeleteEntry = 2,
    AccessDeniedByUser = 3,
    AccessDenied = 4,
    NoBackendAvailable = 5,
    NotImplemented = 6,
    OtherError = 7
};

class Job : public QObject
{
    Q_OBJECT
public:
    explicit Job(QObject* parent = nullptr) : QObject(parent) {}
    ~Job() override = default;
    void setAutoDelete(bool autoDelete) { m_autoDelete = autoDelete; }
    void setInsecureFallback(bool) {}
    void setKey(const QString& key) { m_key = key; }
    QString key() const { return m_key; }
    Error error() const { return m_error; }
    QString errorString() const { return m_errorString; }

    void start() {
        QTimer::singleShot(0, this, [this] {
            finish();
            emit finished(this);
            if (m_autoDelete) {
                deleteLater();
            }
        });
    }

Q_SIGNALS:
    void finished(QKeychain::Job* job);

protected:
    virtual void finish() {}

    bool m_autoDelete = false;
    QString m_key;
    Error m_error = NoError;
    QString m_errorString;
};

class ReadPasswordJob : public Job
{
    Q_OBJECT
public:
    explicit ReadPasswordJob(const QString& /*service*/, QObject* parent = nullptr) : Job(parent) {}
    QString textData() const { return m_text; }

protected:
    void finish() override {
        m_error = EntryNotFound;
        m_errorString = QStringLiteral("no keychain in the wasm build");
    }

private:
    QString m_text;
};

class WritePasswordJob : public Job
{
    Q_OBJECT
public:
    explicit WritePasswordJob(const QString& /*service*/, QObject* parent = nullptr) : Job(parent) {}
    void setTextData(const QString& text) { m_text = text; }

protected:
    void finish() override {
        m_error = NoBackendAvailable;
        m_errorString = QStringLiteral("no keychain in the wasm build");
    }

private:
    QString m_text;
};

class DeletePasswordJob : public Job
{
    Q_OBJECT
public:
    explicit DeletePasswordJob(const QString& /*service*/, QObject* parent = nullptr) : Job(parent) {}

protected:
    void finish() override {
        m_error = NoBackendAvailable;
        m_errorString = QStringLiteral("no keychain in the wasm build");
    }
};

} // namespace QKeychain

QT_END_NAMESPACE
