#ifndef ARROW_H
#define ARROW_H

#include <QObject>
#include <QPixmap>
#include <QPainter>

class Arrow : public QObject {
    Q_OBJECT
    public:
        Arrow() : QObject() {
            _icon = new QPixmap(16, 16);
            _icon->fill(QColor(Qt::transparent));
            QPainter *p = new QPainter(_icon);

            p->setRenderHints(QPainter::Antialiasing);

            QPainterPath path;
            path.moveTo(4, 6);
            path.lineTo(8, 10);
            path.lineTo(12, 6);

            QPen pen = QPen(QColor("#DAF8E0"));
            pen.setWidth(2);
            pen.setJoinStyle(Qt::MiterJoin);
            pen.setCapStyle(Qt::FlatCap);
            pen.setCosmetic(true);

            p->setPen(pen);
            p->drawPath(path);
        }
        ~Arrow() {
            delete _icon;
        }

        QPixmap down() {
            return *_icon;
        }

        QPixmap right() {
            return _icon->transformed(QTransform().rotate(-90));
        }

    private:
        QPixmap *_icon;
};

#endif // ARROW_H
