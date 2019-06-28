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

void AudioWidget::reset() {
    _bgm->reset();
    for (auto key : _sfxes.keys()) {
        _sfxes[key]->reset();
    }
}

void AudioWidget::load() {
    _bgm->loadFile(SourceFile::bgm);
}

void AudioWidget::bgmChanged(bool value) {
    if (value) {
        SourceFile::bgm = _bgm->filepath();

        SourceFile::recentlyModified = true;
    }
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
}
