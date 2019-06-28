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

#include "audiowidget.h"
#include "../sourcefile.h"

AudioWidget::AudioWidget(QWidget * parent) : AccordionWidget(parent) {
    _bgmstate = false;
    _state["cursor"] = false;
    _state["launch"] = false;
    _state["folder"] = false;
    _state["close"] = false;
    _state["frame0"] = false;
    _state["frame1"] = false;
    _state["frame2"] = false;
    _state["resume"] = false;
    addConverter();
    addBGM();
    addSFX();
}

AudioWidget::~AudioWidget() {
    delete _bgm;

    qDeleteAll(_sfxes);
}

AudioPicker *AudioWidget::picker(QString name) {
    if (name == "bgm") {
        return _bgm;
    } else {
        return _sfxes[name];
    }
}

void AudioWidget::pauseAll() {
    _bgmstate = _bgm->isPlaying();
    _bgm->pause();
    for (auto key : _sfxes.keys()) {
        _state[key] = _sfxes[key]->isPlaying();
        _sfxes[key]->pause();
    }
}

void AudioWidget::restoreAll() {
    if (_bgmstate) {
        _bgm->play();
    }
    for (auto key : _sfxes.keys()) {
        if (_state[key]) {
            _sfxes[key]->play();
        }
    }
}

void AudioWidget::reset() {
    _bgm->reset();
    for (auto key : _sfxes.keys()) {
        _sfxes[key]->reset();
    }

    SourceFile::recentlyModified = false;
}

void AudioWidget::load() {
    QFileInfo fileInfo(SourceFile::bgm);
    if (!fileInfo.isDir() && fileInfo.exists()) {
        _bgm->loadFile(SourceFile::bgm);
    } else {
        _bgm->reset();
    }

    for (auto key : _sfxes.keys()) {
        fileInfo = QFileInfo(SourceFile::sfxes[key]);
        if (!fileInfo.isDir() && fileInfo.exists()) {
            _sfxes[key]->loadFile(SourceFile::sfxes[key]);
        } else {
            _sfxes[key]->reset();
        }
    }

    SourceFile::recentlyModified = false;
}

void AudioWidget::bgmChanged(bool value) {
    if (value) {
        SourceFile::bgm = _bgm->filepath();

        SourceFile::recentlyModified = true;
    }
}

void AudioWidget::toggleBGM(bool value) {
    if (value) {
        SourceFile::bgm = _bgm->filepath();
    } else {
        SourceFile::bgm = "";
    }

    SourceFile::recentlyModified = true;
}

void AudioWidget::cursorChanged(bool value) {
    if (value) {
        SourceFile::sfxes["cursor"] = _sfxes["cursor"]->filepath();

        SourceFile::recentlyModified = true;
    }
}

void AudioWidget::toggleCursor(bool value) {
    if (value) {
        SourceFile::sfxes["cursor"] = _sfxes["cursor"]->filepath();
    } else {
        SourceFile::sfxes["cursor"] = "";
    }

    SourceFile::recentlyModified = true;
}

void AudioWidget::launchChanged(bool value) {
    if (value) {
        SourceFile::sfxes["launch"] = _sfxes["launch"]->filepath();

        SourceFile::recentlyModified = true;
    }
}

void AudioWidget::toggleLaunch(bool value) {
    if (value) {
        SourceFile::sfxes["launch"] = _sfxes["launch"]->filepath();
    } else {
        SourceFile::sfxes["launch"] = "";
    }

    SourceFile::recentlyModified = true;
}

void AudioWidget::folderChanged(bool value) {
    if (value) {
        SourceFile::sfxes["folder"] = _sfxes["folder"]->filepath();

        SourceFile::recentlyModified = true;
    }
}

void AudioWidget::toggleFolder(bool value) {
    if (value) {
        SourceFile::sfxes["folder"] = _sfxes["folder"]->filepath();
    } else {
        SourceFile::sfxes["folder"] = "";
    }

    SourceFile::recentlyModified = true;
}

