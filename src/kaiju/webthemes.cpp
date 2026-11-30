// This file is part of Kaiju Editor, a fork of Kame Editor.
// Kaiju Editor is free software under the GNU GPL v3 or later.

#include <QtWidgets>
#include <QNetworkReply>
#include <QRegularExpression>

#include "webthemes.h"
#include "../dock/settingswidget.h"
#include "../kamewidget.h"
#include "../miniz.h"

// The index of archived themes: source, number and file name per line (from Umami 3DS Theme Editor).
static const QMap<QString, QString> &archiveIndex() {
    static QMap<QString, QString> index;
    if (!index.isEmpty()) {
        return index;
    }
    QFile file(":/resources/web-themes.txt.gz");
    if (!file.open(QIODevice::ReadOnly)) {
        return index;
    }
    const QByteArray packed = file.readAll();
    if (packed.size() < 18 || !packed.startsWith("\x1f\x8b")) {
        return index;
    }
    // Skip the gzip header and its optional file name.
    int start = 10;
    if (packed[3] & 8) {
        start = packed.indexOf('\0', start) + 1;
    }
    size_t length = 0;
    void *data = tinfl_decompress_mem_to_heap(packed.constData() + start, packed.size() - start - 8, &length, 0);
    if (data != nullptr) {
        const QList<QByteArray> lines = QByteArray(static_cast<char*>(data), static_cast<qsizetype>(length)).split('\n');
        for (const QByteArray &line : lines) {
            const QStringList parts = QString::fromUtf8(line).split('\t');
            if (parts.size() == 3) {
                index.insert(parts[0] + "\t" + parts[1], parts[2].trimmed());
            }
        }
        mz_free(data);
    }
    return index;
}

static QString archiveTitle(const QString &source, const QString &id, const QString &file) {
    QString name = file.section('/', -1);
    name.chop(name.size() - name.lastIndexOf('.'));
    if (source == "3dst") {
        name.remove(QRegularExpression("^\\[\\d+\\]\\s*"));
    } else if (source == "tp") {
        name.remove(QRegularExpression("\\s*\\(\\d+\\)$"));
    } else {
        name.remove(QRegularExpression("^\\d+ - "));
        name += " (" + id.left(2) + ")";
    }
    return name;
}

QList<QUrl> WebThemes::archiveSources(const QString &source, const QString &id) {
    QList<QUrl> urls;
    const QString file = archiveIndex().value(source + "\t" + id);
    if (!file.isEmpty()) {
        // The archive.org copy of Theme Plaza holds only the themes the site removed (its NSFW and
        // "sketchy" sections), which is why its folder has that name.
        const QString base = source == "3dst" ? "https://archive.org/download/3dsthem.es-archive/Themes/Themes/"
            : source == "tp" ? "https://archive.org/download/3ds-theme-plaza-archive/Theme%20Plaza%20NSFW%20Archive/"
            : "https://archive.org/download/3ds-official-themes-archive/";
        QStringList parts = file.split('/');
        for (QString &part : parts) {
            part = QString::fromLatin1(QUrl::toPercentEncoding(part));
        }
        urls << QUrl::fromEncoded((base + parts.join('/')).toLatin1());
    }
    if (source == "tp") {
        // Theme Plaza itself only answers browsers (a Cloudflare check), so its downloads come from
        // the Wayback Machine. The date picks the snapshot closest to it, so a late one means the
        // newest copy; "id_" asks for the file as it was saved, without the archive's page around it.
        const QString wayback = "https://web.archive.org/web/2026id_/";
        urls << QUrl(wayback + "https://themeplaza.art/download/" + id) << QUrl(wayback + "https://themeplaza.eu/download/" + id);
    }
    return urls;
}

