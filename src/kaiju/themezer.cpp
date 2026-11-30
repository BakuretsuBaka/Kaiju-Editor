// This file is part of Kaiju Editor, a fork of Kame Editor.
// Kaiju Editor is free software under the GNU GPL v3 or later.

#include <QtCore>
#include <QHttpMultiPart>
#include <QNetworkReply>
#include <QTcpSocket>
#include <QUrlQuery>

#include "themezer.h"
#include "credentials.h"

// Kaiju signs in with the app registration of Umami 3DS Theme Editor, so Themezer's
// permission page names that app.
static const char *CLIENT_ID = "umami-theme-editor";
static const char *SCOPES = "profile:read content:read content:write";

static QString randomString() {
    QByteArray bytes(32, 0);
    for (char &byte : bytes) {
        byte = static_cast<char>(QRandomGenerator::system()->bounded(256));
    }
    return bytes.toBase64(QByteArray::Base64UrlEncoding | QByteArray::OmitTrailingEquals);
}

static QNetworkRequest request(const QUrl &url) {
    QNetworkRequest r(url);
    r.setHeader(QNetworkRequest::UserAgentHeader, "KaijuEditor");
    r.setTransferTimeout(180000);
    return r;
}

static QByteArray form(const QList<QPair<QString, QString>> &fields) {
    QByteArray body;
    for (const auto &field : fields) {
        body += (body.isEmpty() ? "" : "&") + QUrl::toPercentEncoding(field.first) + "=" + QUrl::toPercentEncoding(field.second);
    }
    return body;
}

Themezer *Themezer::shared() {
    static Themezer *instance = new Themezer(QCoreApplication::instance());
    return instance;
}

Themezer::Themezer(QObject *parent) : QObject(parent) {
    connect(&_server, &QTcpServer::newConnection, this, &Themezer::handleRedirect);
}

QUrl Themezer::startSignIn(Done done) {
    cancelSignIn();
    if (!_server.listen(QHostAddress::LocalHost, 0)) {
        done(_server.errorString());
        return QUrl();
    }
    _signInDone = done;
    _verifier = randomString();
    _state = randomString();
    _redirect = "http://127.0.0.1:" + QString::number(_server.serverPort()) + "/callback";
    QString challenge = QCryptographicHash::hash(_verifier.toLatin1(), QCryptographicHash::Sha256)
        .toBase64(QByteArray::Base64UrlEncoding | QByteArray::OmitTrailingEquals);
    return QUrl::fromEncoded(siteBase.toLatin1() + "/oauth/authorize?" + form({{"response_type", "code"}, {"client_id", CLIENT_ID},
        {"redirect_uri", _redirect}, {"scope", SCOPES}, {"state", _state}, {"code_challenge", challenge}, {"code_challenge_method", "S256"}}));
}

void Themezer::cancelSignIn() {
    _server.close();
    _signInDone = nullptr;
}

