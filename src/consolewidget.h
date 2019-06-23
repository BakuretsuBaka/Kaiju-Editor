#ifndef CONSOLEWIDGET_H
#define CONSOLEWIDGET_H

#include <QWidget>
#include <QFrame>
#include <QPixmap>

#include "consolebutton.h"
#include "consolejoystick.h"
#include "consolemenu.h"
#include "preview/topview.h"
#include "preview/bottomview.h"
#include "preview/bottomwidget.h"

class ConsoleWidget : public QFrame {
    Q_OBJECT

    public:
        explicit ConsoleWidget(QWidget *parent = 0);
        ~ConsoleWidget();

        ConsoleButton *smdhButton();
        ConsoleButton *colorsButton();
        ConsoleButton *texturesButton();

        ConsoleMenu *consoleMenu();

        TopView *topview();
        BottomView *bottomview();
        BottomWidget *bottomwidget();

        void setAnimated(bool value);
        QPixmap capturePreview();

    public slots:
        void onTopDrawTypeChanged(QString path);
        void onBottomDrawTypeChanged(QString path);

    protected:
        void paintEvent(QPaintEvent *event);

    protected slots:
        void onPowerButton();

    private:
        QWidget *_widget;
        TopView *_topview;
        BottomView *_bottomview;
        BottomWidget *_bottomwidget;
        ConsoleButton *_smdhbutton;
        ConsoleButton *_colorsbutton;
        ConsoleButton *_texturesbutton;
        ConsoleJoystick *_animationbutton;
        ConsoleMenu *_consolemenu;
        QPixmap _pixmap;
};

#endif // CONSOLEWIDGET_H
