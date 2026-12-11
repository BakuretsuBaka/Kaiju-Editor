// This file is part of Kaiju Editor, a fork of Kame Editor.
// Kaiju Editor is free software under the GNU GPL v3 or later.

#ifndef DISCORDPRESENCE_H
#define DISCORDPRESENCE_H

#include <QByteArray>
#include <QJsonObject>
#include <QLocalSocket>
#include <QObject>
#include <QTimer>

// Shows what Kaiju Editor is doing as the user's Discord activity ("Rich Presence").
// Talks to the running Discord client over its local IPC socket, so it needs no extra
// library. Without Discord running it quietly retries every so often.
class DiscordPresence : public QObject {
    Q_OBJECT
    public:
        explicit DiscordPresence(QObject *parent = nullptr);
        ~DiscordPresence();

        // Turning it off clears the activity and disconnects.
        void setEnabled(bool enabled);
        bool isEnabled() const { return _enabled; }
        // path: the open theme, empty for an unsaved one.
        void setTheme(const QString &path, bool modified);

        // One IPC frame: opcode and payload length (little endian), then the JSON.
        static QByteArray frame(qint32 opcode, const QJsonObject &payload);
        // The activity shown for a theme.
        static QJsonObject activity(const QString &path, bool modified, qint64 startedAt);
        // Candidate socket names or paths for the Discord client, in order of preference.
        static QStringList socketCandidates();

    private slots:
        void connectToDiscord();
        void onConnected();
        void onReadyRead();
        void onDisconnected();

    private:
        void send(qint32 opcode, const QJsonObject &payload);
        void sendActivity();
        void scheduleRetry();

        QLocalSocket _socket;
        QTimer _retry;
        QByteArray _buffer;
        QStringList _candidates;
        int _candidate = 0;
        bool _enabled = false;
        bool _ready = false;
        bool _wasConnected = false;
        QString _path;
        bool _modified = false;
        qint64 _startedAt;
};

#endif // DISCORDPRESENCE_H
