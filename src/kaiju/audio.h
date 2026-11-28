// This file is part of Kaiju Editor, a fork of Kame Editor.
// Kaiju Editor is free software under the GNU GPL v3 or later.

#ifndef KAIJUAUDIO_H
#define KAIJUAUDIO_H

#include <QByteArray>
#include <QString>
#include <QStringList>
#include <QVector>

// Built-in audio reading and writing, so no external converters are needed.
namespace Audio {
    struct Data {
        int rate = 0;
        QVector<QVector<qint16>> channels;
        bool loop = false;
        int loopStart = 0;
        int loopEnd = 0;

        int samples() const { return channels.isEmpty() ? 0 : channels.first().size(); }
        bool isValid() const { return rate > 0 && samples() > 0; }
    };

    enum class Codec { ADPCM, PCM16 };

    // File name filters for everything that can be imported.
    QString importFilter();
    bool isSupported(const QString &path);
    // "Artist - Title" from the file's tags, or the file name when it has none.
    QString title(const QString &path);

    // Reads WAV, MP3, OGG, BCSTM, BFSTM, BRSTM, BCWAV, BFWAV, DSP, IDSP, ADX and HPS.
    // Returns invalid data and sets error when the file cannot be read.
    Data load(const QString &path, QString *error = nullptr);
    Data decode(const QByteArray &bytes, const QString &suffix, QString *error = nullptr);

    // Changes the sample rate (0 keeps it) and channel count (0 keeps it, 1 mixes down, 2 duplicates mono).
    Data convert(const Data &source, int rate, int channels);

    // Theme music, in the compact layout the HOME Menu plays.
    QByteArray toBcstm(const Data &audio, Codec codec = Codec::ADPCM);
    // Sound effects.
    QByteArray toBcwav(const Data &audio, Codec codec = Codec::ADPCM);
    QByteArray toWav(const Data &audio);
}

#endif // KAIJUAUDIO_H
