#include "multitests.h"
#include "../src/preview/preview.h"

class PreviewTest : public QObject {
    Q_OBJECT

    private slots:
        void colormix() {
            QCOMPARE(Preview::colormix(QColor(Qt::red), QColor(Qt::green), 1.0), QColor(Qt::green));
            QCOMPARE(Preview::colormix(QColor(Qt::red), QColor(Qt::green), 0.0), QColor(Qt::red));
            QCOMPARE(Preview::colormix(QColor(Qt::red), QColor(Qt::green)), QColor("#7F7F00"));
        };
};

TEST_DECLARE(PreviewTest);
