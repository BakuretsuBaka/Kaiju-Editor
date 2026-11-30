// This file is part of Kaiju Editor, a fork of Kame Editor.
// Kaiju Editor is free software under the GNU GPL v3 or later.

#ifndef THEMEZER_H
#define THEMEZER_H

#include <QObject>
#include <QJsonObject>
#include <QNetworkAccessManager>
#include <QStringList>
#include <QTcpServer>
#include <QUrl>
#include <functional>

class QNetworkReply;

// Themezer's public GraphQL API and its OAuth sign-in (authorization code with PKCE).
class Themezer : public QObject {
    Q_OBJECT
    public:
        struct Theme {
            QString hexId;
            QString name;
            QString creator;
            QString bgmInfo;
            QString bgmPreviewUrl;
            // Pictures of what was searched for: both screens of a theme, both folder
            // textures or both file icons. Empty for music and sound effects.
            QStringList imageUrls;
            QString pageUrl;
        };
        struct Upload {
            QString name;
            QString description;
            QStringList tags;
            bool isPrivate = true;
            bool isNsfw = false;
            bool hasAiImages = false;
            QByteArray body;
            QByteArray preview;
            QByteArray icon;
            QByteArray bgm;
            QString bgmInfo;
        };
        enum Search { ALL, MUSIC, FOLDERS, ICONS, SOUNDS };
        typedef std::function<void(const QString &error)> Done;

        static Themezer *shared();
        explicit Themezer(QObject *parent = nullptr);

        // Overridden by tests; the real service otherwise.
        QString apiBase = "https://api.themezer.net";
        QString siteBase = "https://themezer.net";

        QString username() const { return _username; }
        bool signedIn() const { return !_token.isEmpty(); }

        // The address to open for signing in; done() runs once the browser comes back.
        QUrl startSignIn(Done done);
        void cancelSignIn();
        // Uses the token kept from an earlier session, if any.
        void restore(Done done);
        void signOut();

        void search(const QString &query, Search kind, std::function<void(const QList<Theme> &, const QString &error)> done);
        // Themes of the signed in user with exactly this name.
        void findOwn(const QString &name, std::function<void(const QStringList &hexIds, const QString &error)> done);
        // replaceId updates that theme instead of creating a new one.
        void upload(const Upload &theme, const QString &replaceId, std::function<void(const QString &pageUrl, const QString &error)> done);
        void remoteInstall(const QString &name, const QByteArray &zip, std::function<void(const QString &url, const QString &code, const QString &error)> done);
        void download(const QUrl &url, std::function<void(const QByteArray &data, const QString &error)> done, int redirects = 5);
        QUrl themeDownloadUrl(const QString &hexId) const;

    private:
        typedef std::function<void(const QJsonObject &data, const QString &error, const QString &code)> Answer;
        // signIn false sends the request as a visitor even while signed in.
        void graphql(const QString &query, const QJsonObject &variables, Answer done, bool signIn = true);
        void search(const QString &query, Search kind, std::function<void(const QList<Theme> &, const QString &error)> done, bool asVisitor);
        void readAnswer(QNetworkReply *reply, Answer done);
        void useToken(const QString &token, bool keep, Done done);
        void handleRedirect();

        QNetworkAccessManager _network;
        QTcpServer _server;
        QString _token;
        QString _username;
        QString _userId;
        QString _verifier;
        QString _state;
        QString _redirect;
        Done _signInDone;
};

#endif // THEMEZER_H
