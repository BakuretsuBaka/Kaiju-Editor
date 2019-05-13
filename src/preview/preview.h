#ifndef PREVIEW_H
#define PREVIEW_H

#include <QPainter>
#include <QDebug>

class Preview {
    public:
        static const int TOP_SCREEN_WIDTH = 410;
        static const int TOP_SCREEN_HEIGHT = 240;
        static const int BOTTOM_SCREEN_WIDTH = 320;
        static const int BOTTOM_SCREEN_HEIGHT = 240;

        static void drawRoundedRectShadow(QPainter &p, QColor color, QRect rect, float radius, float blurradius) {

            QColor color1 = color;
            color1.setAlpha(0);
            QColor color2 = color;
            color2.setAlpha(255);

            float maxradius = std::max(radius, blurradius);

            QLinearGradient gradient = QLinearGradient(QPointF(0, rect.y()), QPointF(0, rect.y() + rect.height()));
            gradient.setColorAt(0, color1);
            gradient.setColorAt(blurradius / rect.height(), color2);
            gradient.setColorAt((rect.height() - blurradius) / rect.height(), color2);
            gradient.setColorAt(1, color1);

            p.fillRect(rect.x() + maxradius, rect.y(), rect.width() - 2 * maxradius, rect.height(), QBrush(gradient));

            gradient = QLinearGradient(QPointF(rect.x(), 0), QPointF(rect.x() + rect.width(), 0));
            gradient.setColorAt(0, color1);
            gradient.setColorAt(blurradius / rect.width(), color2);
            gradient.setColorAt((rect.width() - blurradius) / rect.width(), color2);
            gradient.setColorAt(1, color1);

            p.fillRect(rect.x(), rect.y() + maxradius, rect.width(), rect.height() - 2 * maxradius, QBrush(gradient));

            QRadialGradient cornergradient = QRadialGradient(QPointF(rect.x() + maxradius, rect.y() + maxradius), maxradius, QPointF(rect.x() + maxradius, rect.y() + maxradius));
            cornergradient.setColorAt(0, color2);
            cornergradient.setColorAt(std::max(radius - blurradius, 0.0f) / maxradius, color2);
            cornergradient.setColorAt(1, color1);

            p.fillRect(rect.x(), rect.y(), maxradius, maxradius, QBrush(cornergradient));

            cornergradient.setCenter(QPointF(rect.x() + rect.width() - maxradius, rect.y() + maxradius));
            cornergradient.setFocalPoint(cornergradient.center());

            p.fillRect(rect.x() + rect.width() - maxradius, rect.y(), maxradius, maxradius, QBrush(cornergradient));

            cornergradient.setCenter(QPointF(rect.x() + maxradius, rect.y() + rect.height() - maxradius));
            cornergradient.setFocalPoint(cornergradient.center());

            p.fillRect(rect.x(), rect.y() + rect.height() - maxradius, maxradius, maxradius, QBrush(cornergradient));

            cornergradient.setCenter(QPointF(rect.x() + rect.width() - maxradius, rect.y() + rect.height() - maxradius));
            cornergradient.setFocalPoint(cornergradient.center());

            p.fillRect(rect.x() + rect.width() - maxradius, rect.y() + rect.height() - maxradius, maxradius, maxradius, QBrush(cornergradient));
        }
};

#endif // PREVIEW_H
