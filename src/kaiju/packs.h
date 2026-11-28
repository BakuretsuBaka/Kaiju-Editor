// This file is part of Kaiju Editor, a fork of Kame Editor.
// Kaiju Editor is free software under the GNU GPL v3 or later.

#ifndef PACKS_H
#define PACKS_H

#include <QList>
#include <QString>
#include <QStringList>

// Resource packs in the format of Umami 3DS Theme Editor: a ZIP with index.json, tex/, sfx/ and bgm/.
namespace Packs {
    // Values match the "Kind" numbers in index.json.
    enum Kind { FOLDER_TEXTURE = 0, ICON_TEXTURE = 1, SOUND_SET = 2, MUSIC = 3 };

    struct Item {
        QString id;
        QString name;
        int kind = FOLDER_TEXTURE;
        // Textures: closed + open folder, or large + small icon. Otherwise one data file.
        QStringList files;
    };

    // The items of an unpacked pack folder (one with an index.json).
    QList<Item> read(const QString &folder);
    // Unpacks and validates a .umamipack or the downloadable resource pack into folder, merging
    // with what is there. Returns the number of new items, or -1 and sets error.
    int install(const QString &archive, const QString &folder, QString *error);
    // Writes the items (with absolute file paths) as a .umamipack.
    bool write(const QList<Item> &items, const QString &archive, QString *error);

    // The eight sounds of a sound effect set, in slot order; empty entries have no sound.
    QStringList slotNames();
    QList<QByteArray> splitSounds(const QByteArray &block);
    QByteArray joinSounds(const QList<QByteArray> &sounds);
}

#endif // PACKS_H
