// This file is part of Kaiju Editor, a fork of Kame Editor.
// Kaiju Editor is free software under the GNU GPL v3 or later.

#include <QtWidgets>
#include <QNetworkReply>
#include <QRegularExpression>

#include "webthemes.h"
#include "../kamewidget.h"

QList<QUrl> WebThemes::sources(const QString &input) {
    QString text = input.trimmed();
    QRegularExpressionMatch match;
    static const QRegularExpression quick("^T([0-9a-f]{1,12})$", QRegularExpression::CaseInsensitiveOption);
    static const QRegularExpression themezer("themezer\\.net/3ds/themes/(?:[^?#]*-)?([0-9a-f]{1,12})/?(?:[?#].*)?$", QRegularExpression::CaseInsensitiveOption);
    static const QRegularExpression plaza("(?:themeplaza\\.(?:art|eu)/(?:[a-z]+/)*|^#?)(\\d{1,7})/?$", QRegularExpression::CaseInsensitiveOption);
    match = quick.match(text);
    if (!match.hasMatch()) {
        match = themezer.match(text);
    }
    if (match.hasMatch()) {
        return {QUrl("https://api.themezer.net/3ds/themes/" + match.captured(1).toUpper() + "/download")};
    }
    match = plaza.match(text);
    if (match.hasMatch()) {
        // Theme Plaza is read from the Wayback Machine's copies.
        QString wayback = "https://web.archive.org/web/2026id_/";
        return {QUrl(wayback + "https://themeplaza.art/download/" + match.captured(1)),
                QUrl(wayback + "https://themeplaza.eu/download/" + match.captured(1))};
    }
    QUrl url(text);
    if (url.isValid() && url.scheme() == "https" && !url.host().isEmpty()) {
        return {url};
    }
    return {};
}

WebThemes::WebThemes(KameWidget *window) : QDialog(window), _window(window) {
    setWindowTitle(tr("Open from the Web"));
    setMinimumWidth(460);
    QLabel *hint = new QLabel(tr("Enter a Themezer quick ID (like T1A20D) or theme link, a Theme Plaza number or link, "
                                 "or a direct https link to a theme ZIP."));
    hint->setWordWrap(true);
    _input = new QLineEdit();
    _status = new QLabel();
    _status->setWordWrap(true);
    QDialogButtonBox *buttons = new QDialogButtonBox(QDialogButtonBox::Cancel);
    _open = buttons->addButton(tr("Download and Open"), QDialogButtonBox::AcceptRole);
    _open->setDefault(true);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    connect(_open, &QPushButton::clicked, this, &WebThemes::start);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(hint);
    layout->addWidget(_input);
    layout->addWidget(_status);
    layout->addWidget(buttons);
}

void WebThemes::start() {
    QList<QUrl> urls = sources(_input->text());
    if (urls.isEmpty()) {
        _status->setText(tr("That does not look like a theme ID or link."));
        return;
    }
    _open->setEnabled(false);
    _status->setText(tr("Downloading..."));
    fetch(urls);
}

void WebThemes::fetch(QList<QUrl> urls) {
    QNetworkRequest request(urls.takeFirst());
    request.setHeader(QNetworkRequest::UserAgentHeader, "KaijuEditor");
    request.setTransferTimeout(60000);
    QNetworkReply *reply = _network.get(request);
    connect(reply, &QNetworkReply::downloadProgress, this, [this, reply](qint64 received, qint64) {
        _status->setText(tr("Downloading... %1 KB").arg(received / 1024));
        if (received > 64 * 1024 * 1024) {
            reply->abort();
        }
    });
    connect(reply, &QNetworkReply::finished, this, [this, reply, urls]() {
        reply->deleteLater();
        QByteArray data = reply->error() == QNetworkReply::NoError ? reply->readAll() : QByteArray();
        // An error page is not a theme: only a ZIP counts.
        if (!data.startsWith("PK")) {
            if (!urls.isEmpty()) {
                fetch(urls);
                return;
            }
            _open->setEnabled(true);
            _status->setText(tr("No theme could be downloaded. %1").arg(reply->error() == QNetworkReply::NoError ? QString() : reply->errorString()));
            return;
        }
        QString folder = QSettings().value("import/tmp").toString() + "/web";
        QDir().mkpath(folder);
        QString path = folder + "/web-" + QString::number(QDateTime::currentSecsSinceEpoch()) + ".zip";
        QFile file(path);
        if (!file.open(QIODevice::WriteOnly) || file.write(data) != data.size()) {
            _open->setEnabled(true);
            _status->setText(tr("The download could not be saved."));
            return;
        }
        file.close();
        accept();
        KameWidget *window = _window;
        QTimer::singleShot(0, window, [window, path]() { window->openAny(path); });
    });
}
