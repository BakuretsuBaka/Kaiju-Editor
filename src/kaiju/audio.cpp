// This file is part of Kaiju Editor, a fork of Kame Editor.
// Kaiju Editor is free software under the GNU GPL v3 or later.
//
// Container layouts follow 3dbrew's documentation and the BCSTM/BCWAV handling of Umami 3DS Theme Editor (MIT).

#include <QFile>
#include <QFileInfo>
#include <QHash>
#include <QObject>
#include <QSet>
#include <QtEndian>
#include <algorithm>
#include <cmath>
#include <cstring>

#include "audio.h"

#define DR_MP3_IMPLEMENTATION
#define DR_MP3_NO_STDIO
#include "../thirdparty/dr_mp3.h"

#define STB_VORBIS_NO_STDIO
#define STB_VORBIS_NO_PUSHDATA_API
#include "../thirdparty/stb_vorbis.c"
// stb_vorbis leaves short macro names behind.
#undef L
#undef C
#undef R

namespace Audio {

namespace {

// Refuse anything that would decode to an unreasonable size (about 45 minutes of stereo at 48 kHz).
const qint64 MAX_SAMPLES = 130 * 1000 * 1000;

struct Failure {
    QString message;
};

[[noreturn]] void fail(const QString &message) {
    throw Failure{message};
}

[[noreturn]] void corrupt() {
    fail(QObject::tr("The file is damaged or uses an unsupported variant of its format."));
}

// Bounds-checked reads in either byte order.
struct Reader {
    const QByteArray &data;
    bool big;

