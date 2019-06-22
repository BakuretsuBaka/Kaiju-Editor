#ifndef FOLDERBACKBUTTON_H
#define FOLDERBACKBUTTON_H

#include <QAbstractButton>

class FolderBackButton : public QAbstractButton {
    Q_OBJECT

    public:
        explicit FolderBackButton(QWidget *parent = 0);
        ~FolderBackButton();

        static const QColor DEFAULT_DARK_COLOR;
        static const QColor DEFAULT_MAIN_COLOR;
        static const QColor DEFAULT_LIGHT_COLOR;

        static const QColor DEFAULT_TEXT_SHADOW;
        static const QColor DEFAULT_TEXT_MAIN;
        static const QColor DEFAULT_TEXT_SELECTED;

        static const float DEFAULT_TEXT_SHADOW_POS;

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
        QColor _dark;
        QColor _main;
        QColor _light;
        QColor _textshadow;
        QColor _textmain;
        QColor _textselected;
        float _textshadowpos;
};

#endif // FOLDERBACKBUTTON_H
