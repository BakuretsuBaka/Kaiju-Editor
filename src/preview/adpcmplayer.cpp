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

#include <QBuffer>

#include "../preview/adpcmplayer.h"

AdpcmPlayer::AdpcmPlayer(QWidget *parent) : QWidget(parent) {
    _player = new QMediaPlayer(this);
    _vgmstream = new QProcess();
    _looptimer = new QTimer();
    _looptimer->setTimerType(Qt::PreciseTimer);
    _loopstart = 0;
    _loopend = -1;
    _audioData = new QByteArray();

    connect(_player, &QMediaPlayer::positionChanged, this, &AdpcmPlayer::positionChanged);
    connect(_player, &QMediaPlayer::durationChanged, this, &AdpcmPlayer::durationChanged);
}

AdpcmPlayer::~AdpcmPlayer() {
    delete _audioData;
    delete _looptimer;
    delete _player;
    delete _vgmstream;
}

void AdpcmPlayer::loadFile(QString filepath) {
    _filepath = filepath;
    disconnect(_looptimer, &QTimer::timeout, this, &AdpcmPlayer::onLoop);
    getLoop();
}

QString AdpcmPlayer::filepath() {
    return _filepath;
}

bool AdpcmPlayer::isPlaying() {
    return _player->state() == QMediaPlayer::PlayingState;
}

void AdpcmPlayer::play() {
    if (!_filepath.isEmpty()) {
        if (_loopend > _loopstart) {
            _looptimer->start();
        }
        _player->play();
    }
}

void AdpcmPlayer::pause() {
    if (_loopend > _loopstart) {
        float remaining = _looptimer->remainingTime();
        _looptimer->stop();
        _looptimer->setInterval(remaining);
    }
    _player->pause();
}

void AdpcmPlayer::reset() {
    if (_loopend > _loopstart) {
        _looptimer->stop();
        _looptimer->setInterval(_loopend);
    }
    _player->stop();
}

void AdpcmPlayer::unload() {
    reset();

    _filepath = "";
    _player->setMedia(QMediaContent());
    _description = "";
    _audioData->clear();
}

void AdpcmPlayer::getLoop() {
    connect(_vgmstream, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished), this, &AdpcmPlayer::metadataCallback);
    _vgmstream->start("vgmstream_cli", QStringList() << "-m" << _filepath);
}

void AdpcmPlayer::metadataCallback(int exitcode, QProcess::ExitStatus exitstatus) {
    disconnect(_vgmstream, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished), this, &AdpcmPlayer::metadataCallback);
    if (exitcode == 0 && exitstatus == QProcess::NormalExit) {
        _loopstart = 0;
        _loopend = -1;
        _description = _vgmstream->readAllStandardOutput();
        QRegExp regex("sample rate: ([0-9]+) Hz");
        regex.indexIn(_description, 0);
        int samplerate = regex.cap(1).toInt();
        if (_description.contains("loop start:")) {
            QRegExp startRx("loop start: ([0-9]+) samples");
            startRx.indexIn(_description, 0);
            _loopstart = startRx.cap(1).toLongLong() * 1000 / samplerate;
        }
        if (_description.contains("loop end:")) {
            QRegExp endRx("loop end: ([0-9]+) samples");
            endRx.indexIn(_description, 0);
            _loopend = endRx.cap(1).toLongLong() * 1000 / samplerate;
        } else if (_loopstart > 0) {
            QRegExp totalRx("stream total samples: ([0-9]+) \\(");
            totalRx.indexIn(_description, 0);
            _loopend = totalRx.cap(1).toLongLong() * 1000 / samplerate;
            qDebug() << "total samples" << _loopend << totalRx.cap(1);
        }

        _vgmstream->close();
        connect(_vgmstream, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished), this, &AdpcmPlayer::vgmstreamCallback);
        _vgmstream->start("vgmstream_cli", QStringList() << "-P" << "-l" << "1" << "-F" << _filepath);
    } else {
        _vgmstream->close();
    }
}

void AdpcmPlayer::vgmstreamCallback(int exitcode, QProcess::ExitStatus statuscode) {
    disconnect(_vgmstream, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished), this, &AdpcmPlayer::vgmstreamCallback);
    if (exitcode == 0 && statuscode == QProcess::NormalExit) {
        delete _audioData;
        _audioData = new QByteArray(_vgmstream->readAllStandardOutput());
        QBuffer *mediaStream = new QBuffer(_player);
        mediaStream->setData(*_audioData);
        mediaStream->open(QIODevice::ReadOnly);
        _player->setMedia(QMediaContent(), mediaStream);
        if (_loopend > _loopstart) {
            _looptimer->setInterval(_loopend);
            connect(_looptimer, &QTimer::timeout, this, &AdpcmPlayer::onLoop);
        } else {
            connect(_player, &QMediaPlayer::mediaStatusChanged, this, &AdpcmPlayer::onMediaEnd);
        }

        emit fileLoaded();
    }
    _vgmstream->close();
}

void AdpcmPlayer::onMediaEnd(QMediaPlayer::MediaStatus status) {
    if (status == QMediaPlayer::EndOfMedia) {
        emit mediaEnd();
    }
}

void AdpcmPlayer::onLoop() {
    if (_loopend > _loopstart) {
        _looptimer->setInterval(_loopend - _loopstart);
        _looptimer->start();
    }
    _player->setPosition(_loopstart);
    _player->play();
}

qint64 AdpcmPlayer::total() {
    return _player->duration();
}

QString AdpcmPlayer::description() {
    return _description;
}
