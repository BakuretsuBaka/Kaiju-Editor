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

        static const int ICON_WIDTH = 72;
        static const int ICON_HEIGHT = 71;
        static const int ICON_1X_HEIGHT = 148;
        static const int EMPTY_ICON_SIZE = 24;
        static const int INNER_ICON_SIZE = 48;

        // radius: left, right
        static void drawRoundedRectShadow(QPainter &p, QColor color, QRect rect, QPointF radius, float blurradius) {

                QColor color1 = color;
                color1.setAlpha(0);
                QColor color2 = color;
                color2.setAlpha(255);

                QPointF maxradius = QPointF(
                        std::max(float(radius.x()), blurradius),
                        std::max(float(radius.y()), blurradius)
                        );

                QLinearGradient gradient = QLinearGradient(QPointF(0, rect.y()), QPointF(0, rect.y() + rect.height()));
                gradient.setColorAt(0, color1);
                gradient.setColorAt(blurradius / rect.height(), color2);
                gradient.setColorAt((rect.height() - blurradius) / rect.height(), color2);
                gradient.setColorAt(1, color1);

                p.fillRect(rect.x() + maxradius.x(), rect.y(), rect.width() - maxradius.x() - maxradius.y(), rect.height(), QBrush(gradient));

                gradient = QLinearGradient(QPointF(rect.x(), 0), QPointF(rect.x() + maxradius.x(), 0));
                gradient.setColorAt(0, color1);
                gradient.setColorAt(blurradius / maxradius.x(), color2);
                gradient.setColorAt(1, color2);

                p.fillRect(rect.x(), rect.y() + maxradius.x(), maxradius.x(), rect.height() - 2 * maxradius.x(), QBrush(gradient));

                gradient = QLinearGradient(QPointF(rect.x() + rect.width() - maxradius.y(), 0), QPointF(rect.x() + rect.width(), 0));
                gradient.setColorAt(0, color2);
                gradient.setColorAt((maxradius.y() - blurradius) / maxradius.y(), color2);
                gradient.setColorAt(1, color1);

                p.fillRect(rect.x() + rect.width() - maxradius.y(), rect.y() + maxradius.y(), maxradius.y(), rect.height() - maxradius.y() * 2, QBrush(gradient));

                /*
                QRectF cornerradius = QRectF(
                        std::max(maxradius.x(), maxradius.width()),
                        std::max(maxradius.x(), maxradius.height()),
                        std::max(maxradius.y(), maxradius.width()),
                        std::max(maxradius.y(), maxradius.height())
                        );
                    */

            QRadialGradient cornergradient = QRadialGradient(QPointF(rect.x() + maxradius.x(), rect.y() + maxradius.x()), maxradius.x(), QPointF(rect.x() + maxradius.x(), rect.y() + maxradius.x()));
            cornergradient.setColorAt(0, color2);
            cornergradient.setColorAt(std::max(float(radius.x() - blurradius), 0.0f) / maxradius.x(), color2);
            cornergradient.setColorAt(1, color1);

            p.fillRect(rect.x(), rect.y(), maxradius.x(), maxradius.x(), QBrush(cornergradient));

            cornergradient = QRadialGradient(QPointF(rect.x() + rect.width() - maxradius.y(), rect.y() + maxradius.y()), maxradius.y(), QPointF(rect.x() + rect.width() - maxradius.y(), rect.y() + maxradius.y()));
            cornergradient.setColorAt(0, color2);
            cornergradient.setColorAt(std::max(float(radius.y() - blurradius), 0.0f) / maxradius.y(), color2);
            cornergradient.setColorAt(1, color1);

            p.fillRect(rect.x() + rect.width() - maxradius.y(), rect.y(), maxradius.y(), maxradius.y(), QBrush(cornergradient));

            cornergradient = QRadialGradient(QPointF(rect.x() + maxradius.x(), rect.y() + rect.height() - maxradius.x()), maxradius.x(), QPointF(rect.x() + maxradius.x(), rect.y() + rect.height() - maxradius.x()));
            cornergradient.setColorAt(0, color2);
            cornergradient.setColorAt(std::max(float(radius.x() - blurradius), 0.0f) / maxradius.x(), color2);
            cornergradient.setColorAt(1, color1);

            p.fillRect(rect.x(), rect.y() + rect.height() - maxradius.x(), maxradius.x(), maxradius.x(), QBrush(cornergradient));

            cornergradient = QRadialGradient(QPointF(rect.x() + rect.width() - maxradius.y(), rect.y() + rect.height() - maxradius.y()), maxradius.y(), QPointF(rect.x() + rect.width() - maxradius.y(), rect.y() + rect.height() - maxradius.y()));
            cornergradient.setColorAt(0, color2);
            cornergradient.setColorAt(std::max(float(radius.y() - blurradius), 0.0f) / maxradius.y(), color2);
            cornergradient.setColorAt(1, color1);

            p.fillRect(rect.x() + rect.width() - maxradius.y(), rect.y() + rect.height() - maxradius.y(), maxradius.y(), maxradius.y(), QBrush(cornergradient));
        }

        static void drawRoundedRectShadow(QPainter &p, QColor color, QRect rect, float radius, float blurradius) {
            drawRoundedRectShadow(p, color, rect, QPointF(radius, radius), blurradius);
        }
};

#endif // PREVIEW_H
