// This file is part of Kaiju Editor, a fork of Kame Editor.
// Copyright (C) 2019 beelzy
//
// Kaiju Editor is free software under the GNU GPL v3 or later.

#include <QLabel>
#include <QVBoxLayout>

#include "aboutwidget.h"
#include "config.h"
#include "../appearance.h"

AboutWidget::AboutWidget(QWidget *parent) : QFrame(parent) {
    QLabel *logo = new QLabel();
    logo->setPixmap(QPixmap(":/resources/icons/icon-256x256.png").scaled(128, 128, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    logo->setAlignment(Qt::AlignCenter);

    QLabel *text = new QLabel("<h1>Kaiju Editor</h1><p>v" + QString(VERSION) + " &middot; GPLv3+ &middot; " + QString(GIT_VERSION) + "</p>"
        + "<p>" + tr("A fork of <a href='https://gitlab.com/beelzy/kame-editor'>Kame Editor</a> by beelzy, with features inspired by "
                     "<a href='https://github.com/BakuretsuBaka/Umami-3DS-Theme-Editor'>Umami 3DS Theme Editor</a>.") + "</p>"
        + "<h3>" + tr("Credits") + "</h3><p>"
        + tr("Kame Editor programming and graphics: beelzy (the icon is a red version of the Kame Editor logo).<br>Made with Qt and PortAudio.<br>"
             "Other frameworks and libraries: qAccordion, Qt Color Widgets Color Dialog, miniz, tinyobjloader.<br>"
             "Special thanks: Steveice10, usagirei, exelix11, libertyernie, jackoalan, ihaveamac, luigoalma, A Bon, Theme Plaza, Nintendo Homebrew Discord.")
        + "</p>");
    // Links take their color when the text is set, so it is set again when the colors change.
    Appearance::follow(text, [text, content = text->text()]() {
        text->clear();
        text->setText(content);
    });
    text->setWordWrap(true);
    text->setOpenExternalLinks(true);
    text->setAlignment(Qt::AlignHCenter | Qt::AlignTop);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(logo);
    layout->addWidget(text);
    layout->addStretch();
}