// The browser returns to this computer with the authorization code.
void Themezer::handleRedirect() {
    while (QTcpSocket *socket = _server.nextPendingConnection()) {
        connect(socket, &QTcpSocket::disconnected, socket, &QObject::deleteLater);
        connect(socket, &QTcpSocket::readyRead, this, [this, socket]() {
            if (!socket->canReadLine()) {
                if (socket->bytesAvailable() > 8192) {
                    socket->abort();
                }
                return;
            }
            const QList<QByteArray> parts = socket->readLine(8192).split(' ');
            QUrl target = QUrl::fromEncoded("http://127.0.0.1" + (parts.size() > 1 ? parts[1] : QByteArray("/")));
            QUrlQuery query(target);
            // Anything without our one-time state value is ignored.
            bool ours = parts.value(0) == "GET" && target.path() == "/callback" && !_state.isEmpty()
                && query.queryItemValue("state", QUrl::FullyDecoded) == _state;
            QString code = query.queryItemValue("code", QUrl::FullyDecoded);
            QByteArray text = !ours ? "Not found" : !code.isEmpty() ? "Signed in. You can close this tab and return to Kaiju Editor."
                : "Sign-in was cancelled. You can close this tab.";
            socket->write(QByteArray(ours ? "HTTP/1.1 200 OK" : "HTTP/1.1 404 Not Found")
                + "\r\nContent-Type: text/plain; charset=utf-8\r\nContent-Length: " + QByteArray::number(text.size())
                + "\r\nConnection: close\r\n\r\n" + text);
            socket->disconnectFromHost();
            if (!ours) {
                return;
            }
            Done done = _signInDone;
            _state.clear();
            cancelSignIn();
            if (!done) {
                return;
            }
            if (code.isEmpty()) {
                done(tr("Themezer did not allow the sign-in."));
                return;
            }
            QNetworkRequest r = request(QUrl(apiBase + "/oauth/token"));
            r.setHeader(QNetworkRequest::ContentTypeHeader, "application/x-www-form-urlencoded");
            QNetworkReply *reply = _network.post(r, form({{"grant_type", "authorization_code"}, {"code", code},
                {"client_id", CLIENT_ID}, {"redirect_uri", _redirect}, {"code_verifier", _verifier}}));
            connect(reply, &QNetworkReply::finished, this, [this, reply, done]() {
                reply->deleteLater();
                QJsonObject json = QJsonDocument::fromJson(reply->readAll()).object();
                QString token = json.value("access_token").toString();
                if (token.isEmpty()) {
                    QString why = json.value("error_description").toString(reply->errorString());
                    done(tr("Themezer refused the sign-in: %1").arg(why));
                    return;
                }
                useToken(token, true, done);
            });
        });
    }
}

void Themezer::useToken(const QString &token, bool keep, Done done) {
    _token = token;
    graphql("{ auth { me { username uuid } } }", QJsonObject(), [this, token, keep, done](const QJsonObject &data, const QString &error, const QString &code) {
        QJsonObject me = data.value("auth").toObject().value("me").toObject();
        _username = me.value("username").toString();
        _userId = me.value("uuid").toString();
        if (_username.isEmpty()) {
            _token.clear();
            // A rejected token is useless; keep it through network trouble.
            if (code == "NOT_AUTHENTICATED") {
                Credentials::remove();
            }
            done(error.isEmpty() ? tr("Themezer did not accept the sign-in.") : error);
            return;
        }
        // Only the real service's token is worth keeping.
        if (keep && apiBase.startsWith("https://")) {
            Credentials::save(token);
        }
        done(QString());
    });
}

void Themezer::restore(Done done) {
    if (signedIn()) {
        done(QString());
        return;
    }
    // The kept sign-in is only ever sent over an encrypted connection.
    QString token = apiBase.startsWith("https://") ? Credentials::load() : QString();
    if (token.isEmpty()) {
        done(QString());
        return;
    }
    useToken(token, false, done);
}

void Themezer::signOut() {
    if (!_token.isEmpty()) {
        QNetworkRequest r = request(QUrl(apiBase + "/oauth/revoke"));
        r.setHeader(QNetworkRequest::ContentTypeHeader, "application/x-www-form-urlencoded");
        QNetworkReply *reply = _network.post(r, form({{"token", _token}}));
        connect(reply, &QNetworkReply::finished, reply, &QObject::deleteLater);
    }
    _token.clear();
    _username.clear();
    _userId.clear();
    Credentials::remove();
}

void Themezer::readAnswer(QNetworkReply *reply, Answer done) {
    connect(reply, &QNetworkReply::finished, this, [reply, done]() {
        reply->deleteLater();
        QJsonObject json = QJsonDocument::fromJson(reply->readAll()).object();
        QJsonObject first = json.value("errors").toArray().first().toObject();
        QString error = first.value("message").toString();
        QString code = first.value("extensions").toObject().value("code").toString();
        if (error.isEmpty() && !json.contains("data")) {
            error = reply->error() != QNetworkReply::NoError ? reply->errorString() : tr("Themezer sent an unreadable answer.");
        }
        done(json.value("data").toObject(), error, code);
    });
}

