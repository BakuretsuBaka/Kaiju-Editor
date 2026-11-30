// This file is part of Kaiju Editor, a fork of Kame Editor.
// Kaiju Editor is free software under the GNU GPL v3 or later.

#include <QtCore>

#include "credits.h"

namespace Credits {

static QString storePath() {
    return QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/credits.json";
}

static QJsonObject read() {
    QFile file(storePath());
    return file.open(QIODevice::ReadOnly) ? QJsonDocument::fromJson(file.readAll()).object() : QJsonObject();
}

// Audio conversion records titles from a worker thread, so changes to the file take turns.
static QMutex &lock() {
    static QMutex mutex;
    return mutex;
}

// keep is the entry just written: its file may not exist yet (a title is noted before converting).
static void write(QJsonObject object, const QString &keep) {
    // Entries for files that are gone are of no use any more; Themezer theme keys are not paths.
    for (const QString &key : object.keys()) {
        const QString file = key.section(':', 1);
        if (key != keep && QDir::isAbsolutePath(file) && !QFileInfo::exists(file)) {
            object.remove(key);
        }
    }
    QDir().mkpath(QFileInfo(storePath()).path());
    QSaveFile file(storePath());
    if (file.open(QIODevice::WriteOnly)) {
        file.write(QJsonDocument(object).toJson(QJsonDocument::Compact));
        file.commit();
    }
}

void remember(const QString &key, const QString &theme, const QString &creator, const QString &url) {
    if (creator.isEmpty()) {
        return;
    }
    QMutexLocker locker(&lock());
    QJsonObject all = read();
    all["credit:" + key] = QJsonObject{{"theme", theme}, {"creator", creator}, {"url", url}};
    write(all, "credit:" + key);
}

QString markdown(const QStringList &files, const QString &self) {
    const QJsonObject all = read();
    // The folder an opened Themezer theme was imported into; a later import of it gets " (2)" and so on.
    static const QRegularExpression opened("(themezer-T[A-Za-z0-9]+)(?: \\(\\d+\\))?/");
    QStringList lines;
    for (const QString &file : files) {
        QString key = "credit:" + file;
        QString intro = "Part from ";
        if (!all.contains(key)) {
            QRegularExpressionMatch match = opened.match(file);
            key = "credit:" + match.captured(1);
            intro = "Based on ";
        }
        QJsonObject credit = all.value(key).toObject();
        QString creator = credit.value("creator").toString();
        if (creator.isEmpty() || creator.compare(self, Qt::CaseInsensitive) == 0) {
            continue;
        }
        QString theme = credit.value("theme").toString().remove('[').remove(']');
        QString url = credit.value("url").toString();
        QString line = "- " + intro + (url.startsWith("https://") ? "[" + theme + "](" + url + ")" : "\"" + theme + "\"") + " by " + creator;
        if (!lines.contains(line)) {
            lines << line;
        }
    }
    return lines.isEmpty() ? QString() : "**Credits**\n" + lines.join('\n');
}

void rememberTitle(const QString &file, const QString &title) {
    QMutexLocker locker(&lock());
    QJsonObject all = read();
    all["title:" + file] = title;
    write(all, "title:" + file);
}

QString title(const QString &file) {
    return read().value("title:" + file).toString();
}

}
