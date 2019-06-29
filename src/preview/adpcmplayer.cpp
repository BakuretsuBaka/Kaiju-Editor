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

#include "../preview/adpcmplayer.h"

AdpcmPlayer::AdpcmPlayer(QWidget *parent) : QWidget(parent) {
    _player = nullptr;
    _vgmstream = nullptr;
    _vgmstreamFound = true;
    _mediaStream = nullptr;
    _looptimer = new QTimer();
    _looptimer->setTimerType(Qt::PreciseTimer);
    _loopstart = 0;
    _loopend = -1;
}

AdpcmPlayer::~AdpcmPlayer() {
    delete _looptimer;
    if (_mediaStream != nullptr) {
        _mediaStream->close();
        delete _mediaStream;
    }
    if (_player != nullptr) {
        delete _player;
    }
    if (_vgmstream != nullptr) {
        delete _vgmstream;
    }
}

void AdpcmPlayer::loadFile(QString filepath) {
    if (_mediaStream != nullptr) {
        _mediaStream->close();
        delete _mediaStream;
        _mediaStream = nullptr;
    }
    if (_player != nullptr) {
        _player->setMedia(QMediaContent());
        delete _player;
        _player = nullptr;
    }
    _filepath = filepath;
    disconnect(_looptimer, &QTimer::timeout, this, &AdpcmPlayer::onLoop);
    if (_vgmstreamFound) {
        getLoop();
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

void AdpcmPlayer::setVgmstreamAvailable(bool value) {
    _vgmstreamFound = value;
}

bool AdpcmPlayer::isPlaying() {
    return _player == nullptr ? false : _player->state() == QMediaPlayer::PlayingState;
}

void AdpcmPlayer::play() {
    if (!_filepath.isEmpty()) {
        if (_loopend > _loopstart && _loopenabled) {
            _looptimer->start();
        }
        _player->play();
    }
}

void AdpcmPlayer::pause() {
    if (_loopend > _loopstart && _loopenabled) {
        float remaining = _looptimer->remainingTime();
        _looptimer->stop();
        _looptimer->setInterval(remaining);
    }
    if (_player != nullptr) {
        _player->pause();
    }
}

void AdpcmPlayer::reset() {
    if (_loopend > _loopstart && _loopenabled) {
        _looptimer->stop();
        _looptimer->setInterval(_loopend);
    }
    if (_player != nullptr) {
        _player->stop();
    }
}

void AdpcmPlayer::unload() {
    reset();

    _filepath = "";
    if (_mediaStream != nullptr) {
        _mediaStream->close();
        delete _mediaStream;
        _mediaStream = nullptr;
    }
    if (_player != nullptr) {
        _player->setMedia(QMediaContent());
        delete _player;
        _player = nullptr;
    }
    _description = "";
}

void AdpcmPlayer::getLoop() {
    if (_vgmstream != nullptr) {
        delete _vgmstream;
    }
    _vgmstream = new QProcess();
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
        QRegExp totalRx("stream total samples: ([0-9]+) \\(");
        totalRx.indexIn(_description, 0);
        _numsamples = totalRx.cap(1).toLongLong();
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
            _loopend = _numsamples * 1000 / samplerate;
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
        _player = new QMediaPlayer(this);
        connect(_player, &QMediaPlayer::positionChanged, this, &AdpcmPlayer::positionChanged);
        connect(_player, &QMediaPlayer::durationChanged, this, &AdpcmPlayer::durationChanged);
        QByteArray audioData(_vgmstream->readAllStandardOutput());
        _mediaStream = new QBuffer();
        _mediaStream->setData(audioData);
        _mediaStream->open(QIODevice::ReadOnly);
        _player->setMedia(QMediaContent(), _mediaStream);
        if (_loopend > _loopstart && _loopenabled) {
            _looptimer->setInterval(_loopend);
            connect(_looptimer, &QTimer::timeout, this, &AdpcmPlayer::onLoop);
        } else {
            connect(_player, &QMediaPlayer::mediaStatusChanged, this, &AdpcmPlayer::onMediaEnd);
        }

        emit fileLoaded();
    }
    _vgmstream->close();
    delete _vgmstream;
    _vgmstream = nullptr;
}

void AdpcmPlayer::onMediaEnd(QMediaPlayer::MediaStatus status) {
    if (status == QMediaPlayer::EndOfMedia) {
        emit mediaEnd();
    }
}

void AdpcmPlayer::onLoop() {
    if (_loopend > _loopstart && _loopenabled) {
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
