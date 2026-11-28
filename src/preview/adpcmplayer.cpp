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
}

AdpcmPlayer::~AdpcmPlayer() {
    if (_mediaStream != nullptr) {
        _mediaStream->close();
        delete _mediaStream;
    }
    if (_stream != nullptr) {
        Pa_CloseStream(_stream);
    }
}

void AdpcmPlayer::loadFile(QString filepath) {
    _playing = false;
    if (_mediaStream != nullptr) {
        _mediaStream->close();
        Pa_CloseStream(_stream);
        _streamOpened = false;
        delete _mediaStream;
        _mediaStream = nullptr;
    }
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
    return Pa_IsStreamActive(_stream) == 1 && _playing;
}

QString AdpcmPlayer::errors() {
    return _errors;
}

void AdpcmPlayer::play() {
    if (!_filepath.isEmpty()) {
        _playing = true;
        if (!_streamOpened) {
            openStream();
        } else {
            Pa_StartStream(_stream);
        }
    }
}

void AdpcmPlayer::pause() {
    Pa_StopStream(_stream);
}

void AdpcmPlayer::reset() {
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
    if (_mediaStream != nullptr) {
        _mediaStream->close();
        Pa_CloseStream(_stream);
        _streamOpened = false;
        delete _mediaStream;
        _mediaStream = nullptr;
    }
    _description = "";
}

long long AdpcmPlayer::toMSecs(long long duration) {
    return duration * 1000 * 1000 * _wavscale / _samplerate / _samplerate;
}

// Decodes the whole file to 16 bit PCM; loop points are kept in samples.
void AdpcmPlayer::decode() {
    _errors = "";
    QString error;
    Audio::Data audio = Audio::load(_filepath, &error);
    if (!audio.isValid()) {
        _description = error;
        emit fileError();
        return;
    }
    _samplerate = audio.rate;
    _numsamples = audio.samples();
    _loopstart = audio.loop ? audio.loopStart : 0;
    _loopend = audio.loop ? audio.loopEnd : -1;
    // The sound card gets at most two channels.
    if (audio.channels.size() > 2) {
        audio = Audio::convert(audio, 0, 2);
    }
    _wavnumchannels = audio.channels.size();
    _wavsamplerate = audio.rate;
    _wavbitspersample = 16;
    _sampleFormat = paInt16;
    _wavstart = 0;

    QByteArray pcm = Audio::toWav(audio).mid(44);
    _mediaStream = new QBuffer();
    _mediaStream->setData(pcm);
    _mediaStream->open(QIODevice::ReadOnly);

    QLocale locale = this->locale();
    _description = tr("sample rate: %1 Hz").arg(audio.rate) + "\n"
        + tr("channels: %1").arg(_wavnumchannels) + "\n"
        + tr("length: %1 samples (%2 s)").arg(_numsamples).arg(static_cast<double>(_numsamples) / audio.rate, 0, 'f', 2) + "\n"
        + (audio.loop ? tr("loop: %1 to %2 samples").arg(_loopstart).arg(_loopend) + "\n" : QString())
        + tr("file size: %1").arg(locale.formattedDataSize(QFileInfo(_filepath).size(), 2, QLocale::DataSizeTraditionalFormat)) + "\n";

    _position = 0;
    emit positionChanged(_position);
    emit durationChanged(pcm.size());
    emit fileLoaded();
}

void AdpcmPlayer::openStream() {
    PaStreamParameters outputParameters;
    outputParameters.device = Pa_GetDefaultOutputDevice();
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
        if (_stream) {
            Pa_CloseStream(_stream);
        }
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

int AdpcmPlayer::paStreamCallback(const void *inputBuffer, void *outputBuffer, unsigned long framesPerBuffer, const PaStreamCallbackTimeInfo* timeInfo, PaStreamCallbackFlags statusFlags) {
    int bytespersample = _wavbitspersample / 8;
    unsigned long original = framesPerBuffer;

    // Read data from stream
    qint64 numRead = _mediaStream->read((char*)outputBuffer, framesPerBuffer * _wavnumchannels * bytespersample);
    outputBuffer = (uint8_t*)outputBuffer + numRead * _wavnumchannels * bytespersample;
    // Ensure correct number of bytes are read
    framesPerBuffer -= numRead / bytespersample / _wavnumchannels;

    if (_playing) {
        _position += numRead;
    }
    if (framesPerBuffer > 0) {
        //qDebug() << "fill remaining buffer" << framesPerBuffer << "was" << original << "is" << numRead / bytespersample / _wavnumchannels << original - numRead / bytespersample / _wavnumchannels;
        //memset(outputBuffer, 0, framesPerBuffer * _wavnumchannels * bytespersample);
        emit positionChanged(_position);
        if (_loopstart < _loopend && _loopenabled) {
            _position = _loopstart * _wavnumchannels * bytespersample;
            //qDebug() << "loop" << _wavstart << _position;
            _mediaStream->seek(_wavstart + _position);
            emit positionChanged(_position);
            return paContinue;
        } else {
            emit mediaEnd();
            return paComplete;
        }
    }

    if (_playing) {
        emit positionChanged(_position);
        return paContinue;
    } else {
        _position = 0;
        emit positionChanged(0);
        return paComplete;
    }
}

qint64 AdpcmPlayer::total() {
    return _mediaStream == nullptr ? 0 : _mediaStream->size();
}

QString AdpcmPlayer::description() {
    return _description;
}