void Themezer::graphql(const QString &query, const QJsonObject &variables, Answer done, bool signIn) {
    QNetworkRequest r = request(QUrl(apiBase + "/graphql"));
    r.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    if (signIn && !_token.isEmpty()) {
        r.setRawHeader("Authorization", "Bearer " + _token.toLatin1());
    }
    QJsonObject body;
    body["query"] = query;
    body["variables"] = variables;
    const bool signedRequest = signIn && !_token.isEmpty();
    readAnswer(_network.post(r, QJsonDocument(body).toJson(QJsonDocument::Compact)),
        [this, done, signedRequest](const QJsonObject &data, const QString &error, const QString &code) {
            // A revoked token signs out here too.
            if (signedRequest && code == "NOT_AUTHENTICATED" && !_username.isEmpty()) {
                _token.clear();
                _username.clear();
                _userId.clear();
                Credentials::remove();
            }
            done(data, error, code);
        });
}

void Themezer::search(const QString &text, Search kind, std::function<void(const QList<Theme> &, const QString &)> done) {
    search(text, kind, done, false);
}

void Themezer::search(const QString &text, Search kind, std::function<void(const QList<Theme> &, const QString &)> done, bool asVisitor) {
    static const char *filters[] = {"", "hasBgm:true, ", "hasCustomFolderModel:true, ", "hasCustomGamecardIcon:true, ", "hasCustomSfx:true, "};
    QString query = QString("query($q:String){ threeDs { theme { themes(query:$q, %1paginationArgs:{limit:50}) "
        "{ nodes { hexId name pageUrl bgmInfo bgmPreviewUrl topImageUrl bottomImageUrl folderClosedUrl folderOpenUrl "
        "iconBorderLargeUrl iconBorderSmallUrl creator { username } } } } } }").arg(filters[kind]);
    QJsonObject variables;
    variables["q"] = text;
    graphql(query, variables, [this, done, kind, text, asVisitor](const QJsonObject &data, const QString &error, const QString &code) {
        // A sign-in that may not read still lets everyone search as a visitor. Only once: a
        // visitor search that fails the same way reports its error instead of trying again.
        if (!asVisitor && !_token.isEmpty() && (code == "FORBIDDEN" || error.contains("scope", Qt::CaseInsensitive))) {
            search(text, kind, done, true);
            return;
        }
        QList<Theme> themes;
        const QJsonArray nodes = data["threeDs"]["theme"]["themes"]["nodes"].toArray();
        for (const QJsonValue &value : nodes) {
            const QJsonObject n = value.toObject();
            Theme theme;
            theme.hexId = n["hexId"].toString();
            theme.name = n["name"].toString();
            theme.creator = n["creator"]["username"].toString();
            theme.bgmInfo = n["bgmInfo"].toString().trimmed();
            theme.bgmPreviewUrl = n["bgmPreviewUrl"].toString();
            static const char *pictures[][2] = {{"topImageUrl", "bottomImageUrl"}, {nullptr, nullptr},
                {"folderClosedUrl", "folderOpenUrl"}, {"iconBorderLargeUrl", "iconBorderSmallUrl"}, {nullptr, nullptr}};
            for (const char *field : pictures[kind]) {
                if (field != nullptr && !n[field].toString().isEmpty()) {
                    theme.imageUrls << n[field].toString();
                }
            }
            theme.pageUrl = n["pageUrl"].toString();
            // Themezer's icon and folder markers are broad; a picture exists only when the texture does.
            if ((kind == FOLDERS || kind == ICONS) && theme.imageUrls.isEmpty()) {
                continue;
            }
            themes << theme;
        }
        done(themes, error);
    }, !asVisitor);
}

void Themezer::findOwn(const QString &name, std::function<void(const QStringList &, const QString &)> done) {
    QJsonObject variables;
    variables["q"] = name.trimmed();
    variables["u"] = QJsonArray{_userId};
    graphql("query($q:String,$u:[UUID!]){ threeDs { theme { themes(query:$q, creatorUuids:$u, paginationArgs:{limit:50}) { nodes { hexId name } } } } }",
        variables, [done, name](const QJsonObject &data, const QString &error, const QString &) {
            QStringList ids;
            const QJsonArray nodes = data["threeDs"]["theme"]["themes"]["nodes"].toArray();
            for (const QJsonValue &value : nodes) {
                if (value["name"].toString().trimmed().compare(name.trimmed(), Qt::CaseInsensitive) == 0) {
                    ids << value["hexId"].toString();
                }
            }
            done(ids, error);
        });
}

