// This file is part of Kaiju Editor, a fork of Kame Editor.
// Kaiju Editor is free software under the GNU GPL v3 or later.

#include "discordpresence.h"

#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QFileInfo>
#include <QJsonDocument>
#include <QUuid>

namespace {
    // The Discord application that owns the activity (public, not a secret).
    const char *CLIENT_ID = "1581066808960622684";
    const qint32 OP_HANDSHAKE = 0;
    const qint32 OP_FRAME = 1;
    const qint32 OP_CLOSE = 2;
    const qint32 OP_PING = 3;
    const qint32 OP_PONG = 4;
    const int RETRY_MS = 15000;
    // Keeps a hostile or broken peer from making us buffer without end.
    const int MAX_PAYLOAD = 1 << 20;
}

DiscordPresence::DiscordPresence(QObject *parent) : QObject(parent), _startedAt(QDateTime::currentSecsSinceEpoch()) {
    _retry.setSingleShot(true);
    connect(&_retry, &QTimer::timeout, this, &DiscordPresence::connectToDiscord);
    connect(&_socket, &QLocalSocket::connected, this, &DiscordPresence::onConnected);
    connect(&_socket, &QLocalSocket::readyRead, this, &DiscordPresence::onReadyRead);
    connect(&_socket, &QLocalSocket::disconnected, this, &DiscordPresence::onDisconnected);
    connect(&_socket, &QLocalSocket::errorOccurred, this, [this]() {
        // A connection that was up reports its end through disconnected() instead.
        if (!_wasConnected && _socket.state() == QLocalSocket::UnconnectedState) {
            onDisconnected();
        }
    });
}

DiscordPresence::~DiscordPresence() {
    // The activity disappears on its own when the connection closes.
    _enabled = false;
    _socket.abort();
}

QStringList DiscordPresence::socketCandidates() {
    QStringList names;
#ifdef Q_OS_WIN
    for (int i = 0; i < 10; i++) {
        names << QString("discord-ipc-%1").arg(i);
    }
#else
    QStringList folders;
    for (const char *variable : {"XDG_RUNTIME_DIR", "TMPDIR", "TMP", "TEMP"}) {
        const QString value = qEnvironmentVariable(variable);
        if (!value.isEmpty()) {
            folders << value;
        }
    }
    folders << "/tmp";
    QStringList subfolders = {"", "/snap.discord", "/app/com.discordapp.Discord"};
    folders.removeDuplicates();
    for (const QString &folder : folders) {
        for (const QString &sub : subfolders) {
            for (int i = 0; i < 10; i++) {
                names << QDir::cleanPath(QString("%1%2/discord-ipc-%3").arg(folder, sub).arg(i));
            }
        }
    }
#endif
    return names;
}

QByteArray DiscordPresence::frame(qint32 opcode, const QJsonObject &payload) {
    const QByteArray json = QJsonDocument(payload).toJson(QJsonDocument::Compact);
    QByteArray data;
    data.reserve(8 + json.size());
    for (qint32 value : {opcode, qint32(json.size())}) {
        for (int shift = 0; shift < 32; shift += 8) {
            data.append(char((value >> shift) & 0xff));
        }
    }
    return data + json;
}

QJsonObject DiscordPresence::activity(const QString &path, bool modified, qint64 startedAt) {
    QJsonObject activity;
    activity["details"] = path.isEmpty() ? QStringLiteral("Editing a new theme")
                                         : QStringLiteral("Editing %1").arg(QFileInfo(path).completeBaseName());
    activity["state"] = modified ? QStringLiteral("Unsaved changes") : QStringLiteral("Making a 3DS theme");
    activity["timestamps"] = QJsonObject{{"start", startedAt}};
    return activity;
}

void DiscordPresence::setEnabled(bool enabled) {
    if (enabled == _enabled) {
        return;
    }
    _enabled = enabled;
    _retry.stop();
    if (enabled) {
        connectToDiscord();
    } else {
        _ready = false;
        _socket.abort();
    }
}

void DiscordPresence::setTheme(const QString &path, bool modified) {
    if (path == _path && modified == _modified) {
        return;
    }
    _path = path;
    _modified = modified;
    sendActivity();
}

void DiscordPresence::connectToDiscord() {
    if (!_enabled || _socket.state() != QLocalSocket::UnconnectedState) {
        return;
    }
    if (_candidates.isEmpty()) {
        _candidates = socketCandidates();
        _candidate = 0;
    }
    if (_candidate >= _candidates.size()) {
        _candidates.clear();
        scheduleRetry();
        return;
    }
    _buffer.clear();
    _socket.connectToServer(_candidates.at(_candidate++));
}

void DiscordPresence::onConnected() {
    _wasConnected = true;
    _candidates.clear();
    send(OP_HANDSHAKE, QJsonObject{{"v", 1}, {"client_id", QString::fromLatin1(CLIENT_ID)}});
}

void DiscordPresence::onReadyRead() {
    _buffer += _socket.readAll();
    while (_buffer.size() >= 8) {
        auto read = [this](int offset) {
            quint32 value = 0;
            for (int i = 3; i >= 0; i--) {
                value = (value << 8) | quint8(_buffer.at(offset + i));
            }
            return value;
        };
        const quint32 opcode = read(0);
        const quint32 length = read(4);
        if (length > quint32(MAX_PAYLOAD)) {
            _socket.abort();
            return;
        }
        if (_buffer.size() < int(8 + length)) {
            return;
        }
        const QJsonObject message = QJsonDocument::fromJson(_buffer.mid(8, length)).object();
        _buffer.remove(0, 8 + length);
        if (opcode == OP_PING) {
            send(OP_PONG, message);
        } else if (opcode == OP_CLOSE) {
            _socket.abort();
            return;
        } else if (opcode == OP_FRAME && message.value("evt").toString() == "READY") {
            _ready = true;
            sendActivity();
        }
    }
}

void DiscordPresence::onDisconnected() {
    _ready = false;
    _wasConnected = false;
    if (!_enabled) {
        return;
    }
    // Not found at this address: try the next one soon, or wait before starting over.
    if (!_candidates.isEmpty() && _candidate < _candidates.size()) {
        QTimer::singleShot(0, this, &DiscordPresence::connectToDiscord);
    } else {
        _candidates.clear();
        scheduleRetry();
    }
}

void DiscordPresence::scheduleRetry() {
    if (_enabled) {
        _retry.start(RETRY_MS);
    }
}

void DiscordPresence::send(qint32 opcode, const QJsonObject &payload) {
    if (_socket.state() == QLocalSocket::ConnectedState) {
        _socket.write(frame(opcode, payload));
    }
}

void DiscordPresence::sendActivity() {
    if (!_ready) {
        return;
    }
    QJsonObject args{{"pid", qint64(QCoreApplication::applicationPid())}, {"activity", activity(_path, _modified, _startedAt)}};
    send(OP_FRAME, QJsonObject{{"cmd", "SET_ACTIVITY"}, {"args", args}, {"nonce", QUuid::createUuid().toString(QUuid::WithoutBraces)}});
}
