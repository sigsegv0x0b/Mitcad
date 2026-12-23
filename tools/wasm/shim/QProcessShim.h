// WASM compatibility shim for <QProcess>: Qt for WebAssembly has no process
// support (QT_FEATURE_process is -1; its qprocess.h only declares a deleted
// QProcess). MitCad's sources use QProcess for helper processes (import
// workers, render worker, agents); in the browser build start() fails like a
// missing program. QProcessEnvironment is provided too (its real header is
// qprocess.h, which cannot be included here without the stub QProcess).
#pragma once

#include <QtCore/qobject.h>
#include <QtCore/qstring.h>
#include <QtCore/qstringlist.h>
#include <QtCore/qbytearray.h>
#include <QtCore/qhash.h>
#include <QtCore/qstringlist.h>
#include <QtCore/qtimer.h>

#include <functional>

QT_BEGIN_NAMESPACE

class QProcessEnvironment
{
public:
    QProcessEnvironment() = default;
    QProcessEnvironment(const QProcessEnvironment&) = default;
    QProcessEnvironment& operator=(const QProcessEnvironment&) = default;
    ~QProcessEnvironment() = default;

    static QProcessEnvironment systemEnvironment() { return QProcessEnvironment(); }

    void insert(const QString& name, const QString& value) { m_values.insert(name, value); }
    void insert(const QProcessEnvironment& other) { for (auto it = other.m_values.cbegin(); it != other.m_values.cend(); ++it) m_values.insert(it.key(), it.value()); }
    void remove(const QString& name) { m_values.remove(name); }
    bool contains(const QString& name) const { return m_values.contains(name); }
    QString value(const QString& name, const QString& defaultValue = QString()) const { return m_values.value(name, defaultValue); }
    QStringList keys() const { return m_values.keys(); }
    QStringList toStringList() const {
        QStringList list;
        for (auto it = m_values.cbegin(); it != m_values.cend(); ++it) list << (it.key() + QLatin1Char('=') + it.value());
        return list;
    }
    bool isEmpty() const { return m_values.isEmpty(); }
    void clear() { m_values.clear(); }
    bool operator==(const QProcessEnvironment& other) const { return m_values == other.m_values; }
    bool operator!=(const QProcessEnvironment& other) const { return m_values != other.m_values; }

private:
    QHash<QString, QString> m_values;
};

class QProcess : public QObject
{
    Q_OBJECT
public:
    enum ProcessError { FailedToStart, Crashed, Timedout, ReadError, WriteError, UnknownError };
    enum ProcessState { NotRunning, Starting, Running };
    enum ProcessChannel { StandardOutput, StandardError };
    enum ProcessChannelMode {
        SeparateChannels,
        MergedChannels,
        ForwardedChannels,
        ForwardedOutputChannel,
        ForwardedErrorChannel
    };
    enum ExitStatus { NormalExit, CrashExit };

    explicit QProcess(QObject* parent = nullptr) : QObject(parent) {}
    ~QProcess() override = default;

    void start(const QString& program, const QStringList& arguments = {},
               QIODeviceBase::OpenMode = QIODeviceBase::ReadWrite) {
        m_program = program;
        m_arguments = arguments;
        fail();
    }
    void start(QIODeviceBase::OpenMode = QIODeviceBase::ReadWrite) { fail(); }
    bool startDetached(qint64* = nullptr) { return false; }
    static bool startDetached(const QString&, const QStringList& = {}, const QString& = QString(),
                              qint64* = nullptr) {
        return false;
    }
    static int execute(const QString&, const QStringList& = {}) { return -1; }

    QString program() const { return m_program; }
    void setProgram(const QString& program) { m_program = program; }
    QStringList arguments() const { return m_arguments; }
    void setArguments(const QStringList& arguments) { m_arguments = arguments; }
    void setProcessChannelMode(ProcessChannelMode) {}
    void setChildProcessModifier(const std::function<void()>&) {}
    void closeWriteChannel() {}
    void setWorkingDirectory(const QString&) {}
    void setProcessEnvironment(const QProcessEnvironment&) {}
    QProcessEnvironment processEnvironment() const { return QProcessEnvironment(); }

    ProcessError error() const { return m_error; }
    ProcessState state() const { return NotRunning; }
    qint64 processId() const { return 0; }
    QString errorString() const { return m_errorString; }
    int exitCode() const { return 0; }
    ExitStatus exitStatus() const { return CrashExit; }
    bool waitForStarted(int = 30000) { return false; }
    bool waitForFinished(int = 30000) { return true; }
    QByteArray readAll() { return QByteArray(); }
    QByteArray readAllStandardOutput() { return QByteArray(); }
    QByteArray readAllStandardError() { return QByteArray(); }
    QByteArray readLine(qint64 = 0) { return QByteArray(); }
    bool canReadLine() const { return false; }
    void terminate() {}
    void kill() {}
    void setStandardInputFile(const QString&) {}
    void setStandardOutputFile(const QString&, QIODeviceBase::OpenMode = QIODeviceBase::Truncate) {}
    void setStandardErrorFile(const QString&, QIODeviceBase::OpenMode = QIODeviceBase::Truncate) {}
    void setReadChannel(ProcessChannel) {}
    qint64 write(const QByteArray&) { return -1; }
    qint64 write(const char*, qint64 = -1) { return -1; }
    qint64 bytesAvailable() const { return 0; }
    bool waitForReadyRead(int = 30000) { return false; }
    bool waitForBytesWritten(int = 30000) { return false; }
    static QString nullDevice() { return QStringLiteral("/dev/null"); }
    static QStringList systemEnvironment() { return QStringList(); }
    static QStringList splitCommand(QStringView) { return QStringList(); }

Q_SIGNALS:
    void started();
    void finished(int exitCode, QProcess::ExitStatus exitStatus = NormalExit);
    void errorOccurred(QProcess::ProcessError error);
    void stateChanged(QProcess::ProcessState state);
    void readyReadStandardOutput();
    void readyReadStandardError();

private:
    void fail() {
        m_error = FailedToStart;
        m_errorString = QStringLiteral("QProcess is not supported in the wasm build");
        QTimer::singleShot(0, this, [this] { emit errorOccurred(m_error); });
    }
    QString m_program;
    QStringList m_arguments;
    ProcessError m_error = UnknownError;
    QString m_errorString;
};

QT_END_NAMESPACE
