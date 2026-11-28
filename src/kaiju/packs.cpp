// This file is part of Kaiju Editor, a fork of Kame Editor.
// Kaiju Editor is free software under the GNU GPL v3 or later.

#include <QtCore>
#include <QImageReader>
#include <QBuffer>

#include "packs.h"
#include "audio.h"
#include "../miniz.h"

namespace Packs {

static const int MAX_PNG = 2 * 1024 * 1024;
static const int MAX_BLOCK = 1024 * 1024;
static const int MAX_MUSIC = 2 * 3371008;
static const int MAX_INDEX = 32 * 1024 * 1024;

static QJsonArray readIndex(const QByteArray &json) {
    return QJsonDocument::fromJson(json).object().value("Items").toArray();
}

static int kindOf(const QJsonValue &value) {
    if (value.isDouble()) {
        return value.toInt(-1);
    }
    return QStringList({"FolderTexture", "IconTexture", "SoundEffects", "Music"}).indexOf(value.toString());
}

// The relative file names an index entry needs, or nothing if the entry is not usable.
static QStringList filesOf(const QJsonObject &entry) {
    int kind = kindOf(entry.value("Kind"));
    QStringList files;
    if (kind == FOLDER_TEXTURE || kind == ICON_TEXTURE) {
        files << entry.value("FileA").toString() << entry.value("FileB").toString();
    } else if (kind == SOUND_SET || kind == MUSIC) {
        files << entry.value("DataFile").toString();
    }
    // Only plain names inside the three known folders: nothing can escape the destination.
    static const QRegularExpression safe("^(tex|sfx|bgm)/[A-Za-z0-9_-][A-Za-z0-9_.-]{0,99}$");
    for (const QString &file : files) {
        if (!safe.match(file).hasMatch()) {
            return QStringList();
        }
    }
    return files;
}

static Item toItem(const QJsonObject &entry, const QStringList &files) {
    Item item;
    item.id = entry.value("Id").toString();
    item.name = entry.value("Name").toString().left(120);
    item.kind = kindOf(entry.value("Kind"));
    item.files = files;
    return item;
}

QList<Item> read(const QString &folder) {
    QList<Item> items;
    QFile file(folder + "/index.json");
    if (!file.open(QIODevice::ReadOnly) || file.size() > MAX_INDEX) {
        return items;
    }
    const QJsonArray entries = readIndex(file.readAll());
    for (const QJsonValue &value : entries) {
        QStringList files = filesOf(value.toObject());
        if (files.isEmpty()) {
            continue;
        }
        for (QString &name : files) {
            name = folder + "/" + name;
        }
        if (QFile::exists(files.first())) {
            items << toItem(value.toObject(), files);
        }
    }
    return items;
}

static bool contentValid(int kind, const QList<QByteArray> &data) {
    if (kind == FOLDER_TEXTURE || kind == ICON_TEXTURE) {
        const QList<QSize> sizes = kind == FOLDER_TEXTURE ? QList<QSize>{QSize(128, 64), QSize(128, 64)} : QList<QSize>{QSize(64, 128), QSize(32, 64)};
        for (int i = 0; i < 2; i++) {
            QByteArray bytes = data[i];
            QBuffer buffer(&bytes);
            if (QImageReader(&buffer, "png").size() != sizes[i]) {
                return false;
            }
        }
        return true;
    }
    if (kind == SOUND_SET) {
        for (const QByteArray &sound : splitSounds(data[0])) {
            if (!sound.isEmpty()) {
                return true;
            }
        }
        return false;
    }
    return data[0].startsWith("CSTM");
}

static QByteArray extract(mz_zip_archive *zip, const QString &name, qint64 limit) {
    int index = mz_zip_reader_locate_file(zip, name.toUtf8().constData(), nullptr, 0);
    mz_zip_archive_file_stat stat;
    if (index < 0 || !mz_zip_reader_file_stat(zip, index, &stat) || static_cast<qint64>(stat.m_uncomp_size) > limit) {
        return QByteArray();
    }
    QByteArray data(static_cast<qsizetype>(stat.m_uncomp_size), 0);
    if (!mz_zip_reader_extract_to_mem(zip, index, data.data(), data.size(), 0)) {
        return QByteArray();
    }
    return data;
}

static bool save(const QString &path, const QByteArray &data) {
    QDir().mkpath(QFileInfo(path).path());
    QSaveFile file(path);
    return file.open(QIODevice::WriteOnly) && file.write(data) == data.size() && file.commit();
}

int install(const QString &archive, const QString &folder, QString *error) {
    mz_zip_archive zip = {};
    if (!mz_zip_reader_init_file(&zip, QFile::encodeName(archive).constData(), 0)) {
        *error = QObject::tr("This is not a resource pack.");
        return -1;
    }
    struct Guard { mz_zip_archive *z; ~Guard() { mz_zip_reader_end(z); } } guard{&zip};
    const QJsonArray entries = readIndex(extract(&zip, "index.json", MAX_INDEX));
    if (entries.isEmpty()) {
        *error = QObject::tr("This is not a resource pack, or its index is damaged.");
        return -1;
    }
    QJsonArray merged;
    QSet<QString> ids;
    QFile old(folder + "/index.json");
    if (old.open(QIODevice::ReadOnly)) {
        merged = readIndex(old.readAll());
        for (const QJsonValue &value : std::as_const(merged)) {
            ids.insert(value.toObject().value("Id").toString());
        }
        old.close();
    }
    int added = 0;
    for (const QJsonValue &value : entries) {
        const QJsonObject entry = value.toObject();
        const QStringList files = filesOf(entry);
        const QString id = entry.value("Id").toString();
        if (files.isEmpty() || id.isEmpty() || ids.contains(id)) {
            continue;
        }
        const int kind = kindOf(entry.value("Kind"));
        const qint64 limit = kind == MUSIC ? MAX_MUSIC : kind == SOUND_SET ? MAX_BLOCK : MAX_PNG;
        QList<QByteArray> data;
        for (const QString &name : files) {
            data << extract(&zip, name, limit);
        }
        if (data.contains(QByteArray()) || !contentValid(kind, data)) {
            continue;
        }
        for (int i = 0; i < files.size(); i++) {
            // Existing files are shared between entries and never replaced.
            if (!QFile::exists(folder + "/" + files[i]) && !save(folder + "/" + files[i], data[i])) {
                *error = QObject::tr("The pack could not be written to disk.");
                return -1;
            }
        }
        ids.insert(id);
        merged.append(entry);
        added++;
    }
    QJsonObject index;
    index["Version"] = 1;
    index["Items"] = merged;
    if (!save(folder + "/index.json", QJsonDocument(index).toJson(QJsonDocument::Compact))) {
        *error = QObject::tr("The pack could not be written to disk.");
        return -1;
    }
    return added;
}

bool write(const QList<Item> &items, const QString &archive, QString *error) {
    mz_zip_archive zip = {};
    if (!mz_zip_writer_init_heap(&zip, 0, 0)) {
        *error = QObject::tr("The pack could not be created.");
        return false;
    }
    struct Guard { mz_zip_archive *z; ~Guard() { mz_zip_writer_end(z); } } guard{&zip};
    QJsonArray entries;
    QSet<QString> stored;
    for (const Item &item : items) {
        QStringList names;
        QList<QByteArray> data;
        for (const QString &path : item.files) {
            QFile file(path);
            if (!file.open(QIODevice::ReadOnly)) {
                *error = QObject::tr("Could not read %1.").arg(path);
                return false;
            }
            data << file.readAll();
            QString hash = QCryptographicHash::hash(data.last(), QCryptographicHash::Sha1).toHex().left(20);
            names << (item.kind == MUSIC ? "bgm/" + hash + ".bcstm" : item.kind == SOUND_SET ? "sfx/" + hash + ".bin" : "tex/" + hash + ".png");
        }
        if (!contentValid(item.kind, data)) {
            *error = QObject::tr("\"%1\" does not have the sizes or format a pack needs.").arg(item.name);
            return false;
        }
        for (int i = 0; i < names.size(); i++) {
            if (!stored.contains(names[i]) && !mz_zip_writer_add_mem(&zip, names[i].toUtf8().constData(), data[i].constData(), data[i].size(), MZ_NO_COMPRESSION)) {
                *error = QObject::tr("The pack could not be created.");
                return false;
            }
            stored.insert(names[i]);
        }
        QJsonObject entry;
        entry["Id"] = "k-" + QString(QCryptographicHash::hash((names.join('|') + QString::number(item.kind)).toUtf8(), QCryptographicHash::Sha1).toHex().left(24));
        entry["Kind"] = item.kind;
        entry["Name"] = item.name;
        entry["Collection"] = "Imported";
        if (item.kind == FOLDER_TEXTURE || item.kind == ICON_TEXTURE) {
            entry["FileA"] = names[0];
            entry["FileB"] = names[1];
        } else {
            entry["DataFile"] = names[0];
        }
        entries.append(entry);
    }
    QJsonObject index;
    index["Version"] = 1;
    index["Items"] = entries;
    QByteArray json = QJsonDocument(index).toJson(QJsonDocument::Compact);
    void *buffer = nullptr;
    size_t size = 0;
    if (!mz_zip_writer_add_mem(&zip, "index.json", json.constData(), json.size(), MZ_DEFAULT_COMPRESSION)
            || !mz_zip_writer_finalize_heap_archive(&zip, &buffer, &size)) {
        *error = QObject::tr("The pack could not be created.");
        return false;
    }
    bool ok = save(archive, QByteArray(static_cast<const char*>(buffer), static_cast<qsizetype>(size)));
    mz_free(buffer);
    if (!ok) {
        *error = QObject::tr("The pack could not be written to disk.");
    }
    return ok;
}

QStringList slotNames() {
    return {"cursor", "launch", "folder", "close", "frame0", "frame1", "frame2", "resume"};
}

// Layout: kind, volume, then per slot: size, volume, data. A 44 byte block (optionally followed by
// a ninth sound whose size is its first value) sits in front of the page flip sounds.
QList<QByteArray> splitSounds(const QByteArray &block) {
    QList<QByteArray> sounds;
    for (int i = 0; i < 8; i++) {
        sounds << QByteArray();
    }
    auto value = [&block](qint64 at) { return qFromLittleEndian<qint32>(block.constData() + at); };
    qint64 position = 8;
    for (int i = 0; i < 8; i++) {
        if (i == 4) {
            if (position + 44 > block.size()) {
                break;
            }
            qint64 extra = value(position);
            position += 44;
            if (extra > 0 && position + extra <= block.size() && block.mid(position, 4) == "CWAV") {
                position += extra;
            }
        }
        if (position + 8 > block.size()) {
            break;
        }
        qint64 size = value(position);
        position += 8;
        if (size == 0) {
            continue;
        }
        if (size < 0 || block.mid(position, 4) != "CWAV") {
            break;
        }
        size = std::min<qint64>(size, block.size() - position);
        sounds[i] = block.mid(position, size);
        position += size;
    }
    return sounds;
}

QByteArray joinSounds(const QList<QByteArray> &sounds) {
    QByteArray block;
    auto append = [&block](qint32 value) {
        char bytes[4];
        qToLittleEndian(value, bytes);
        block.append(bytes, 4);
    };
    append(2);
    append(0x64);
    for (int i = 0; i < 8; i++) {
        if (i == 4) {
            for (int value : {0x00, 0x64, 0x00, 0x64, 0x64, 0x00, 0x64, 0x64, 0x00, 0x00, 0x00}) {
                append(value);
            }
        }
        const QByteArray sound = sounds.value(i);
        append(sound.size());
        append(sound.isEmpty() ? 1 : 0x50);
        block.append(sound);
    }
    return block;
}

}
