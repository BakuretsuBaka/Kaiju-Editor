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

#ifndef CONSOLEBUTTON_H
#define CONSOLEWIDGET_H

#include <QAbstractButton>
#include <QPixmap>
#include <QImage>

class ConsoleButton : public QAbstractButton {
    Q_OBJECT
    public:
        explicit ConsoleButton(QWidget *parent = 0);

        void setIcon(QString path);
        void setBase(QString base, QString down);

    public slots:
        void updateChecked(bool isVisible);

    protected:
        void paintEvent(QPaintEvent *event);
        void mouseMoveEvent(QMouseEvent *event);

    private:
        QPixmap _normal;
        QPixmap _pressed;
        QPixmap _icon;
        QImage _iconon;
        QImage _iconoff;
};

#endif // CONSOLEBUTTON_H
