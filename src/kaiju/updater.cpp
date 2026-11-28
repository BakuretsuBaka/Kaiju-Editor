// This file is part of Kaiju Editor, a fork of Kame Editor.
// Kaiju Editor is free software under the GNU GPL v3 or later.

#include <QtWidgets>
#include <QDesktopServices>
#include <QNetworkReply>
#include <QVersionNumber>
#include <filesystem>

#include "updater.h"
#include "../kamewidget.h"
#include "config.h"

static const char *LATEST = "https://api.github.com/repos/BakuretsuBaka/Kaiju-Editor/releases/latest";

Updater::Updater(QWidget *window) : QObject(window), _window(window) {
}

bool Updater::isNewer(const QString &candidate, const QString &current) {
    auto clean = [](QString text) {
        if (text.startsWith('v', Qt::CaseInsensitive)) {
            text.remove(0, 1);
        }
        return QVersionNumber::fromString(text).normalized();
    };
    return !clean(candidate).isNull() && clean(candidate) > clean(current);
}

Updater::Release Updater::parse(const QByteArray &json, const QString &current) {
    QJsonObject object = QJsonDocument::fromJson(json).object();
    Release release;
    QString version = object.value("tag_name").toString();
    if (object.value("draft").toBool() || object.value("prerelease").toBool() || !isNewer(version, current)) {
        return release;
    }
    release.version = version;
    release.page = QUrl(object.value("html_url").toString());
#ifdef Q_OS_WIN
    const QString suffix = "-windows-" + QSysInfo::buildCpuArchitecture() + "-setup.exe";
#else
    const QString suffix = "-macOS-" + QSysInfo::buildCpuArchitecture() + ".dmg";
#endif
    const QJsonArray assets = object.value("assets").toArray();
    for (const QJsonValue &value : assets) {
        QJsonObject asset = value.toObject();
        if (asset.value("name").toString().endsWith(suffix)) {
            release.download = QUrl(asset.value("browser_download_url").toString());
            release.digest = asset.value("digest").toString();
        }
    }
    return release;
}

QString Updater::bundlePath() {
#ifdef Q_OS_MACOS
    QDir dir(QCoreApplication::applicationDirPath());
    if (dir.dirName() == "MacOS" && dir.cdUp() && dir.dirName() == "Contents" && dir.cdUp() && dir.dirName().endsWith(".app")) {
        return dir.absolutePath();
    }
#endif
    return QString();
}

void Updater::check(bool quiet) {
    QNetworkRequest request{QUrl(LATEST)};
    request.setHeader(QNetworkRequest::UserAgentHeader, "KaijuEditor");
    request.setTransferTimeout(15000);
    QNetworkReply *reply = _network.get(request);
    connect(reply, &QNetworkReply::finished, this, [this, reply, quiet]() {
        reply->deleteLater();
        if (reply->error() != QNetworkReply::NoError) {
            if (!quiet) {
                QMessageBox::information(_window, tr("Updates"), tr("Could not check for updates: %1").arg(reply->errorString()));
            }
            return;
        }
        Release release = parse(reply->readAll(), VERSION);
        if (!release.version.isEmpty()) {
            offer(release);
        } else if (!quiet) {
            QMessageBox::information(_window, tr("Updates"), tr("Kaiju Editor %1 is up to date.").arg(VERSION));
        }
    });
}

void Updater::offer(const Release &release) {
    // Self-install needs a verifiable download and an installation it can replace.
    bool canInstall = release.download.scheme() == "https" && release.digest.startsWith("sha256:");
#if defined(Q_OS_WIN)
    // Only the installed version has an uninstaller; portable copies get the download page.
    canInstall = canInstall && QFile::exists(QCoreApplication::applicationDirPath() + "/unins000.exe");
#elif defined(Q_OS_MACOS)
    QString bundle = bundlePath();
    canInstall = canInstall && !bundle.isEmpty() && QFileInfo(QFileInfo(bundle).path()).isWritable();
#else
    canInstall = false;
#endif
    QMessageBox box(QMessageBox::Information, tr("Update Available"), tr("Kaiju Editor %1 is available.").arg(release.version), QMessageBox::NoButton, _window);
    QPushButton *now = box.addButton(canInstall ? tr("Update and Restart") : tr("Open Download Page"), QMessageBox::AcceptRole);
    box.addButton(tr("Later"), QMessageBox::RejectRole);
    box.exec();
    if (box.clickedButton() != now) {
        return;
    }
    if (canInstall) {
        download(release);
    } else if (release.page.scheme() == "https") {
        QDesktopServices::openUrl(release.page);
    }
}

