#ifndef KAMEDOCKWIDGET_H
#define KAMEDOCKWIDGET_H

#include <QDockWidget>
#include <QFrame>

class KameDockWidget : public QDockWidget {
    Q_OBJECT

    public:
        explicit KameDockWidget(QWidget *contents, QString title, QWidget *parent = 0);
        ~KameDockWidget();

    private:
        QFrame *_contentFrame;
        QWidget *_contents;
};

#endif // KAMEDOCKWIDGET_H
