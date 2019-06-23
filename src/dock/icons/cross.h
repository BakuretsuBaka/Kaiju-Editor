#ifndef CROSS_H
#define CROSS_H

#include <QObject>
#include <QPixmap>
#include <QPainter>

class Cross : public QObject {
    Q_OBJECT
    public:
        Cross() : QObject() {
            _icon = new QPixmap(16, 16);
            _icon->fill(QColor(Qt::transparent));
            QPainter *p = new QPainter(_icon);

            p->setRenderHints(QPainter::Antialiasing);

            QPen pen = QPen(QColor("#AF0E0E"));
            pen.setWidth(3);
            pen.setJoinStyle(Qt::MiterJoin);
            pen.setCapStyle(Qt::FlatCap);
            pen.setCosmetic(true);

            p->setPen(pen);
            p->setBrush(QColor(Qt::transparent));

            QPainterPath path;
            path.moveTo(4, 4);
            path.lineTo(12, 12);
            path.moveTo(12, 4);
            path.lineTo(4, 12);

            p->drawPath(path);
        }
        ~Cross() {
            delete _icon;
        }

        QPixmap icon() {
            return *_icon;
        }
    private:
        QPixmap *_icon;
};

#endif //CROSS_H