    void need(qint64 offset, qint64 length) const {
        if (offset < 0 || length < 0 || offset + length > data.size()) {
            corrupt();
        }
    }
    quint8 u8(qint64 o) const { need(o, 1); return static_cast<quint8>(data[o]); }
    quint16 u16(qint64 o) const {
        need(o, 2);
        return big ? qFromBigEndian<quint16>(data.constData() + o) : qFromLittleEndian<quint16>(data.constData() + o);
    }
    quint32 u32(qint64 o) const {
        need(o, 4);
        return big ? qFromBigEndian<quint32>(data.constData() + o) : qFromLittleEndian<quint32>(data.constData() + o);
    }
    qint16 s16(qint64 o) const { return static_cast<qint16>(u16(o)); }
    qint32 s32(qint64 o) const { return static_cast<qint32>(u32(o)); }
    bool magic(qint64 o, const char *text) const {
        const qint64 length = static_cast<qint64>(strlen(text));
        return o >= 0 && o + length <= data.size() && memcmp(data.constData() + o, text, length) == 0;
    }
};

qint16 clamp16(int value) {
    return static_cast<qint16>(std::max(-32768, std::min(32767, value)));
}

void checkShape(qint64 channels, qint64 samples, qint64 rate) {
    if (channels < 1 || channels > 8 || samples < 1 || rate < 1000 || rate > 192000 || channels * samples > MAX_SAMPLES) {
        corrupt();
    }
}

struct DspState {
    qint16 coefs[16] = {0};
    int h1 = 0;
    int h2 = 0;
};

// Decodes up to count samples of Nintendo DSP-ADPCM and appends them to out.
void decodeDsp(const char *bytes, qint64 length, int count, DspState &state, QVector<qint16> &out) {
    int done = 0;
    for (qint64 frame = 0; frame < length && done < count; frame += 8) {
        const quint8 header = static_cast<quint8>(bytes[frame]);
        const int scale = 1 << (header & 0x0F);
        const int predictor = std::min(header >> 4, 7);
        const int c1 = state.coefs[predictor * 2];
        const int c2 = state.coefs[predictor * 2 + 1];
        for (int i = 0; i < 14 && done < count; i++, done++) {
            const qint64 position = frame + 1 + i / 2;
            if (position >= length) {
                return;
            }
            const quint8 byte = static_cast<quint8>(bytes[position]);
            int nibble = (i & 1) ? (byte & 0x0F) : (byte >> 4);
            if (nibble > 7) {
                nibble -= 16;
            }
            const qint64 value = (static_cast<qint64>(nibble) * scale * 2048 + 1024 + static_cast<qint64>(c1) * state.h1 + static_cast<qint64>(c2) * state.h2) >> 11;
            const qint16 sample = clamp16(static_cast<int>(std::max<qint64>(-40000, std::min<qint64>(40000, value))));
            out.append(sample);
            state.h2 = state.h1;
            state.h1 = sample;
        }
    }
}

qint64 dspBytes(qint64 samples) {
    return (samples + 13) / 14 * 8;
}

void appendPcm(const Reader &r, qint64 offset, int count, bool wide, QVector<qint16> &out) {
    r.need(offset, static_cast<qint64>(count) * (wide ? 2 : 1));
    for (int i = 0; i < count; i++) {
        out.append(wide ? r.s16(offset + i * 2) : static_cast<qint16>(static_cast<qint8>(r.u8(offset + i)) * 256));
    }
}

// ------------------------------------------------------------------ Readers

Data readWav(const QByteArray &bytes) {
    Reader r{bytes, false};
    if (!r.magic(0, "RIFF") || !r.magic(8, "WAVE")) {
        corrupt();
    }
    int format = 0, channels = 0, bits = 0;
    Data audio;
    qint64 dataOffset = -1, dataSize = 0;
    for (qint64 o = 12; o + 8 <= bytes.size();) {
        const qint64 size = r.u32(o + 4);
        if (r.magic(o, "fmt ")) {
            format = r.u16(o + 8);
            channels = r.u16(o + 10);
            audio.rate = r.s32(o + 12);
            bits = r.u16(o + 22);
            if (format == 0xFFFE && size >= 26) {
                format = r.u16(o + 32);
            }
        } else if (r.magic(o, "data")) {
            dataOffset = o + 8;
            dataSize = std::min<qint64>(size, bytes.size() - dataOffset);
        } else if (r.magic(o, "smpl") && size >= 60 && r.u32(o + 36) > 0) {
            audio.loop = true;
            audio.loopStart = r.s32(o + 52);
            audio.loopEnd = r.s32(o + 56) + 1;
        }
        o += 8 + size + (size & 1);
    }
    const bool integer = format == 1 && (bits == 8 || bits == 16 || bits == 24 || bits == 32);
    const bool floating = format == 3 && bits == 32;
    if (dataOffset < 0 || (!integer && !floating) || channels < 1 || channels > 8) {
        corrupt();
    }
    const int width = bits / 8;
    const qint64 samples = dataSize / (width * channels);
    checkShape(channels, samples, audio.rate);
    audio.channels.resize(channels);
    for (auto &channel : audio.channels) {
        channel.resize(samples);
    }
    for (qint64 i = 0; i < samples; i++) {
        for (int c = 0; c < channels; c++) {
            const qint64 p = dataOffset + (i * channels + c) * width;
            int value = 0;
            if (floating) {
                const quint32 raw = r.u32(p);
                float f;
                memcpy(&f, &raw, 4);
                value = std::isfinite(f) ? static_cast<int>(std::max(-1.0f, std::min(1.0f, f)) * 32767.0f) : 0;
            } else if (bits == 8) {
                value = (r.u8(p) - 128) * 256;
            } else {
                // The two most significant bytes of the sample.
                value = r.s16(p + width - 2);
            }
            audio.channels[c][i] = clamp16(value);
        }
    }
    return audio;
}

Data fromInterleaved(const qint16 *pcm, qint64 frames, int channels, int rate) {
    checkShape(channels, frames, rate);
    Data audio;
    audio.rate = rate;
    audio.channels.resize(channels);
    for (int c = 0; c < channels; c++) {
        audio.channels[c].resize(frames);
        for (qint64 i = 0; i < frames; i++) {
            audio.channels[c][i] = pcm[i * channels + c];
        }
    }
    return audio;
}

Data readMp3(const QByteArray &bytes) {
    drmp3_config config = {};
    drmp3_uint64 frames = 0;
    drmp3_int16 *pcm = drmp3_open_memory_and_read_pcm_frames_s16(bytes.constData(), bytes.size(), &config, &frames, nullptr);
    if (pcm == nullptr || frames == 0) {
        drmp3_free(pcm, nullptr);
        corrupt();
    }
    struct Guard { drmp3_int16 *p; ~Guard() { drmp3_free(p, nullptr); } } guard{pcm};
    return fromInterleaved(pcm, static_cast<qint64>(frames), config.channels, config.sampleRate);
}

Data readOgg(const QByteArray &bytes) {
    int channels = 0, rate = 0;
    short *pcm = nullptr;
    const int frames = stb_vorbis_decode_memory(reinterpret_cast<const unsigned char*>(bytes.constData()), bytes.size(), &channels, &rate, &pcm);
    struct Guard { short *p; ~Guard() { free(p); } } guard{pcm};
    if (frames <= 0 || pcm == nullptr) {
        corrupt();
    }
    return fromInterleaved(pcm, frames, channels, rate);
}

// BCSTM (CSTM) and BFSTM (FSTM).
Data readStream(const QByteArray &bytes) {
    Reader r{bytes, false};
    r.big = r.u8(4) == 0xFE;
    const int sections = r.u16(0x10);
    qint64 info = -1, dataSection = -1;
    for (int i = 0; i < sections; i++) {
        const qint64 o = 0x14 + i * 12;
        if (r.u16(o) == 0x4000) {
            info = r.s32(o + 4);
        } else if (r.u16(o) == 0x4002) {
            dataSection = r.s32(o + 4);
        }
    }
    if (info < 0 || dataSection < 0) {
        corrupt();
    }
    const qint64 base = info + 8;
    const qint64 stream = base + r.s32(info + 12);
    const int codec = r.u8(stream);
    Data audio;
    audio.loop = r.u8(stream + 1) != 0;
    const int channels = r.u8(stream + 2);
    audio.rate = r.s32(stream + 4);
    audio.loopStart = r.s32(stream + 8);
    const qint64 samples = r.s32(stream + 12);
    const qint64 blocks = r.s32(stream + 16);
    const qint64 blockSize = r.s32(stream + 20);
    const qint64 blockSamples = r.s32(stream + 24);
    const qint64 lastPadded = r.s32(stream + 36);
    const qint64 sampleStart = dataSection + 8 + r.s32(stream + 0x34);
    checkShape(channels, samples, audio.rate);
    if (codec > 2 || blocks < 1 || blockSize < 1 || blockSamples < 1) {
        corrupt();
    }
    audio.loopEnd = samples;

    QVector<DspState> states(channels);
    if (codec == 2) {
        const qint64 table = base + r.s32(info + 28);
        if (r.s32(table) < channels) {
            corrupt();
        }
        for (int c = 0; c < channels; c++) {
            const qint64 channelInfo = table + r.s32(table + 4 + c * 8 + 4);
            const qint64 dsp = channelInfo + r.s32(channelInfo + 4);
            for (int i = 0; i < 16; i++) {
                states[c].coefs[i] = r.s16(dsp + i * 2);
            }
            states[c].h1 = r.s16(dsp + 0x22);
            states[c].h2 = r.s16(dsp + 0x24);
        }
    }

    audio.channels.resize(channels);
    for (qint64 b = 0; b < blocks; b++) {
        const bool last = b == blocks - 1;
        const int count = static_cast<int>(std::min(blockSamples, samples - b * blockSamples));
        for (int c = 0; c < channels && count > 0; c++) {
            const qint64 offset = sampleStart + b * blockSize * channels + c * (last ? lastPadded : blockSize);
            if (codec == 2) {
                const qint64 length = dspBytes(count);
                r.need(offset, length);
                decodeDsp(bytes.constData() + offset, length, count, states[c], audio.channels[c]);
            } else {
                appendPcm(r, offset, count, codec == 1, audio.channels[c]);
            }
        }
    }
    return audio;
}

// BCWAV (CWAV) and BFWAV (FWAV).
Data readWave(const QByteArray &bytes) {
    Reader r{bytes, false};
    r.big = r.u8(4) == 0xFE;
    const qint64 info = r.s32(0x18);
    const qint64 dataSection = r.s32(0x24);
    if (info <= 0 || dataSection <= 0) {
        corrupt();
    }
    const int encoding = r.u8(info + 8);
    Data audio;
    audio.loop = r.u8(info + 9) != 0;
    audio.rate = r.s32(info + 12);
    audio.loopStart = r.s32(info + 16);
    const qint64 samples = r.s32(info + 20);
    const qint64 table = info + 0x1C;
    const int channels = r.s32(table);
    checkShape(channels, samples, audio.rate);
    if (encoding > 2) {
        fail(QObject::tr("IMA-ADPCM wave files are not supported."));
    }
    audio.loopEnd = samples;
    audio.channels.resize(channels);
    for (int c = 0; c < channels; c++) {
        const qint64 channelInfo = table + r.s32(table + 4 + c * 8 + 4);
        const qint64 offset = dataSection + 8 + r.s32(channelInfo + 4);
        if (encoding == 2) {
            if (r.s32(channelInfo + 12) == -1) {
                corrupt();
            }
            const qint64 dsp = channelInfo + r.s32(channelInfo + 12);
            DspState state;
            for (int i = 0; i < 16; i++) {
                state.coefs[i] = r.s16(dsp + i * 2);
            }
            state.h1 = r.s16(dsp + 0x22);
            state.h2 = r.s16(dsp + 0x24);
            const qint64 length = std::min<qint64>(dspBytes(samples), bytes.size() - offset);
            r.need(offset, length);
            decodeDsp(bytes.constData() + offset, length, samples, state, audio.channels[c]);
        } else {
            appendPcm(r, offset, samples, encoding == 1, audio.channels[c]);
        }
    }
    return audio;
}

Data readBrstm(const QByteArray &bytes) {
    Reader r{bytes, true};
    if (!r.magic(0, "RSTM")) {
        corrupt();
    }
    const qint64 head = r.u32(0x10);
    const qint64 base = head + 8;
    const qint64 part1 = base + r.u32(base + 4);
    const qint64 part3 = base + r.u32(base + 20);
    const int codec = r.u8(part1);
    Data audio;
    audio.loop = r.u8(part1 + 1) != 0;
    const int channels = r.u8(part1 + 2);
    audio.rate = r.u16(part1 + 4);
    audio.loopStart = r.u32(part1 + 8);
    const qint64 samples = r.u32(part1 + 12);
    const qint64 sampleStart = r.u32(part1 + 16);
    const qint64 blocks = r.u32(part1 + 20);
    const qint64 blockSize = r.u32(part1 + 24);
    const qint64 blockSamples = r.u32(part1 + 28);
    const qint64 lastPadded = r.u32(part1 + 40);
    checkShape(channels, samples, audio.rate);
    if (codec > 2 || blocks < 1 || blockSize < 1 || blockSamples < 1) {
        corrupt();
    }
    audio.loopEnd = samples;
    QVector<DspState> states(channels);
    if (codec == 2) {
        for (int c = 0; c < channels; c++) {
            const qint64 channelInfo = base + r.u32(part3 + 4 + c * 8 + 4);
            const qint64 dsp = base + r.u32(channelInfo + 4);
            for (int i = 0; i < 16; i++) {
                states[c].coefs[i] = r.s16(dsp + i * 2);
            }
            states[c].h1 = r.s16(dsp + 0x24);
            states[c].h2 = r.s16(dsp + 0x26);
        }
    }
    audio.channels.resize(channels);
    for (qint64 b = 0; b < blocks; b++) {
        const bool last = b == blocks - 1;
        const int count = static_cast<int>(std::min(blockSamples, samples - b * blockSamples));
        for (int c = 0; c < channels && count > 0; c++) {
            const qint64 offset = sampleStart + b * blockSize * channels + c * (last ? lastPadded : blockSize);
            if (codec == 2) {
                const qint64 length = dspBytes(count);
                r.need(offset, length);
                decodeDsp(bytes.constData() + offset, length, count, states[c], audio.channels[c]);
            } else {
                appendPcm(r, offset, count, codec == 1, audio.channels[c]);
            }
        }
    }
    return audio;
}

// Position of a DSP nibble address expressed in samples.
qint64 nibbleToSample(qint64 nibble) {
    return nibble / 16 * 14 + std::max<qint64>(nibble % 16 - 2, 0);
}

DspState dspHeaderState(const Reader &r, qint64 header) {
    DspState state;
    for (int i = 0; i < 16; i++) {
        state.coefs[i] = r.s16(header + 0x1C + i * 2);
    }
    state.h1 = r.s16(header + 0x40);
    state.h2 = r.s16(header + 0x42);
    return state;
}

Data readDsp(const QByteArray &bytes) {
    Reader r{bytes, true};
    const qint64 samples = r.u32(0);
    Data audio;
    audio.rate = r.u32(8);
    checkShape(1, samples, audio.rate);
    if (r.u16(0x0E) != 0 || dspBytes(samples) > bytes.size() - 0x60 + 7) {
        corrupt();
    }
    audio.loop = r.u16(0x0C) != 0;
    audio.loopStart = nibbleToSample(r.u32(0x10));
    audio.loopEnd = std::min(nibbleToSample(r.u32(0x14)) + 1, samples);
    DspState state = dspHeaderState(r, 0);
    audio.channels.resize(1);
    decodeDsp(bytes.constData() + 0x60, bytes.size() - 0x60, samples, state, audio.channels[0]);
    return audio;
}

Data readIdsp(const QByteArray &bytes) {
    Reader r{bytes, true};
    if (!r.magic(0, "IDSP")) {
        corrupt();
    }
    const int channels = r.u32(0x08);
    Data audio;
    audio.rate = r.u32(0x0C);
    const qint64 samples = r.u32(0x10);
    audio.loopStart = r.u32(0x14);
    audio.loopEnd = r.u32(0x18);
    const qint64 interleave = r.u32(0x1C);
    const qint64 headers = r.u32(0x20);
    const qint64 headerSize = r.u32(0x24);
    const qint64 start = r.u32(0x28);
    const qint64 perChannel = r.u32(0x2C);
    checkShape(channels, samples, audio.rate);
    audio.channels.resize(channels);
    for (int c = 0; c < channels; c++) {
        const qint64 header = headers + c * headerSize;
        audio.loop = audio.loop || r.u16(header + 0x0C) != 0;
        DspState state = dspHeaderState(r, header);
        QByteArray encoded;
        if (interleave == 0) {
            r.need(start + c * perChannel, std::min(perChannel, dspBytes(samples)));
            encoded = bytes.mid(start + c * perChannel, perChannel);
        } else {
            const qint64 needed = dspBytes(samples);
            for (qint64 block = 0; encoded.size() < needed; block++) {
                const qint64 offset = start + (block * channels + c) * interleave;
                // The last block may be shorter than the interleave.
                const qint64 remaining = perChannel - block * interleave;
                const qint64 size = std::min(interleave, remaining);
                if (size <= 0) {
                    break;
                }
                const qint64 position = remaining < interleave ? start + block * channels * interleave + c * size : offset;
                r.need(position, std::min(size, needed - encoded.size()));
                encoded += bytes.mid(position, size);
            }
        }
        decodeDsp(encoded.constData(), encoded.size(), samples, state, audio.channels[c]);
    }
    return audio;
}

Data readAdx(const QByteArray &bytes) {
    Reader r{bytes, true};
    if (r.u16(0) != 0x8000) {
        corrupt();
    }
    const qint64 start = r.u16(2) + 4;
    const int frameSize = r.u8(5);
    const int channels = r.u8(7);
    Data audio;
    audio.rate = r.u32(8);
    const qint64 samples = r.u32(12);
    const int highpass = r.u16(16);
    const int version = r.u8(18);
    const int flags = r.u8(19);
    checkShape(channels, samples, audio.rate);
    if (r.u8(4) != 3 || r.u8(6) != 4 || frameSize < 3 || flags >= 8) {
        fail(QObject::tr("This ADX file is encrypted or uses an unsupported encoding."));
    }
    // Version 3 keeps loop points right after the fixed header.
    if (version == 3 && start >= 0x2C + 6 && r.u32(0x18) != 0) {
        audio.loop = true;
        audio.loopStart = r.u32(0x1C);
        audio.loopEnd = r.u32(0x24);
    }
    const double a = std::sqrt(2.0) - std::cos(2.0 * M_PI * highpass / audio.rate);
    const double b = std::sqrt(2.0) - 1.0;
    const double c = (a - std::sqrt((a + b) * (a - b))) / b;
    const int c1 = static_cast<int>(std::floor(c * 8192.0));
    const int c2 = static_cast<int>(std::floor(c * c * -4096.0));
    const int perFrame = (frameSize - 2) * 2;
    audio.channels.resize(channels);
    QVector<int> h1(channels, 0), h2(channels, 0);
    for (qint64 done = 0, frame = 0; done < samples; done += perFrame, frame++) {
        for (int ch = 0; ch < channels; ch++) {
            const qint64 offset = start + (frame * channels + ch) * frameSize;
            r.need(offset, frameSize);
            const int scale = (r.u16(offset) & 0x1FFF) + 1;
            for (int i = 0; i < perFrame && done + i < samples; i++) {
                const quint8 byte = r.u8(offset + 2 + i / 2);
                int nibble = (i & 1) ? (byte & 0x0F) : (byte >> 4);
                if (nibble > 7) {
                    nibble -= 16;
                }
                const qint16 sample = clamp16(nibble * scale + ((c1 * h1[ch] + c2 * h2[ch]) >> 12));
                audio.channels[ch].append(sample);
                h2[ch] = h1[ch];
                h1[ch] = sample;
            }
        }
    }
    return audio;
}

Data readHps(const QByteArray &bytes) {
    Reader r{bytes, true};
    if (!r.magic(0, " HALPST")) {
        corrupt();
    }
    Data audio;
    audio.rate = r.u32(8);
    const int channels = r.u32(12);
    if (channels < 1 || channels > 2) {
        corrupt();
    }
    const qint64 samples = nibbleToSample(r.u32(0x10 + 8)) + 1;
    checkShape(channels, samples, audio.rate);
    QVector<DspState> states(channels);
    for (int c = 0; c < channels; c++) {
        const qint64 info = 0x10 + c * 0x38;
        for (int i = 0; i < 16; i++) {
            states[c].coefs[i] = r.s16(info + 0x10 + i * 2);
        }
    }
    audio.channels.resize(channels);
    QHash<qint64, int> visited;
    qint64 block = 0x80;
    while (block >= 0x80 && block + 0x20 <= bytes.size() && audio.channels[0].size() < samples) {
        visited.insert(block, audio.channels[0].size());
        const qint64 size = r.u32(block);
        const qint64 lastNibble = r.u32(block + 4);
        const qint64 next = r.s32(block + 8);
        const qint64 perChannel = size / channels;
        const int count = static_cast<int>(std::min<qint64>(nibbleToSample(lastNibble) + 1, samples - audio.channels[0].size()));
        for (int c = 0; c < channels; c++) {
            states[c].h1 = r.s16(block + 12 + c * 8 + 2);
            states[c].h2 = r.s16(block + 12 + c * 8 + 4);
            r.need(block + 0x20 + c * perChannel, perChannel);
            decodeDsp(bytes.constData() + block + 0x20 + c * perChannel, perChannel, count, states[c], audio.channels[c]);
        }
        if (next >= 0 && visited.contains(next)) {
            audio.loop = true;
            audio.loopStart = visited.value(next);
            break;
        }
        block = next;
    }
    audio.loopEnd = audio.samples();
    return audio;
}

// ------------------------------------------------------------------ DSP-ADPCM encoding

struct Predictor {
    double a1 = 0;
    double a2 = 0;
};

// Keeps a second order predictor stable.
Predictor stabilise(Predictor p) {
    p.a2 = std::max(-0.98, std::min(0.98, p.a2));
    const double limit = 0.99 - p.a2;
    p.a1 = std::max(-limit, std::min(limit, p.a1));
    return p;
}

// Eight predictors that suit this channel: least squares per frame, grouped with k-means.
void findCoefficients(const QVector<qint16> &pcm, qint16 coefs[16]) {
    struct Frame { double r11, r12, r22, p1, p2; Predictor best; };
    QVector<Frame> frames;
    const int total = pcm.size();
    for (int start = 0; start < total; start += 14) {
        Frame f = {0, 0, 0, 0, 0, Predictor()};
        for (int i = start; i < std::min(start + 14, total); i++) {
            const double x = pcm[i];
            const double x1 = i >= 1 ? pcm[i - 1] : 0;
            const double x2 = i >= 2 ? pcm[i - 2] : 0;
            f.r11 += x1 * x1; f.r12 += x1 * x2; f.r22 += x2 * x2; f.p1 += x * x1; f.p2 += x * x2;
        }
        const double det = f.r11 * f.r22 - f.r12 * f.r12;
        if (f.r11 < 1000 || std::abs(det) < 1e-3) {
            continue;
        }
        f.best = stabilise({(f.p1 * f.r22 - f.p2 * f.r12) / det, (f.p2 * f.r11 - f.p1 * f.r12) / det});
        frames.append(f);
    }
    // Starting points that already cover common material.
    Predictor centres[8] = {{0, 0}, {0.94, 0}, {1.8, -0.82}, {1.5, -0.6}, {1.2, -0.4}, {0.5, 0}, {-0.5, 0}, {1.9, -0.93}};
    // A subset is plenty for long files.
    const int step = std::max<qsizetype>(1, frames.size() / 20000);
    for (int round = 0; round < 12 && !frames.isEmpty(); round++) {
        double sum[8][5] = {{0}};
        for (int n = 0; n < frames.size(); n += step) {
            const Frame &f = frames[n];
            int best = 0;
            double bestError = 0;
            for (int k = 0; k < 8; k++) {
                const double a1 = centres[k].a1, a2 = centres[k].a2;
                const double error = a1 * a1 * f.r11 + a2 * a2 * f.r22 + 2 * a1 * a2 * f.r12 - 2 * a1 * f.p1 - 2 * a2 * f.p2;
                if (k == 0 || error < bestError) {
                    best = k;
                    bestError = error;
                }
            }
            sum[best][0] += f.r11; sum[best][1] += f.r12; sum[best][2] += f.r22; sum[best][3] += f.p1; sum[best][4] += f.p2;
        }
        for (int k = 0; k < 8; k++) {
            const double det = sum[k][0] * sum[k][2] - sum[k][1] * sum[k][1];
            if (std::abs(det) > 1e-3) {
                centres[k] = stabilise({(sum[k][3] * sum[k][2] - sum[k][4] * sum[k][1]) / det,
                                        (sum[k][4] * sum[k][0] - sum[k][3] * sum[k][1]) / det});
            }
        }
    }
    for (int k = 0; k < 8; k++) {
        coefs[k * 2] = clamp16(static_cast<int>(std::lround(centres[k].a1 * 2048)));
        coefs[k * 2 + 1] = clamp16(static_cast<int>(std::lround(centres[k].a2 * 2048)));
    }
}

struct Encoded {
    QByteArray bytes;
    qint16 coefs[16];
    // Decoder history (last, second to last) before each sample, as the console will reconstruct it.
    QVector<qint16> decoded;
};

Encoded encodeDsp(const QVector<qint16> &pcm) {
    Encoded result;
    findCoefficients(pcm, result.coefs);
    const int total = pcm.size();
    result.bytes = QByteArray(dspBytes(total), 0);
    result.decoded.resize(total);
    int h1 = 0, h2 = 0;
    for (int start = 0, frame = 0; start < total; start += 14, frame++) {
        const int count = std::min(14, total - start);
        double bestError = -1;
        quint8 bestHeader = 0;
        int bestNibbles[14] = {0};
        int bestSamples[14] = {0};
        for (int k = 0; k < 8; k++) {
            const int c1 = result.coefs[k * 2], c2 = result.coefs[k * 2 + 1];
            // Estimate the scale from the prediction error on the original signal.
            double peak = 0;
            int p1 = h1, p2 = h2;
            for (int i = 0; i < count; i++) {
                const int x = pcm[start + i];
                peak = std::max(peak, std::abs(x - (static_cast<double>(c1) * p1 + static_cast<double>(c2) * p2) / 2048.0));
                p2 = p1;
                p1 = x;
            }
            int estimate = 0;
            while (estimate < 12 && peak > 7.0 * (1 << estimate)) {
                estimate++;
            }
            for (int shift = std::max(0, estimate - 1); shift <= std::min(12, estimate + 1); shift++) {
                double error = 0;
                int d1 = h1, d2 = h2;
                int nibbles[14] = {0}, samples[14] = {0};
                for (int i = 0; i < count; i++) {
                    const qint64 prediction = static_cast<qint64>(c1) * d1 + static_cast<qint64>(c2) * d2;
                    const double residual = pcm[start + i] * 2048.0 - prediction;
                    const int nibble = std::max(-8, std::min(7, static_cast<int>(std::lround(residual / (2048.0 * (1 << shift))))));
                    const qint64 value = (static_cast<qint64>(nibble) * (1 << shift) * 2048 + 1024 + prediction) >> 11;
                    const int sample = static_cast<int>(std::max<qint64>(-32768, std::min<qint64>(32767, value)));
                    const double difference = pcm[start + i] - sample;
                    error += difference * difference;
                    nibbles[i] = nibble;
                    samples[i] = sample;
                    d2 = d1;
                    d1 = sample;
                }
                if (bestError < 0 || error < bestError) {
                    bestError = error;
                    bestHeader = static_cast<quint8>((k << 4) | shift);
                    std::copy(nibbles, nibbles + 14, bestNibbles);
                    std::copy(samples, samples + 14, bestSamples);
                }
            }
        }
        result.bytes[frame * 8] = static_cast<char>(bestHeader);
        for (int i = 0; i < count; i++) {
            const int position = frame * 8 + 1 + i / 2;
            result.bytes[position] = static_cast<char>(result.bytes[position] | ((bestNibbles[i] & 0x0F) << ((i & 1) ? 0 : 4)));
            result.decoded[start + i] = static_cast<qint16>(bestSamples[i]);
            h2 = h1;
            h1 = bestSamples[i];
        }
    }
    return result;
}

// ------------------------------------------------------------------ Writers

// Little-endian output with random access.
struct Writer {
    QByteArray data;