void AudioWidget::closeChanged(bool value) {
    if (value) {
        SourceFile::sfxes["close"] = _sfxes["close"]->filepath();

        SourceFile::recentlyModified = true;
    }
}

void AudioWidget::toggleClose(bool value) {
    if (value) {
        SourceFile::sfxes["close"] = _sfxes["close"]->filepath();
    } else {
        SourceFile::sfxes["close"] = "";
    }

    SourceFile::recentlyModified = true;
}

void AudioWidget::frame0Changed(bool value) {
    if (value) {
        SourceFile::sfxes["frame0"] = _sfxes["frame0"]->filepath();

        SourceFile::recentlyModified = true;
    }
}

void AudioWidget::toggleFrame0(bool value) {
    if (value) {
        SourceFile::sfxes["frame0"] = _sfxes["frame0"]->filepath();
    } else {
        SourceFile::sfxes["frame0"] = "";
    }

    SourceFile::recentlyModified = true;
}

void AudioWidget::frame1Changed(bool value) {
    if (value) {
        SourceFile::sfxes["frame1"] = _sfxes["frame1"]->filepath();

        SourceFile::recentlyModified = true;
    }
}

void AudioWidget::toggleFrame1(bool value) {
    if (value) {
        SourceFile::sfxes["frame1"] = _sfxes["frame1"]->filepath();
    } else {
        SourceFile::sfxes["frame1"] = "";
    }

    SourceFile::recentlyModified = true;
}

void AudioWidget::frame2Changed(bool value) {
    if (value) {
        SourceFile::sfxes["frame2"] = _sfxes["frame2"]->filepath();

        SourceFile::recentlyModified = true;
    }
}

void AudioWidget::toggleFrame2(bool value) {
    if (value) {
        SourceFile::sfxes["frame2"] = _sfxes["frame2"]->filepath();
    } else {
        SourceFile::sfxes["frame2"] = "";
    }

    SourceFile::recentlyModified = true;
}

void AudioWidget::resumeChanged(bool value) {
    if (value) {
        SourceFile::sfxes["resume"] = _sfxes["resume"]->filepath();

        SourceFile::recentlyModified = true;
    }
}

void AudioWidget::toggleResume(bool value) {
    if (value) {
        SourceFile::sfxes["resume"] = _sfxes["resume"]->filepath();
    } else {
        SourceFile::sfxes["resume"] = "";
    }

    SourceFile::recentlyModified = true;
}

void AudioWidget::addConverter() {
    createGroup(_accordion, "Converter", "Converts .wav files to .bcstm or .bcwav.", false);
}

void AudioWidget::addBGM() {
    _bgm = new AudioPicker();
    _bgm->setTitle("BGM");
    _bgm->setTooltip(tr("Background music track"));
    _bgm->setAccordionWidget(this);

    int index = createGroup(_accordion, "Background Music", "Looping music track that plays in the background. In .bcstm/.cstm format.", false);
    QFrame *bgmframe = getContent(_accordion, index);
    bgmframe->layout()->addWidget(_bgm);
    _accordion->getContentPane(index)->setMaximumHeight(_bgm->height());

    connect(_bgm, &AudioPicker::stateChanged, this, &AudioWidget::bgmChanged);
    connect(_bgm, &AudioPicker::muteChanged, this, &AudioWidget::toggleBGM);
}