void Updater::download(const Release &release) {
    QProgressDialog *progress = new QProgressDialog(tr("Downloading the update..."), tr("Cancel"), 0, 100, _window);
    progress->setWindowModality(Qt::WindowModal);
    progress->setMinimumDuration(0);
    progress->setAutoClose(false);
    progress->setValue(0);
    QNetworkRequest request(release.download);
    request.setHeader(QNetworkRequest::UserAgentHeader, "KaijuEditor");
    QNetworkReply *reply = _network.get(request);
    connect(progress, &QProgressDialog::canceled, reply, &QNetworkReply::abort);
    connect(reply, &QNetworkReply::downloadProgress, progress, [progress](qint64 done, qint64 total) {
        if (total > 0) {
            progress->setValue(static_cast<int>(done * 99 / total));
        }
    });
    connect(reply, &QNetworkReply::finished, this, [this, reply, progress, release]() {
        reply->deleteLater();
        progress->deleteLater();
        if (progress->wasCanceled()) {
            return;
        }
        progress->hide();
        QByteArray data = reply->readAll();
        if (reply->error() != QNetworkReply::NoError
                || "sha256:" + QString(QCryptographicHash::hash(data, QCryptographicHash::Sha256).toHex()) != release.digest) {
            QMessageBox::warning(_window, tr("Updates"), tr("The download failed or did not match its checksum. Nothing was changed."));
            return;
        }
#ifdef Q_OS_WIN
        QString image = QDir::temp().filePath("Kaiju-Editor-update-setup.exe");
#else
        QString image = QDir::temp().filePath("Kaiju-Editor-update.dmg");
#endif
        QFile file(image);
        if (!file.open(QIODevice::WriteOnly) || file.write(data) != data.size()) {
            QMessageBox::warning(_window, tr("Updates"), tr("The download could not be saved."));
            return;
        }
        file.close();
        install(image);
    });
}

bool Updater::replaceBundle(const QString &fresh, const QString &target, QString *error) {
    namespace fs = std::filesystem;
    const fs::path source = fresh.toStdString();
    const fs::path destination = target.toStdString();
    const fs::path staged = (target + ".new").toStdString();
    const fs::path old = (target + ".old").toStdString();
    std::error_code code;
    fs::remove_all(staged, code);
    fs::remove_all(old, code);
    // Symlinks inside frameworks must stay symlinks.
    fs::copy(source, staged, fs::copy_options::recursive | fs::copy_options::copy_symlinks, code);
    if (!code) {
        fs::rename(destination, old, code);
        if (!code) {
            fs::rename(staged, destination, code);
            if (code) {
                std::error_code restore;
                fs::rename(old, destination, restore);
            }
        }
    }
    std::error_code ignored;
    fs::remove_all(staged, ignored);
    if (code) {
        *error = QString::fromStdString(code.message());
        return false;
    }
    fs::remove_all(old, ignored);
    return true;
}

void Updater::install(const QString &image) {
    KameWidget *window = qobject_cast<KameWidget*>(_window);
    // Offer to save first: the application restarts.
    if (window == nullptr || !window->consolewidget()->checkQuit()) {
        return;
    }
#ifdef Q_OS_WIN
    // The installer replaces the files and starts the new version.
    if (!QProcess::startDetached(image, {"/SILENT", "/CLOSEAPPLICATIONS"})) {
        QMessageBox::warning(_window, tr("Updates"), tr("The update could not be opened."));
        return;
    }
    window->saveWindowState();
    QCoreApplication::quit();
    return;
#endif
    QTemporaryDir mount;
    QProcess attach;
    attach.start("/usr/bin/hdiutil", {"attach", image, "-nobrowse", "-readonly", "-mountpoint", mount.path()});
    QString error = tr("The update could not be opened.");
    bool done = false;
    if (attach.waitForFinished(60000) && attach.exitCode() == 0) {
        const QStringList apps = QDir(mount.path()).entryList({"*.app"}, QDir::Dirs);
        if (!apps.isEmpty()) {
            done = replaceBundle(mount.path() + "/" + apps.first(), bundlePath(), &error);
        }
        QProcess::execute("/usr/bin/hdiutil", {"detach", mount.path()});
    }
    QFile::remove(image);
    if (!done) {
        QMessageBox::warning(_window, tr("Updates"), error);
        return;
    }
    // The new version opens only once this one has gone. Starting it earlier runs the two
    // side by side, which can leave a second icon in the Dock.
    QProcess::startDetached("/bin/sh", {"-c", "while kill -0 \"$0\" 2>/dev/null; do sleep 0.2; done; exec /usr/bin/open \"$1\"",
                                        QString::number(QCoreApplication::applicationPid()), bundlePath()});
    window->saveWindowState();
    QCoreApplication::quit();
}
