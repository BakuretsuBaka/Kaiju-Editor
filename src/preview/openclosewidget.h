#ifndef OPENCLOSEWIDGET_H
#define OPENCLOSEWIDGET_H

#include <QFrame>

#include "openclosebutton.h"

class OpenCloseWidget : public QFrame {
    Q_OBJECT

    public:
        explicit OpenCloseWidget(QWidget *parent = 0);
        ~OpenCloseWidget();

        void showFolder();
        void showGrid();
        void reset();

    signals:
        void openFolder();

    public slots:
        void onCursorChange(QWidget *icon);
        void flexButtonClicked();
        void setDarkColor(QColor value);
        void setMainColor(QColor value);
        void setLightColor(QColor value);
        void setTextShadowColor(QColor value);
        void setTextMainColor(QColor value);
        void setTextSelectedColor(QColor value);
        void setTextShadowPos(float value);
        void setCloseDarkColor(QColor value);
        void setCloseMainColor(QColor value);
        void setCloseLightColor(QColor value);
        void setCloseTextShadowColor(QColor value);
        void setCloseTextMainColor(QColor value);
        void setCloseTextSelectedColor(QColor value);
        void setCloseTextShadowPos(float value);
        void updateColors(bool defaultValue);

    private:
        OpenCloseButton *_flexbutton;
        OpenCloseButton *_leftbutton;
        OpenCloseButton *_closebutton;
        bool _isFolder;
};

#endif // OPENCLOSEWIDGET_H
