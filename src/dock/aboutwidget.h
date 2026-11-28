// This file is part of Kaiju Editor, a fork of Kame Editor.
// Copyright (C) 2019 beelzy
//
// Kaiju Editor is free software under the GNU GPL v3 or later.

#ifndef ABOUTWIDGET_H
#define ABOUTWIDGET_H

#include <QFrame>
#include <QCoreApplication>

class AboutWidget : public QFrame {
    Q_DECLARE_TR_FUNCTIONS(AboutWidget)

    public:
        AboutWidget(QWidget *parent = 0);
};

#endif // ABOUTWIDGET_H