void Themezer::upload(const Upload &theme, const QString &replaceId, std::function<void(const QString &, const QString &)> done) {
    if (!signedIn()) {
        done(QString(), tr("Sign in first."));
        return;
    }
    const bool replace = !replaceId.isEmpty();
    QJsonObject d;
    d["name"] = theme.name;
    d["description"] = theme.description.trimmed().isEmpty() ? QJsonValue() : QJsonValue(theme.description);
    d["tags"] = QJsonArray::fromStringList(theme.tags);
    d["isPrivate"] = theme.isPrivate;
    d["isNSFW"] = theme.isNsfw;
    d["hasAIGeneratedImages"] = theme.hasAiImages;
    d["externalEditor"] = true;
    d["body"] = QJsonValue();
    d["preview"] = QJsonValue();
    d["icon"] = QJsonValue();
    QList<QPair<QString, QPair<QString, QByteArray>>> files = {
        {"variables.d.body", {"body_LZ.bin", theme.body}}, {"variables.d.preview", {"preview.png", theme.preview}},
        {"variables.d.icon", {"icon.png", theme.icon}}};
    if (!theme.bgm.isEmpty()) {
        d["bgm"] = QJsonValue();
        d["bgmInfo"] = theme.bgmInfo;
        files.append({"variables.d.bgm", {"bgm.bcstm", theme.bgm}});
    } else if (replace) {
        d["bgm"] = QJsonValue();
        d["bgmInfo"] = QJsonValue();
    }
    QJsonObject variables;
    variables["d"] = d;
    if (replace) {
        variables["h"] = replaceId;
    }
    QJsonObject operations;
    operations["query"] = replace
        ? "mutation($h:Hexadecimal!,$d:UpdateThreeDsThemeDataInput!){ threeDs { theme { updateTheme(hexId:$h, data:$d) { hexId name pageUrl } } } }"
        : "mutation($d:CreateThreeDsThemeDataInput!){ threeDs { theme { createTheme(data:$d) { hexId name pageUrl } } } }";
    operations["variables"] = variables;

    // The GraphQL multipart request format.
    QHttpMultiPart *multi = new QHttpMultiPart(QHttpMultiPart::FormDataType);
    auto part = [multi](const QString &disposition, const QByteArray &data, const QByteArray &type) {
        QHttpPart p;
        p.setHeader(QNetworkRequest::ContentDispositionHeader, disposition);
        if (!type.isEmpty()) {
            p.setHeader(QNetworkRequest::ContentTypeHeader, type);
        }
        p.setBody(data);
        multi->append(p);
    };
    QJsonObject map;
    for (int i = 0; i < files.size(); i++) {
        map[QString::number(i)] = QJsonArray{files[i].first};
    }
    part("form-data; name=\"operations\"", QJsonDocument(operations).toJson(QJsonDocument::Compact), QByteArray());
    part("form-data; name=\"map\"", QJsonDocument(map).toJson(QJsonDocument::Compact), QByteArray());
    for (int i = 0; i < files.size(); i++) {
        part(QString("form-data; name=\"%1\"; filename=\"%2\"").arg(i).arg(files[i].second.first), files[i].second.second, "application/octet-stream");
    }
    QNetworkRequest r = request(QUrl(apiBase + "/graphql"));
    r.setRawHeader("Authorization", "Bearer " + _token.toLatin1());
    // Required for uploads to pass the server's cross-site protection.
    r.setRawHeader("apollo-require-preflight", "true");
    QNetworkReply *reply = _network.post(r, multi);
    multi->setParent(reply);
    readAnswer(reply, [done, replace](const QJsonObject &data, const QString &error, const QString &) {
        QString page = data["threeDs"]["theme"][replace ? "updateTheme" : "createTheme"]["pageUrl"].toString();
        done(page, page.isEmpty() && error.isEmpty() ? tr("Themezer did not return the new theme.") : error);
    });
}

