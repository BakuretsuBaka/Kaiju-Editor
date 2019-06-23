#ifndef KAMEWIDGET_H
#define KAMEWIDGET_H

#include <QMainWindow>
#include <QPixmap>

#include "consolewidget.h"
#include "dock/colorwidget.h"
#include "dock/texturewidget.h"
#include "dock/kamedockwidget.h"

class KameWidget : public QMainWindow {
    public:
        KameWidget(QWidget * parent);
        ~KameWidget();
        void createDockWidgets();

        virtual void paintEvent(QPaintEvent * e);

    protected:
        void mouseMoveEvent(QMouseEvent *event) override;
        void mousePressEvent(QMouseEvent *event) override;
        void resizeEvent(QResizeEvent *event) override;
        void connectColorWidget(ColorWidget* colorwidget);
        void connectTextureWidget(TextureWidget* texturewidget);
        bool eventFilter(QObject *filter, QEvent *event) override;

    private:
        ConsoleWidget *_consoleWidget;
        QPixmap _pixmap;
        QPoint _dragPosition;
        KameDockWidget *_aboutDockWidget;
        KameDockWidget *_smdhDockWidget;
        KameDockWidget *_colorDockWidget;
        KameDockWidget *_textureDockWidget;
};

#endif // KAMEWIDGET_H
