// This file is part of Kame Editor.
// Copyright (C) 2019 beelzy
// 
// Kame Editor is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
// 
// Kame Editor is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
// 
// You should have received a copy of the GNU General Public License
// along with Kame Editor.  If not, see <https://www.gnu.org/licenses/>.

#include <QDebug>
#include <QFileInfo>
#include <QLocale>
#include <QThread>
#include <memory>

#include "../preview/adpcmplayer.h"
#include "../kaiju/audio.h"
#include <portaudio.h>

/*
 * AdpcmPlayer decodes a theme sound (or any supported source file) to PCM and plays and loops it
 * through portaudio.
 */

AdpcmPlayer::AdpcmPlayer(QWidget *parent) : QWidget(parent) {
    _available = true;
    _mediaStream = nullptr;
    _stream = nullptr;
    _streamOpened = false;
    _loopstart = 0;
    _loopend = -1;
    _loopenabled = true;
    _wavstart = 0;
    _position = 0;
    _playing = false;
    _wavscale = 1;
    _numsamples = 0;
    _samplerate = 0;
}

AdpcmPlayer::~AdpcmPlayer() {
    release();
}

// The stream is stopped before its data goes away: the sound card reads it from another thread.
void AdpcmPlayer::release() {
    if (_stream != nullptr) {
        Pa_CloseStream(_stream);
        _stream = nullptr;
    }
    _streamOpened = false;
    delete _mediaStream;
    _mediaStream = nullptr;
}

void AdpcmPlayer::loadFile(QString filepath) {
    _playing = false;
    release();
    _filepath = filepath;
    if (_available) {
        decode();
    }
}

QString AdpcmPlayer::filepath() {
    return _filepath;
}

int AdpcmPlayer::samples() {
    return _numsamples;
}

void AdpcmPlayer::setLooping(bool value) {
    _loopenabled = value;
}

void AdpcmPlayer::setAvailable(bool value) {
    _available = value;
}

bool AdpcmPlayer::isPlaying() {
    // A sound that is still being decoded counts as playing: it starts as soon as it is ready.
    return _playing && ((_loading && _pendingPlay) || Pa_IsStreamActive(_stream) == 1);
}

QString AdpcmPlayer::errors() {
    return _errors;
}

void AdpcmPlayer::play() {
    if (_filepath.isEmpty()) {
        return;
    }
    _playing = true;
    if (_loading) {
        // Starts as soon as the sound is decoded.
        _pendingPlay = true;
        return;
    }
    startPlayback();
}

void AdpcmPlayer::startPlayback() {
    if (!_streamOpened) {
        openStream();
    } else {
        Pa_StartStream(_stream);
    }
}

void AdpcmPlayer::pause() {
    _pendingPlay = false;
    Pa_StopStream(_stream);
}

void AdpcmPlayer::reset() {
    _pendingPlay = false;
    Pa_AbortStream(_stream);
    if (_mediaStream != nullptr && _mediaStream->isOpen()) {
        _mediaStream->seek(_wavstart);
    }
    _position = 0;
    emit positionChanged(_position);
    _playing = false;
}

void AdpcmPlayer::unload() {
    reset();

    _filepath = "";
    // A decode still running for the old file is ignored when it finishes.
    _generation++;
    _loading = false;
    release();
    _description = "";
}

long long AdpcmPlayer::toMSecs(long long duration) {
    return duration * 1000 * 1000 * _wavscale / _samplerate / _samplerate;
}

// Decodes the whole file to 16 bit PCM on a worker thread, so long songs do not freeze the
// window; loop points are kept in samples.
void AdpcmPlayer::decode() {
    _errors = "";
    _loading = true;
    const int generation = ++_generation;
    const QString path = _filepath;
    // The sound card's rate is asked for here: portaudio is only used from this thread.
    const PaDeviceIndex device = Pa_GetDefaultOutputDevice();
    const PaDeviceInfo *info = device == paNoDevice ? nullptr : Pa_GetDeviceInfo(device);
    const int deviceRate = info != nullptr ? static_cast<int>(info->defaultSampleRate) : 0;

    struct Result {
        QString error;
        bool loop = false;
        int rate = 0;
        int samples = 0;
        long long loopStart = 0;
        long long loopEnd = -1;
        int channels = 0;
        int playbackRate = 0;
        long long playbackLoopStart = 0;
        long long playbackLoopEnd = -1;
        QByteArray pcm;
    };
    auto result = std::make_shared<Result>();
    QThread *worker = QThread::create([path, deviceRate, result]() {
        QString error;
        Audio::Data audio = Audio::load(path, &error);
        if (!audio.isValid()) {
            result->error = error.isEmpty() ? QString("?") : error;
            return;
        }
        result->rate = audio.rate;
        result->samples = audio.samples();
        result->loop = audio.loop;
        result->loopStart = audio.loop ? audio.loopStart : 0;
        result->loopEnd = audio.loop ? audio.loopEnd : -1;
        // The sound card gets at most two channels.
        if (audio.channels.size() > 2) {
            audio = Audio::convert(audio, 0, 2);
        }
        result->channels = audio.channels.size();
        result->playbackLoopStart = result->loopStart;
        result->playbackLoopEnd = result->loopEnd;
        // The sound is converted to the sound card's own rate here. Left to the sound library, low
        // rates are fed in tiny pieces that can crackle.
        if (deviceRate >= 8000 && deviceRate != audio.rate) {
            audio = Audio::convert(audio, deviceRate, 0);
            result->playbackLoopStart = result->loop ? audio.loopStart : 0;
            result->playbackLoopEnd = result->loop ? audio.loopEnd : -1;
        }
        result->playbackRate = audio.rate;
        result->pcm = Audio::toWav(audio).mid(44);
    });
    connect(worker, &QThread::finished, worker, &QObject::deleteLater);
    connect(worker, &QThread::finished, this, [this, generation, result]() {
        // Another file was loaded, or this one unloaded, in the meantime.
        if (generation != _generation) {
            return;
        }
        _loading = false;
        if (!result->error.isEmpty()) {
            _description = result->error;
            _pendingPlay = false;
            _playing = false;
            emit fileError();
            return;
        }
        _samplerate = result->rate;
        _numsamples = result->samples;
        _wavnumchannels = result->channels;
        _wavsamplerate = result->playbackRate;
        _wavbitspersample = 16;
        _sampleFormat = paInt16;
        _wavstart = 0;
        _loopstart = result->playbackLoopStart;
        _loopend = result->playbackLoopEnd;

        _mediaStream = new QBuffer();
        _mediaStream->setData(result->pcm);
        _mediaStream->open(QIODevice::ReadOnly);

        // What the user is told about the file, before it is adapted for playback.
        QLocale locale = this->locale();
        _description = tr("sample rate: %1 Hz").arg(result->rate) + "\n"
            + tr("channels: %1").arg(_wavnumchannels) + "\n"
            + tr("length: %1 samples (%2 s)").arg(_numsamples).arg(static_cast<double>(_numsamples) / result->rate, 0, 'f', 2) + "\n"
            + (result->loop ? tr("loop: %1 to %2 samples").arg(result->loopStart).arg(result->loopEnd) + "\n" : QString())
            + tr("file size: %1").arg(locale.formattedDataSize(QFileInfo(_filepath).size(), 2, QLocale::DataSizeTraditionalFormat)) + "\n";

        _position = 0;
        emit positionChanged(_position);
        emit durationChanged(result->pcm.size());
        emit fileLoaded();
        if (_pendingPlay) {
            _pendingPlay = false;
            startPlayback();
        }
    });
    worker->start();
}