QList<WebThemes::Entry> WebThemes::search(const QString &query, int perSource) {
    auto words = [](const QString &text) {
        QString plain;
        for (const QChar c : text.normalized(QString::NormalizationForm_D)) {
            if (c.category() != QChar::Mark_NonSpacing) {
                plain += c.isLetterOrNumber() ? c.toLower() : QChar(' ');
            }
        }
        return plain.simplified();
    };
    QList<Entry> found;
    const QStringList terms = words(query).split(' ', Qt::SkipEmptyParts);
    if (terms.isEmpty() || (terms.size() == 1 && terms.first().size() < 2)) {
        return found;
    }
    QMap<QString, int> counts;
    const auto &index = archiveIndex();
    for (auto it = index.cbegin(); it != index.cend(); ++it) {
        const QString source = it.key().section('\t', 0, 0);
        if (counts.value(source) >= perSource) {
            continue;
        }
        const QString id = it.key().section('\t', 1);
        const QString title = archiveTitle(source, id, it.value());
        const QString haystack = " " + words(title);
        bool all = true;
        for (const QString &term : terms) {
            all = all && haystack.contains(" " + term);
        }
        if (all) {
            counts[source]++;
            found << Entry{source, id, title};
        }
    }
    return found;
}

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
    // 3DSThem.es links, and official themes such as EU-0012.
    static const QRegularExpression themes3ds("3dsthem\\.es/\\D*?(\\d+)", QRegularExpression::CaseInsensitiveOption);
    static const QRegularExpression official("^(EU|JP|US)[\\s\\-#]*(\\d{1,4})$", QRegularExpression::CaseInsensitiveOption);
    match = official.match(text);
    if (match.hasMatch()) {
        return archiveSources("off", match.captured(1).toUpper() + "-" + match.captured(2).rightJustified(4, '0'));
    }
    match = themes3ds.match(text);
    if (match.hasMatch() && !text.contains("archive", Qt::CaseInsensitive)) {
        return archiveSources("3dst", QString::number(match.captured(1).toLongLong()));
    }
    match = plaza.match(text);
    if (match.hasMatch()) {
        // The archive.org copy if there is one, then the Wayback Machine.
        return archiveSources("tp", match.captured(1));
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
                                 "a 3DSThem.es link, an official theme such as EU-0012, or a direct https link to a theme ZIP. Or type a name to search the archives."));
    hint->setWordWrap(true);
    _input = new QLineEdit();
    _matches = new QListWidget();
    _matches->setMinimumHeight(220);
    _matches->hide();
    // Searching all archived names takes a moment, so it waits for a short pause in typing.
    QTimer *pause = new QTimer(this);
    pause->setSingleShot(true);
    pause->setInterval(250);
    connect(_input, &QLineEdit::textChanged, pause, qOverload<>(&QTimer::start));
    connect(pause, &QTimer::timeout, this, [this]() {
        const QString text = _input->text();
        _matches->clear();
        // Anything that is not an ID or link searches the archived themes by name.
        if (sources(text).isEmpty()) {
            for (const Entry &entry : search(text)) {
                QString site = entry.source == "3dst" ? "3DSThem.es" : entry.source == "tp" ? "Theme Plaza" : tr("Official");
                QListWidgetItem *item = new QListWidgetItem(entry.title + "  [" + site + "]", _matches);
                item->setData(Qt::UserRole, QStringList() << entry.source << entry.id);
            }
        }
        _matches->setVisible(_matches->count() > 0);
    });
    connect(_matches, &QListWidget::itemDoubleClicked, this, &WebThemes::start);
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
    layout->addWidget(_matches);
    layout->addWidget(_status);
    layout->addWidget(buttons);
}

void WebThemes::start() {
    QList<QUrl> urls = sources(_input->text());
    if (urls.isEmpty() && _matches->currentItem() != nullptr) {
        QStringList entry = _matches->currentItem()->data(Qt::UserRole).toStringList();
        urls = archiveSources(entry.value(0), entry.value(1));
    }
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
        QString folder = SettingsWidget::tempFolder() + "/web";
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
