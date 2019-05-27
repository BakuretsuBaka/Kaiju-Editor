#ifndef ARROW_H
#define ARROW_H

#include <QObject>
#include <QPixmap>
#include <QPainter>

class Arrow : public QObject {
    Q_OBJECT
    public:
        Arrow() : QObject() {
            _icon = new QPixmap(10, 10);
            _icon->fill(QColor(Qt::transparent));
            QPainter *p = new QPainter(_icon);

            p->setRenderHints(QPainter::Antialiasing);

            QPainterPath path;
            path.moveTo(1, 3);
            path.lineTo(5, 7);
            path.lineTo(9, 3);

            QPen pen = QPen(QColor("#C2DDE2"));
            pen.setWidth(2);

            p->setPen(pen);
            p->drawPath(path);
        }
        ~Arrow() {
            delete _icon;
        }

        QPixmap down() {
            return *_icon;
        }

        QPixmap up() {
            return _icon->transformed(QTransform().scale(1, -1));
        }

    private:
        QPixmap *_icon;
};

#endif // ARROW_H