void AudioWidget::addSFX() {
    AudioPicker *cursor = new AudioPicker();
    cursor->setTitle("Cursor");
    cursor->setTooltip(tr("Sound that plays when you move the cursor."));
    cursor->setAccordionWidget(this);
    cursor->acceptBCWAV(true);

    AudioPicker *launch = new AudioPicker();
    launch->setTitle("Launch");
    launch->setTooltip(tr("Sound that plays when opening an application."));
    launch->setAccordionWidget(this);
    launch->acceptBCWAV(true);

    AudioPicker *folder = new AudioPicker();
    folder->setTitle("Folder");
    folder->setTooltip(tr("Sound that plays when creating a folder."));
    folder->setAccordionWidget(this);
    folder->acceptBCWAV(true);

    AudioPicker *close = new AudioPicker();
    close->setTitle("Close");
    close->setTooltip(tr("Sound that plays when closing an application."));
    close->setAccordionWidget(this);
    close->acceptBCWAV(true);

    AudioPicker *frame0 = new AudioPicker();
    frame0->setTitle("Frame 0");
    frame0->setTooltip(tr("Sound that plays when scrolling between bottom screens. Applies to any bottom screen frame type."));
    frame0->setAccordionWidget(this);
    frame0->acceptBCWAV(true);

    AudioPicker *frame1 = new AudioPicker();
    frame1->setTitle("Frame 1");
    frame1->setTooltip(tr("Sound that plays when scrolling between bottom screens. Applies to any bottom screen frame type."));
    frame1->setAccordionWidget(this);
    frame1->acceptBCWAV(true);

    AudioPicker *frame2 = new AudioPicker();
    frame2->setTitle("Frame 2");
    frame2->setTooltip(tr("Sound that plays when scrolling between bottom screens. Applies to any bottom screen frame type."));
    frame2->setAccordionWidget(this);
    frame2->acceptBCWAV(true);

    AudioPicker *resume = new AudioPicker();
    resume->setTitle("Open Lid");
    resume->setTooltip(tr("Sound that plays when opening the 3DS."));
    resume->setAccordionWidget(this);
    resume->acceptBCWAV(true);

    int index = createGroup(_accordion, "Sound Effects", "Sound effects for various theme actions. In .bcwav/.cwav format.", false);
    QFrame *sfxframe = getContent(_accordion, index);
    sfxframe->layout()->addWidget(cursor);
    sfxframe->layout()->addWidget(launch);
    sfxframe->layout()->addWidget(folder);
    sfxframe->layout()->addWidget(close);
    sfxframe->layout()->addWidget(frame0);
    sfxframe->layout()->addWidget(frame1);
    sfxframe->layout()->addWidget(frame2);
    sfxframe->layout()->addWidget(resume);
    _accordion->getContentPane(index)->setMaximumHeight(cursor->height() * 8);

    _sfxes["cursor"] = cursor;
    _sfxes["launch"] = launch;
    _sfxes["folder"] = folder;
    _sfxes["close"] = close;
    _sfxes["frame0"] = frame0;
    _sfxes["frame1"] = frame1;
    _sfxes["frame2"] = frame2;
    _sfxes["resume"] = resume;

    connect(cursor, &AudioPicker::stateChanged, this, &AudioWidget::cursorChanged);
    connect(cursor, &AudioPicker::muteChanged, this, &AudioWidget::toggleCursor);
    connect(launch, &AudioPicker::stateChanged, this, &AudioWidget::launchChanged);
    connect(launch, &AudioPicker::muteChanged, this, &AudioWidget::toggleLaunch);
    connect(folder, &AudioPicker::stateChanged, this, &AudioWidget::folderChanged);
    connect(folder, &AudioPicker::muteChanged, this, &AudioWidget::toggleFolder);
    connect(close, &AudioPicker::stateChanged, this, &AudioWidget::closeChanged);
    connect(close, &AudioPicker::muteChanged, this, &AudioWidget::toggleClose);
    connect(frame0, &AudioPicker::stateChanged, this, &AudioWidget::frame0Changed);
    connect(frame0, &AudioPicker::muteChanged, this, &AudioWidget::toggleFrame0);
    connect(frame1, &AudioPicker::stateChanged, this, &AudioWidget::frame1Changed);
    connect(frame1, &AudioPicker::muteChanged, this, &AudioWidget::toggleFrame1);
    connect(frame2, &AudioPicker::stateChanged, this, &AudioWidget::frame2Changed);
    connect(frame2, &AudioPicker::muteChanged, this, &AudioWidget::toggleFrame2);
    connect(resume, &AudioPicker::stateChanged, this, &AudioWidget::resumeChanged);
    connect(resume, &AudioPicker::muteChanged, this, &AudioWidget::toggleResume);
}