void AdpcmPlayer::openStream() {
    PaStreamParameters outputParameters;
    outputParameters.device = Pa_GetDefaultOutputDevice();
    if (_mediaStream == nullptr || outputParameters.device == paNoDevice) {
        _errors = tr("No audio output device is available.");
        emit streamError();
        return;
    }
    outputParameters.channelCount = _wavnumchannels;
    outputParameters.sampleFormat = _sampleFormat;
    outputParameters.suggestedLatency = Pa_GetDeviceInfo( outputParameters.device )->defaultHighOutputLatency;
    outputParameters.hostApiSpecificStreamInfo = NULL;

    //qDebug() << "pa device info" << Pa_GetDeviceCount() << Pa_GetDeviceInfo(outputParameters.device)->name;
    //qDebug() << "opening stream..." << _stream << outputParameters.sampleFormat << outputParameters.channelCount << (outputParameters.device == paNoDevice) << outputParameters.suggestedLatency << _wavsamplerate;
    PaError ret = Pa_OpenStream(&_stream, NULL, &outputParameters, _wavsamplerate, paFramesPerBufferUnspecified, 0, &AdpcmPlayer::paStreamCallback_map, this);
    if (ret != paNoError) {
        _errors = QString("error opening stream ").append(QString::number(ret)).append(" ").append(Pa_GetErrorText(ret));
        qDebug() << _errors;
        _stream = nullptr;
        emit streamError();
        return;
    }
    _errors = "";
    _streamOpened = true;
    Pa_StartStream(_stream);
}

int AdpcmPlayer::paStreamCallback_map(const void *inputBuffer, void *outputBuffer, unsigned long framesPerBuffer, const PaStreamCallbackTimeInfo* timeInfo, PaStreamCallbackFlags statusFlags, void *userData) {
    if(auto self = reinterpret_cast<AdpcmPlayer*>(userData)) {
        return self->paStreamCallback(inputBuffer, outputBuffer, framesPerBuffer, timeInfo, statusFlags);
    }
    return 0;
}

// Fills the whole buffer: jumps from the loop end back to the loop start without a gap, and pads
// the end of a sound with silence.
int AdpcmPlayer::paStreamCallback(const void *, void *outputBuffer, unsigned long framesPerBuffer, const PaStreamCallbackTimeInfo*, PaStreamCallbackFlags) {
    const qint64 frame = _wavnumchannels * (_wavbitspersample / 8);
    char *output = static_cast<char*>(outputBuffer);
    qint64 wanted = framesPerBuffer * frame;
    const bool looping = _loopenabled && _loopend > _loopstart && _loopstart >= 0;
    const qint64 end = looping ? qMin(_mediaStream->size(), _loopend * frame) : _mediaStream->size();
    int result = paContinue;

    while (wanted > 0) {
        const qint64 available = end - _mediaStream->pos();
        const qint64 count = available > 0 ? _mediaStream->read(output, qMin(wanted, available)) : 0;
        if (count > 0) {
            output += count;
            wanted -= count;
        } else if (looping && _loopstart * frame < end) {
            _mediaStream->seek(_loopstart * frame);
        } else {
            memset(output, 0, wanted);
            wanted = 0;
            result = paComplete;
        }
    }
    const int volume = _volume;
    if (volume < 100) {
        short *samples = static_cast<short*>(outputBuffer);
        for (unsigned long i = 0; i < framesPerBuffer * _wavnumchannels; i++) {
            samples[i] = static_cast<short>(samples[i] * volume / 100);
        }
    }
    _position = _mediaStream->pos();
    emit positionChanged(_position);
    if (result == paComplete) {
        emit mediaEnd();
    } else if (!_playing) {
        result = paComplete;
    }
    return result;
}

qint64 AdpcmPlayer::total() {
    return _mediaStream == nullptr ? 0 : _mediaStream->size();
}

QString AdpcmPlayer::description() {
    return _description;
}
