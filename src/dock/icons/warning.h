#ifndef WARNING_H
#define WARNING_H

#include <math.h>
#include <QObject>
#include <QPixmap>
#include <QPainter>

class Warning : public QObject {
    Q_OBJECT
    public:
        Warning() : QObject() {
            _icon = new QPixmap(16, 16);
            _icon->fill(QColor(Qt::transparent));
            QPainter *p = new QPainter(_icon);

            p->setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing);

            float triangleHeight = 8 * sqrt(3);
            QPainterPath path;
            path.moveTo(8, (16 - triangleHeight) / 2.0);
            path.lineTo(16, 16 - (16 - triangleHeight) / 2.0);
            path.lineTo(0, 16 - (16 - triangleHeight) / 2.0);
            path.lineTo(8, (16 - triangleHeight) / 2.0);

            QPen pen = QPen(QColor("#DAF8E0"));
            pen.setWidth(1.5);
            pen.setJoinStyle(Qt::RoundJoin);
            pen.setCosmetic(true);
            p->setPen(pen);
            p->setBrush(QColor(Qt::transparent));
            p->drawPath(path);
            p->setFont(QFont("Nimbus Sans", 8, QFont::Bold));
            p->drawText(6, 13, "!");
        }
        ~Warning() {
            delete _icon;
        }

        QPixmap icon() {
            return *_icon;
        }

    private:
        QPixmap *_icon;
};

#endif // WARNING_H
