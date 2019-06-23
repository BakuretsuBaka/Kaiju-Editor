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

#ifndef OPENCLOSEBUTTON_H
#define OPENCLOSEBUTTON_H

#include <QAbstractButton>

class OpenCloseButton : public QAbstractButton {
    Q_OBJECT

    public:
        explicit OpenCloseButton(QWidget *parent = 0);
        ~OpenCloseButton();

        static const QColor DEFAULT_DARK_COLOR;
        static const QColor DEFAULT_MAIN_COLOR;
        static const QColor DEFAULT_LIGHT_COLOR;

        static const QColor DEFAULT_TEXT_SHADOW;
        static const QColor DEFAULT_TEXT_MAIN;
        static const QColor DEFAULT_TEXT_SELECTED;

        static const float DEFAULT_TEXT_SHADOW_POS;

        static const QColor DEFAULT_CLOSE_DARK_COLOR;
        static const QColor DEFAULT_CLOSE_MAIN_COLOR;
        static const QColor DEFAULT_CLOSE_LIGHT_COLOR;

        static const QColor DEFAULT_CLOSE_TEXT_SHADOW;
        static const QColor DEFAULT_CLOSE_TEXT_MAIN;
        static const QColor DEFAULT_CLOSE_TEXT_SELECTED;

        static const float DEFAULT_CLOSE_TEXT_SHADOW_POS;

        enum class Mode {
            SINGLE,
            LEFT,
            RIGHT
        };

        OpenCloseButton::Mode mode();
        void setMode(OpenCloseButton::Mode mode);

        QString text();
        void setText(QString value);

        bool isClose();
        void setIsClose(bool value);

    public slots:
        void setDarkColor(QColor value);
        void setMainColor(QColor value);
        void setLightColor(QColor value);

        void setTextShadowColor(QColor value);
        void setTextMainColor(QColor value);
        void setTextSelectedColor(QColor value);

        void setTextShadowPos(float value);

        void updateColors(bool defaultValue);

    protected:
        void paintEvent(QPaintEvent *event);

    private:
        OpenCloseButton::Mode _mode;
        QString _text;
        bool _isclose;

        QColor _dark;
        QColor _main;
        QColor _light;

        QColor _textshadow;
        QColor _textmain;
        QColor _textselected;

        float _textshadowpos;
};

#endif // OPENCLOSEBUTTON_H
