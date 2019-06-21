#ifndef UNKNOWN_H
#define UNKNOWN_H

#include <QObject>
#include <QPixmap>
#include <QPainter>

class Unknown : public QObject {
    Q_OBJECT
    public:
        Unknown() : QObject() {
            _icon = new QPixmap(16, 16);
            _icon->fill(QColor(Qt::transparent));
            QPainter *p = new QPainter(_icon);

            p->setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing);

            QPen pen = QPen(QColor("#DAF8E0"));
            pen.setWidth(1.5);
            pen.setCosmetic(true);
            p->setPen(pen);
            p->drawEllipse(1, 1, 14, 14);
            p->setFont(QFont("Nimbus Sans", 8, QFont::Bold));
            p->drawText(5, 12, "?");
        }
        ~Unknown() {
            delete _icon;
        }

        QPixmap icon() {
            return *_icon;
        }

    private:
        QPixmap *_icon;
};

#endif // UNKNOWN_H
