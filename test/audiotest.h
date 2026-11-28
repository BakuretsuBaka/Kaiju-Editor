#include "multitests.h"
#include <cmath>
#include "../src/miniz.h"
#include "../src/kaiju/audio.h"
#include "../src/kaiju/packs.h"

class AudioTest : public QObject {
    Q_OBJECT

    private:
        // Two tones, long enough to span several BCSTM blocks.
        static Audio::Data tone(int channels, int samples) {
            Audio::Data audio;
            audio.rate = 32000;
            audio.channels.resize(channels);
            for (int c = 0; c < channels; c++) {
                for (int i = 0; i < samples; i++) {
                    audio.channels[c].append(static_cast<qint16>(9000 * std::sin(i * 0.031 * (c + 1)) + 2500 * std::sin(i * 0.27)));
                }
            }
            return audio;
        }
        // Signal to noise ratio in decibels.
        static double quality(const Audio::Data &a, const Audio::Data &b) {
            double signal = 0, noise = 1;
            for (int c = 0; c < a.channels.size(); c++) {
                for (int i = 0; i < a.samples(); i++) {
                    signal += double(a.channels[c][i]) * a.channels[c][i];
                    noise += std::pow(double(a.channels[c][i]) - b.channels[c][i], 2);
                }
            }
            return 10 * std::log10(signal / noise);
        }

    private slots:
        void roundTrips() {
            Audio::Data source = tone(2, 50001);
            source.loop = true;
            source.loopStart = 1400;
            source.loopEnd = 50001;
            for (Audio::Codec codec : {Audio::Codec::ADPCM, Audio::Codec::PCM16}) {
                for (bool stream : {true, false}) {
                    QByteArray bytes = stream ? Audio::toBcstm(source, codec) : Audio::toBcwav(source, codec);
                    QString error;
                    Audio::Data back = Audio::decode(bytes, stream ? "bcstm" : "bcwav", &error);
                    QVERIFY2(back.isValid(), qPrintable(error));
                    QCOMPARE(back.samples(), source.samples());
                    QCOMPARE(back.channels.size(), 2);
                    QCOMPARE(back.rate, 32000);
                    QVERIFY(back.loop);
                    QCOMPARE(back.loopStart, 1400);
                    double snr = quality(source, back);
                    QVERIFY2(snr > (codec == Audio::Codec::PCM16 ? 90 : 30), qPrintable(QString::number(snr)));
                }
            }
            QVERIFY(quality(source, Audio::decode(Audio::toWav(source), "wav")) > 90);
        }

        // A loop that does not start on an ADPCM frame is moved, not cut, so it stays seamless.
        void unalignedLoop() {
            Audio::Data source = tone(2, 50001);
            source.loop = true;
            source.loopStart = 1409;
            source.loopEnd = 50001;
            QString error;
            const Audio::Data back = Audio::decode(Audio::toBcstm(source), "bcstm", &error);
            QVERIFY2(back.isValid(), qPrintable(error));
            QCOMPARE(back.loopStart, 1414);
            QCOMPARE(back.samples(), 50006);
            // What follows the old end is what followed the old loop start.
            Audio::Data expected = source;
            for (auto &channel : expected.channels) {
                for (int i = 0; i < 5; i++) {
                    channel.append(channel[1409 + i]);
                }
            }
            QVERIFY(quality(expected, back) > 30);
        }

        void bcstmLayout() {
            QByteArray bytes = Audio::toBcstm(tone(2, 30000));
            QCOMPARE(bytes.left(4), QByteArray("CSTM"));
            QCOMPARE(quint8(bytes[11]), quint8(2));
            QCOMPARE(int(qFromLittleEndian<quint32>(bytes.constData() + 12)), int(bytes.size()));
            QCOMPARE(bytes.mid(0x40, 4), QByteArray("INFO"));
        }

        // Files written by rstmcpp, which Kame Editor used before.
        void realBcwavFiles() {
            const QStringList files = QDir("mock").entryList(QStringList() << "*.bcwav");
            QVERIFY(!files.isEmpty());
            for (const QString &name : files) {
                QString error;
                Audio::Data audio = Audio::load("mock/" + name, &error);
                QVERIFY2(audio.isValid(), qPrintable(name + ": " + error));
                QVERIFY(quality(audio, Audio::decode(Audio::toBcwav(audio), "bcwav")) > 15);
            }
        }

        void realMp3() {
            QString path = "/System/Library/PrivateFrameworks/PersonalAudio.framework/Versions/A/Resources/Enrollment_1.mp3";
            if (!QFile::exists(path)) {
                QSKIP("no sample MP3 on this system");
            }
            QString error;
            Audio::Data audio = Audio::load(path, &error);
            QVERIFY2(audio.isValid(), qPrintable(error));
        }