    void reserveTo(qint64 end) {
        if (data.size() < end) {
            data.append(end - data.size(), '\0');
        }
    }
    void u8(qint64 o, quint8 v) { reserveTo(o + 1); data[o] = static_cast<char>(v); }
    void u16(qint64 o, quint16 v) { reserveTo(o + 2); qToLittleEndian(v, data.data() + o); }
    void u32(qint64 o, quint32 v) { reserveTo(o + 4); qToLittleEndian(v, data.data() + o); }
    void bytes(qint64 o, const QByteArray &b) { reserveTo(o + b.size()); data.replace(o, b.size(), b); }
    // A typed offset, the reference structure of Nintendo's containers.
    void ref(qint64 o, quint16 type, qint32 offset) { u16(o, type); u16(o + 2, 0); u32(o + 4, static_cast<quint32>(offset)); }
};

qint64 align(qint64 value, qint64 to) {
    return (value + to - 1) / to * to;
}

QByteArray pcm16Bytes(const QVector<qint16> &pcm) {
    QByteArray bytes(pcm.size() * 2, 0);
    for (int i = 0; i < pcm.size(); i++) {
        qToLittleEndian(pcm[i], bytes.data() + i * 2);
    }
    return bytes;
}

// Coefficients plus the decoder state at the start and at the loop point.
void writeDspInfo(Writer &w, qint64 o, const Encoded &e, int loopSample) {
    for (int i = 0; i < 16; i++) {
        w.u16(o + i * 2, static_cast<quint16>(e.coefs[i]));
    }
    w.u16(o + 0x20, e.bytes.isEmpty() ? 0 : static_cast<quint8>(e.bytes[0]));
    w.u16(o + 0x22, 0);
    w.u16(o + 0x24, 0);
    w.u16(o + 0x26, static_cast<quint8>(e.bytes[loopSample / 14 * 8]));
    w.u16(o + 0x28, loopSample >= 1 ? static_cast<quint16>(e.decoded[loopSample - 1]) : 0);
    w.u16(o + 0x2A, loopSample >= 2 ? static_cast<quint16>(e.decoded[loopSample - 2]) : 0);
    w.u16(o + 0x2C, 0);
}

// Loop points clamped to the audio, and trimmed to the loop end.
Data prepared(const Data &source) {
    Data audio = source;
    const int total = audio.samples();
    if (audio.loopEnd <= 0 || audio.loopEnd > total) {
        audio.loopEnd = total;
    }
    if (audio.loopStart < 0 || audio.loopStart >= audio.loopEnd) {
        audio.loopStart = 0;
    }
    if (audio.loop && audio.loopEnd < total) {
        for (auto &channel : audio.channels) {
            channel.resize(audio.loopEnd);
        }
    }
    return audio;
}

} // namespace

QByteArray toBcstm(const Data &source, Codec codec) {
    if (!source.isValid()) {
        return QByteArray();
    }
    Data audio = prepared(source.channels.size() > 2 ? convert(source, 0, 2) : source);
    const bool adpcm = codec == Codec::ADPCM;
    const int channels = audio.channels.size();
    // ADPCM loops start on frame boundaries. Moving only the start back would make the jump
    // click, so both ends move forward instead and the loop's first samples are repeated after
    // its end: the loop keeps its length and its seam.
    if (adpcm && audio.loop && audio.loopStart % 14 != 0) {
        const int shift = 14 - audio.loopStart % 14;
        const int length = audio.samples() - audio.loopStart;
        for (auto &channel : audio.channels) {
            for (int i = 0; i < shift; i++) {
                channel.append(channel[audio.loopStart + i % length]);
            }
        }
        audio.loopStart += shift;
        audio.loopEnd += shift;
    }
    const int loopStart = audio.loop ? audio.loopStart : 0;
    const int samples = audio.samples();
    const int blockSize = 0x2000;
    const int blockSamples = adpcm ? 0x3800 : 0x1000;
    const int blocks = (samples + blockSamples - 1) / blockSamples;
    const int lastSamples = samples - (blocks - 1) * blockSamples;
    const int lastSize = adpcm ? static_cast<int>(dspBytes(lastSamples)) : lastSamples * 2;
    const int lastPadded = static_cast<int>(align(lastSize, 0x20));

    QVector<Encoded> encoded;
    QVector<QByteArray> streams;
    for (const auto &channel : audio.channels) {
        if (adpcm) {
            encoded.append(encodeDsp(channel));
            streams.append(encoded.last().bytes);
        } else {
            streams.append(pcm16Bytes(channel));
        }
    }

    Writer w;
    // INFO block: references, stream info, track table, channel table.
    const qint64 info = 0x40;
    const qint64 base = info + 8;
    const qint64 stream = base + 24;
    const qint64 tracks = stream + 0x38;
    const qint64 track = tracks + 12;
    const qint64 trackSize = align(0x0C + 4 + channels, 4);
    const qint64 table = track + trackSize;
    const qint64 channelInfos = table + 4 + channels * 8;
    const qint64 dspInfos = channelInfos + channels * 8;
    const qint64 infoEnd = adpcm ? dspInfos + channels * 0x2E : dspInfos;
    const qint64 infoSize = align(infoEnd - info, 0x20);

    w.bytes(info, "INFO");
    w.u32(info + 4, infoSize);
    w.ref(base, 0x4100, stream - base);
    w.ref(base + 8, 0x0101, tracks - base);
    w.ref(base + 16, 0x0101, table - base);

    w.u8(stream, adpcm ? 2 : 1);
    w.u8(stream + 1, audio.loop ? 1 : 0);
    w.u8(stream + 2, channels);
    w.u8(stream + 3, 0);
    const quint32 fields[] = {static_cast<quint32>(audio.rate), static_cast<quint32>(loopStart), static_cast<quint32>(samples),
        static_cast<quint32>(blocks), static_cast<quint32>(blockSize), static_cast<quint32>(blockSamples),
        static_cast<quint32>(lastSize), static_cast<quint32>(lastSamples), static_cast<quint32>(lastPadded), 4u,
        static_cast<quint32>(blockSamples)};
    for (int i = 0; i < 11; i++) {
        w.u32(stream + 4 + i * 4, fields[i]);
    }
    w.ref(stream + 0x30, 0x1F00, 0x18);

    w.u32(tracks, 1);
    w.ref(tracks + 4, 0x4101, track - tracks);
    w.u8(track, 127);
    w.u8(track + 1, 64);
    w.ref(track + 4, 0x0100, 0x0C);
    w.u32(track + 0x0C, channels);
    for (int c = 0; c < channels; c++) {
        w.u8(track + 0x10 + c, c);
    }

    w.u32(table, channels);
    for (int c = 0; c < channels; c++) {
        const qint64 channelInfo = channelInfos + c * 8;
        w.ref(table + 4 + c * 8, 0x4102, channelInfo - table);
        if (adpcm) {
            const qint64 dsp = dspInfos + c * 0x2E;
            w.ref(channelInfo, 0x0300, dsp - channelInfo);
            writeDspInfo(w, dsp, encoded[c], loopStart);
        } else {
            w.ref(channelInfo, 0, -1);
        }
    }
    w.reserveTo(info + infoSize);

    // SEEK block: decoder history at the start of each block.
    const qint64 seek = info + infoSize;
    const qint64 seekSize = adpcm ? align(8 + static_cast<qint64>(blocks) * channels * 4, 0x20) : 0;
    if (adpcm) {
        w.bytes(seek, "SEEK");
        w.u32(seek + 4, seekSize);
        for (int b = 0; b < blocks; b++) {
            const int at = b * blockSamples;
            for (int c = 0; c < channels; c++) {
                const qint64 o = seek + 8 + (static_cast<qint64>(b) * channels + c) * 4;
                w.u16(o, at >= 1 ? static_cast<quint16>(encoded[c].decoded[at - 1]) : 0);
                w.u16(o + 2, at >= 2 ? static_cast<quint16>(encoded[c].decoded[at - 2]) : 0);
            }
        }
        w.reserveTo(seek + seekSize);
    }

    // DATA block: interleaved blocks, starting 0x20 into the section.
    const qint64 data = seek + seekSize;
    const qint64 dataSize = 0x20 + static_cast<qint64>(blocks - 1) * blockSize * channels + static_cast<qint64>(lastPadded) * channels;
    w.reserveTo(data + dataSize);
    w.bytes(data, "DATA");
    w.u32(data + 4, dataSize);
    for (int b = 0; b < blocks; b++) {
        const bool last = b == blocks - 1;
        for (int c = 0; c < channels; c++) {
            const qint64 o = data + 0x20 + static_cast<qint64>(b) * blockSize * channels + static_cast<qint64>(c) * (last ? lastPadded : blockSize);
            w.bytes(o, streams[c].mid(static_cast<qint64>(b) * blockSize, last ? lastSize : blockSize));
        }
    }

    // File header.
    w.bytes(0, "CSTM");
    w.u16(4, 0xFEFF);
    w.u16(6, 0x40);
    w.u32(8, 0x02000000);
    w.u32(12, w.data.size());
    w.u16(16, adpcm ? 3 : 2);
    qint64 entry = 0x14;
    auto section = [&w, &entry](quint16 type, qint64 offset, qint64 size) {
        w.ref(entry, type, offset);
        w.u32(entry + 8, size);
        entry += 12;
    };
    section(0x4000, info, infoSize);
    if (adpcm) {
        section(0x4001, seek, seekSize);
    }
    section(0x4002, data, dataSize);
    return w.data;
}

QByteArray toBcwav(const Data &source, Codec codec) {
    if (!source.isValid()) {
        return QByteArray();
    }
    Data audio = prepared(source.channels.size() > 2 ? convert(source, 0, 2) : source);
    const bool adpcm = codec == Codec::ADPCM;
    const int channels = audio.channels.size();
    const int samples = audio.samples();
    const int loopStart = audio.loop ? audio.loopStart : 0;

    QVector<Encoded> encoded;
    QVector<QByteArray> streams;
    for (const auto &channel : audio.channels) {
        if (adpcm) {
            encoded.append(encodeDsp(channel));
            streams.append(encoded.last().bytes);
        } else {
            streams.append(pcm16Bytes(channel));
        }
    }

    const qint64 headerSize = 0x40;
    const qint64 tableSize = 4 + channels * 8;
    const qint64 infoSize = align(8 + 0x14 + tableSize + channels * 0x14 + (adpcm ? channels * 0x2E : 0), 0x20);
    const qint64 data = align(headerSize + infoSize, 0x20);
    QVector<qint64> offsets;
    qint64 cursor = 0;
    for (const QByteArray &stream : streams) {
        cursor = align(cursor, 0x20);
        offsets.append(cursor);
        cursor += stream.size();
    }
    const qint64 dataSize = align(0x20 + cursor, 0x20);

    Writer w;
    w.reserveTo(data + dataSize);
    w.bytes(0, "CWAV");
    w.u16(4, 0xFEFF);
    w.u16(6, headerSize);
    w.u32(8, 0x02010000);
    w.u32(12, data + dataSize);
    w.u16(16, 2);
    w.ref(0x14, 0x7000, headerSize);
    w.u32(0x1C, infoSize);
    w.ref(0x20, 0x7001, data);
    w.u32(0x28, dataSize);

    const qint64 info = headerSize;
    w.bytes(info, "INFO");
    w.u32(info + 4, infoSize);
    w.u8(info + 8, adpcm ? 2 : 1);
    w.u8(info + 9, audio.loop ? 1 : 0);
    w.u32(info + 12, audio.rate);
    w.u32(info + 16, loopStart);
    w.u32(info + 20, samples);
    const qint64 table = info + 0x1C;
    w.u32(table, channels);
    const qint64 channelInfos = table + tableSize;
    const qint64 dspInfos = channelInfos + channels * 0x14;
    for (int c = 0; c < channels; c++) {
        const qint64 entry = channelInfos + c * 0x14;
        w.ref(table + 4 + c * 8, 0x7100, entry - table);
        w.ref(entry, 0x1F00, offsets[c] + 0x18);
        if (adpcm) {
            const qint64 dsp = dspInfos + c * 0x2E;
            w.ref(entry + 8, 0x0300, dsp - entry);
            writeDspInfo(w, dsp, encoded[c], loopStart);
        } else {
            w.ref(entry + 8, 0, -1);
        }
    }
    w.bytes(data, "DATA");
    w.u32(data + 4, dataSize);
    for (int c = 0; c < channels; c++) {
        w.bytes(data + 0x20 + offsets[c], streams[c]);
    }
    return w.data;
}

QByteArray toWav(const Data &audio) {
    if (!audio.isValid()) {
        return QByteArray();
    }
    const int channels = audio.channels.size();
    const qint64 length = static_cast<qint64>(audio.samples()) * channels * 2;
    Writer w;
    w.reserveTo(44 + length);
    w.bytes(0, "RIFF");
    w.u32(4, 36 + length);
    w.bytes(8, "WAVEfmt ");
    w.u32(16, 16);
    w.u16(20, 1);
    w.u16(22, channels);
    w.u32(24, audio.rate);
    w.u32(28, audio.rate * channels * 2);
    w.u16(32, channels * 2);
    w.u16(34, 16);
    w.bytes(36, "data");
    w.u32(40, length);
    char *out = w.data.data() + 44;
    for (int i = 0; i < audio.samples(); i++) {
        for (int c = 0; c < channels; c++, out += 2) {
            qToLittleEndian(audio.channels[c][i], out);
        }
    }
    return w.data;
}

Data convert(const Data &source, int rate, int channels) {
    Data audio = source;
    if (!audio.isValid()) {
        return audio;
    }
    if (channels == 1 && audio.channels.size() > 1) {
        QVector<qint16> mix(audio.samples());
        for (int i = 0; i < mix.size(); i++) {
            int sum = 0;
            for (const auto &channel : audio.channels) {
                sum += channel[i];
            }
            mix[i] = static_cast<qint16>(sum / audio.channels.size());
        }
        audio.channels = {mix};
    } else if (channels == 2) {
        if (audio.channels.size() == 1) {
            audio.channels.append(audio.channels.first());
        }
        audio.channels.resize(2);
    }
    if (rate > 0 && rate != audio.rate) {
        const double ratio = static_cast<double>(rate) / audio.rate;
        for (auto &channel : audio.channels) {
            QVector<qint16> input = channel;
            if (ratio < 1) {
                // A short moving average limits aliasing when lowering the rate.
                const int width = static_cast<int>(std::ceil(1 / ratio));
                for (int i = 0; i < input.size(); i++) {
                    int sum = 0, count = 0;
                    for (int j = std::max(0, i - width / 2); j <= std::min<int>(input.size() - 1, i + width / 2); j++, count++) {
                        sum += channel[j];
                    }
                    input[i] = static_cast<qint16>(sum / count);
                }
            }
            const int length = std::max(1, static_cast<int>(std::floor(input.size() * ratio)));
            channel.resize(length);
            const int end = input.size() - 1;
            for (int i = 0; i < length; i++) {
                const double position = i / ratio;
                const int n = std::min(static_cast<int>(position), end);
                const double t = position - n;
                const double p0 = input[std::max(n - 1, 0)], p1 = input[n], p2 = input[std::min(n + 1, end)], p3 = input[std::min(n + 2, end)];
                const double v = 0.5 * (2 * p1 + (-p0 + p2) * t + (2 * p0 - 5 * p1 + 4 * p2 - p3) * t * t + (-p0 + 3 * p1 - 3 * p2 + p3) * t * t * t);
                channel[i] = clamp16(static_cast<int>(std::lround(v)));
            }
        }
        audio.loopStart = static_cast<int>(std::lround(audio.loopStart * ratio));
        audio.loopEnd = std::min(static_cast<int>(std::lround(audio.loopEnd * ratio)), audio.samples());
        audio.rate = rate;
    }
    return audio;
}

static QStringList suffixes() {
    return {"wav", "mp3", "ogg", "bcstm", "bfstm", "brstm", "bcwav", "bfwav", "dsp", "idsp", "adx", "hps"};
}

QString importFilter() {
    QStringList patterns;
    for (const QString &suffix : suffixes()) {
        patterns << "*." + suffix;
    }
    return QObject::tr("Audio files (%1)").arg(patterns.join(' '));
}

bool isSupported(const QString &path) {
    return suffixes().contains(QFileInfo(path).suffix().toLower());
}

// Text of an ID3v2 frame, whose first byte names its encoding.
static QString id3Text(const QByteArray &frame) {
    if (frame.size() < 2) {
        return QString();
    }
    const int encoding = frame[0];
    QByteArray body = frame.mid(1);
    QString text;
    if (encoding == 1 || encoding == 2) {
        bool big = encoding == 2;
        if (body.startsWith("\xfe\xff") || body.startsWith("\xff\xfe")) {
            big = body.startsWith("\xfe\xff");
            body.remove(0, 2);
        }
        for (int i = 0; i + 1 < body.size(); i += 2) {
            const ushort unit = big ? qFromBigEndian<quint16>(body.constData() + i) : qFromLittleEndian<quint16>(body.constData() + i);
            if (unit != 0) {
                text += QChar(unit);
            }
        }
    } else {
        text = encoding == 3 ? QString::fromUtf8(body) : QString::fromLatin1(body);
        text.remove(QChar(0));
    }
    return text.trimmed();
}

QString title(const QString &path) {
    QString artist, name;
    QFile file(path);
    if (file.open(QIODevice::ReadOnly) && file.size() < 256 * 1024 * 1024) {
        const QByteArray bytes = file.readAll();
        if (bytes.startsWith("ID3") && bytes.size() > 10) {
            const int version = bytes[3];
            auto syncsafe = [&bytes](int at) {
                return (quint8(bytes[at]) & 0x7f) << 21 | (quint8(bytes[at + 1]) & 0x7f) << 14 | (quint8(bytes[at + 2]) & 0x7f) << 7 | (quint8(bytes[at + 3]) & 0x7f);
            };
            const qint64 end = std::min<qint64>(10 + syncsafe(6), bytes.size());
            for (qint64 at = 10; version >= 3 && at + 10 <= end;) {
                const qint64 size = version >= 4 ? syncsafe(at + 4) : qFromBigEndian<quint32>(bytes.constData() + at + 4);
                if (size <= 0 || at + 10 + size > end) {
                    break;
                }
                const QByteArray id = bytes.mid(at, 4);
                if (id == "TIT2") {
                    name = id3Text(bytes.mid(at + 10, size));
                } else if (id == "TPE1") {
                    artist = id3Text(bytes.mid(at + 10, size));
                }
                at += 10 + size;
            }
        }
        if (name.isEmpty() && bytes.size() > 128 && bytes.mid(bytes.size() - 128, 3) == "TAG") {
            auto field = [&bytes](int from) { QByteArray b = bytes.mid(bytes.size() - 128 + from, 30); return QString::fromLatin1(b.left(b.indexOf('\0') < 0 ? 30 : b.indexOf('\0'))).trimmed(); };
            name = field(3);
            artist = field(33);
        }
        if (bytes.startsWith("OggS")) {
            int error = 0;
            stb_vorbis *vorbis = stb_vorbis_open_memory(reinterpret_cast<const unsigned char*>(bytes.constData()), bytes.size(), &error, nullptr);
            if (vorbis != nullptr) {
                stb_vorbis_comment comments = stb_vorbis_get_comment(vorbis);
                for (int i = 0; i < comments.comment_list_length; i++) {
                    const QString entry = QString::fromUtf8(comments.comment_list[i]);
                    if (entry.startsWith("TITLE=", Qt::CaseInsensitive)) {
                        name = entry.mid(6).trimmed();
                    } else if (entry.startsWith("ARTIST=", Qt::CaseInsensitive)) {
                        artist = entry.mid(7).trimmed();
                    }
                }
                stb_vorbis_close(vorbis);
            }
        }
        if (bytes.startsWith("RIFF")) {
            for (const char *tag : {"INAM", "IART"}) {
                const qint64 at = bytes.indexOf(tag, 12);
                if (at > 0 && at + 8 < bytes.size()) {
                    const quint32 size = std::min<quint32>(qFromLittleEndian<quint32>(bytes.constData() + at + 4), 512);
                    QByteArray value = bytes.mid(at + 8, size);
                    const QString text = QString::fromUtf8(value.constData()).trimmed();
                    (qstrcmp(tag, "INAM") == 0 ? name : artist) = text;
                }
            }
        }
    }
    if (name.isEmpty()) {
        return QFileInfo(path).completeBaseName();
    }
    return artist.isEmpty() ? name : artist + " - " + name;
}

Data decode(const QByteArray &bytes, const QString &suffix, QString *error) {
    try {
        const QString type = suffix.toLower();
        const QByteArray magic = bytes.left(4);
        // Trust the contents over the extension where the format identifies itself.
        if (magic == "RIFF") return readWav(bytes);
        if (magic == "OggS") return readOgg(bytes);
        if (magic == "CSTM" || magic == "FSTM") return readStream(bytes);
        if (magic == "CWAV" || magic == "FWAV") return readWave(bytes);
        if (magic == "RSTM") return readBrstm(bytes);
        if (magic == "IDSP") return readIdsp(bytes);
        if (magic == " HAL") return readHps(bytes);
        if (type == "adx") return readAdx(bytes);
        if (type == "dsp") return readDsp(bytes);
        if (type == "mp3") return readMp3(bytes);
        fail(QObject::tr("This audio format is not supported."));
    } catch (const Failure &failure) {
        if (error != nullptr) {
            *error = failure.message;
        }
    } catch (const std::bad_alloc &) {
        if (error != nullptr) {
            *error = QObject::tr("The file is too large to load.");
        }
    }
    return Data();
}

Data load(const QString &path, QString *error) {
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        if (error != nullptr) {
            *error = file.errorString();
        }
        return Data();
    }
    if (file.size() > 256 * 1024 * 1024) {
        if (error != nullptr) {
            *error = QObject::tr("The file is too large to load.");
        }
        return Data();
    }
    return decode(file.readAll(), QFileInfo(path).suffix(), error);
}

} // namespace Audio
