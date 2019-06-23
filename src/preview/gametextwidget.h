#ifndef GAMETEXTWIDGET_H
#define GAMETEXTWIDGET_H

#include <QFrame>

class GameTextWidget : public QFrame {
    Q_OBJECT

    public:
        explicit GameTextWidget(QWidget *parent = 0);
        ~GameTextWidget();

        static const QColor DEFAULT_MAIN_COLOR;
        static const QColor DEFAULT_TEXTMAIN_COLOR;

        enum class Position {
            LEFT,
            MIDDLE,
            RIGHT
        };

        QString text();
        void setText(QString value);

        Position position();
        void setPosition(Position value);

    public slots:
        void onIconChanged(QWidget *icon);
        void onZoomLevelChanged(int zoom, QMargins margins);
        void setMainColor(QColor value);
        void setTextMainColor(QColor value);
        void updateColors(bool defaultValue);

    protected:
        void paintEvent(QPaintEvent *event);

    private:
        QString _text;
        Position _position;
        bool _showGameText;

        QColor _main;
        QColor _textmain;
};

#endif // GAMETEXTWIDGET_H