        void damagedFilesAreRejected() {
            QByteArray good = Audio::toBcstm(tone(2, 30000));
            for (int size : {0, 3, 20, 100, 400, int(good.size() / 2)}) {
                QVERIFY(!Audio::decode(good.left(size), "bcstm").isValid());
            }
            for (const char *suffix : {"wav", "ogg", "brstm", "dsp", "idsp", "adx", "hps", "mp3", "bcwav"}) {
                Audio::decode(QByteArray(200, '\x7f'), suffix);
                Audio::decode(QByteArray("RSTM") + QByteArray(100, '\xff'), suffix);
                Audio::decode(QByteArray("CWAV") + QByteArray(100, '\x31'), suffix);
            }
        }

        void soundSetsAndPacks() {
            QByteArray sound = Audio::toBcwav(tone(1, 4000));
            QList<QByteArray> sounds = {sound, QByteArray(), sound, QByteArray(), sound, QByteArray(), QByteArray(), sound};
            QByteArray block = Packs::joinSounds(sounds);
            QCOMPARE(Packs::splitSounds(block), sounds);

            QTemporaryDir dir;
            auto save = [&dir](const QString &name, const QByteArray &data) {
                QFile file(dir.filePath(name));
                file.open(QIODevice::WriteOnly);
                file.write(data);
                return file.fileName();
            };
            QImage image(128, 64, QImage::Format_ARGB32);
            image.fill(Qt::red);
            image.save(dir.filePath("closed.png"));
            Packs::Item textures{QString(), "Red", Packs::FOLDER_TEXTURE, {dir.filePath("closed.png"), dir.filePath("closed.png")}};
            Packs::Item set{QString(), "Beeps", Packs::SOUND_SET, {save("set.bin", block)}};
            Packs::Item music{QString(), "Song", Packs::MUSIC, {save("song.bcstm", Audio::toBcstm(tone(2, 20000)))}};
            QString error;
            QVERIFY2(Packs::write({textures, set, music}, dir.filePath("a.umamipack"), &error), qPrintable(error));
            QCOMPARE(Packs::install(dir.filePath("a.umamipack"), dir.filePath("out"), &error), 3);
            QCOMPARE(Packs::install(dir.filePath("a.umamipack"), dir.filePath("out"), &error), 0);
            QCOMPARE(Packs::read(dir.filePath("out")).size(), 3);
            QCOMPARE(Packs::install(save("bad.zip", "nonsense"), dir.filePath("out"), &error), -1);

            // A pack that tries to write outside its folder is ignored.
            mz_zip_archive zip = {};
            mz_zip_writer_init_file(&zip, QFile::encodeName(dir.filePath("evil.umamipack")).constData(), 0);
            QByteArray index = "{\"Items\":[{\"Id\":\"x\",\"Kind\":3,\"DataFile\":\"bgm/../../escape.bcstm\"}]}";
            mz_zip_writer_add_mem(&zip, "index.json", index.constData(), index.size(), 0);
            mz_zip_writer_finalize_archive(&zip);
            mz_zip_writer_end(&zip);
            QCOMPARE(Packs::install(dir.filePath("evil.umamipack"), dir.filePath("evil"), &error), 0);
            QVERIFY(!QFile::exists(dir.filePath("escape.bcstm")));
        }

        void musicTitles() {
            QTemporaryDir dir;
            auto save = [&dir](const QString &name, const QByteArray &data) {
                QFile file(dir.filePath(name));
                file.open(QIODevice::WriteOnly);
                file.write(data);
                return file.fileName();
            };
            auto frame = [](const char *id, const QByteArray &text) {
                QByteArray size(4, 0);
                size[3] = char(text.size() + 1);
                return QByteArray(id) + size + QByteArray(2, 0) + QByteArray(1, 3) + text;
            };
            QByteArray frames = frame("TIT2", "Tide") + frame("TPE1", "Ona");
            QByteArray tag = QByteArray("ID3\x04", 4) + QByteArray(5, 0) + char(frames.size()) + frames;
            QCOMPARE(Audio::title(save("a.mp3", tag)), QString("Ona - Tide"));
            QCOMPARE(Audio::title(save("plain.mp3", "x")), QString("plain"));
        }

        void resampleAndMix() {
            Audio::Data mono = Audio::convert(tone(2, 32000), 16000, 1);
            QCOMPARE(mono.channels.size(), 1);
            QCOMPARE(mono.samples(), 16000);
        }
};

TEST_DECLARE(AudioTest);