void Themezer::remoteInstall(const QString &name, const QByteArray &zip, std::function<void(const QString &, const QString &, const QString &)> done) {
    QString md5 = QCryptographicHash::hash(zip, QCryptographicHash::Md5).toBase64();
    QJsonObject d;
    d["name"] = name.trimmed().isEmpty() ? QString("Theme") : name.trimmed();
    d["declaredAuthor"] = signedIn() ? _username : QString("Themezer");
    d["expectedContentLength"] = static_cast<int>(zip.size());
    d["expectedContentMd5"] = md5;
    QJsonObject variables;
    variables["d"] = d;
    graphql("mutation($d:InitializeRemoteInstallThreeDsThemeData!){ threeDs { theme { initializeRemoteInstallTheme(data:$d) "
            "{ uuid uploadUrl uploadContentType uploadContentMd5 } } } }", variables,
        [this, zip, md5, done](const QJsonObject &data, const QString &error, const QString &) {
            QJsonValue started = data["threeDs"]["theme"]["initializeRemoteInstallTheme"];
            QString uuid = started["uuid"].toString();
            QUrl target(started["uploadUrl"].toString());
            if (uuid.isEmpty() || (target.scheme() != "https" && !apiBase.startsWith("http://127.0.0.1"))) {
                done(QString(), QString(), error.isEmpty() ? tr("Themezer did not start the install.") : error);
                return;
            }
            // The file goes straight to Themezer's storage, without the sign-in.
            QNetworkRequest r = request(target);
            r.setHeader(QNetworkRequest::ContentTypeHeader, started["uploadContentType"].toString("application/zip"));
            r.setRawHeader("Content-MD5", started["uploadContentMd5"].toString(md5).toLatin1());
            QNetworkReply *reply = _network.put(r, zip);
            connect(reply, &QNetworkReply::finished, this, [this, reply, uuid, done]() {
                reply->deleteLater();
                if (reply->error() != QNetworkReply::NoError) {
                    done(QString(), QString(), tr("The upload was refused: %1").arg(reply->errorString()));
                    return;
                }
                QJsonObject variables;
                variables["u"] = uuid;
                graphql("mutation($u:UUID!){ threeDs { theme { completeRemoteInstallTheme(uuid:$u) { uuid code quickId downloadUrl } } } }",
                    variables, [done](const QJsonObject &data, const QString &error, const QString &) {
                        QJsonValue result = data["threeDs"]["theme"]["completeRemoteInstallTheme"];
                        QString url = result["downloadUrl"].toString();
                        done(url, result["code"].toString(), url.isEmpty() && error.isEmpty() ? tr("Themezer did not finish the install.") : error);
                    });
            });
        });
}

QUrl Themezer::themeDownloadUrl(const QString &hexId) const {
    return QUrl(apiBase + "/3ds/themes/" + QString::fromLatin1(QUrl::toPercentEncoding(hexId)) + "/download");
}

void Themezer::download(const QUrl &url, std::function<void(const QByteArray &, const QString &)> done, int redirects) {
    QNetworkRequest r = request(url);
    r.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::ManualRedirectPolicy);
    // The sign-in is only ever sent to the API itself, never to wherever it redirects.
    if (!_token.isEmpty() && url.toString().startsWith(apiBase + "/")) {
        r.setRawHeader("Authorization", "Bearer " + _token.toLatin1());
    }
    QNetworkReply *reply = _network.get(r);
    connect(reply, &QNetworkReply::downloadProgress, reply, [reply](qint64 received, qint64) {
        if (received > 64 * 1024 * 1024) {
            reply->abort();
        }
    });
    connect(reply, &QNetworkReply::finished, this, [this, reply, url, done, redirects]() {
        reply->deleteLater();
        QUrl next = reply->attribute(QNetworkRequest::RedirectionTargetAttribute).toUrl();
        if (next.isValid()) {
            next = url.resolved(next);
            if (redirects > 0 && (next.scheme() == "https" || next.scheme() == url.scheme())) {
                download(next, done, redirects - 1);
            } else {
                done(QByteArray(), tr("The download was redirected somewhere unsafe."));
            }
            return;
        }
        if (reply->error() != QNetworkReply::NoError) {
            done(QByteArray(), reply->errorString());
            return;
        }
        done(reply->readAll(), QString());
    });
}
