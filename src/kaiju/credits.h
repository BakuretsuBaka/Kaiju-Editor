// This file is part of Kaiju Editor, a fork of Kame Editor.
// Kaiju Editor is free software under the GNU GPL v3 or later.

#ifndef CREDITS_H
#define CREDITS_H

#include <QString>
#include <QStringList>

// Remembers where borrowed parts came from, so uploads can credit their creators.
namespace Credits {
    // key is a library file, or "themezer-T<id>" for a theme opened from Themezer.
    void remember(const QString &key, const QString &theme, const QString &creator, const QString &url);
    // A Markdown list for the files a theme uses; empty when nobody else is involved.
    QString markdown(const QStringList &files, const QString &self);
    void rememberTitle(const QString &file, const QString &title);
    QString title(const QString &file);
}

#endif // CREDITS_H
