#include "multitests.h"
#include "../src/preview/arrowbutton.h"

class ArrowButtonTest : public QObject {
    Q_OBJECT

    private slots:
        void setDirection() {
            ArrowButton button;

            QCOMPARE(button.direction(), ArrowButton::Direction::LEFT);

            button.setDirection(ArrowButton::Direction::RIGHT);

            QCOMPARE(button.direction(), ArrowButton::Direction::RIGHT);
        };

        void updateVisibility() {
            ArrowButton button;

            button.updateVisibility(true, true);
            QCOMPARE(button.isVisible(), true);
            button.updateVisibility(true, false);
            QCOMPARE(button.isVisible(), true);
            button.updateVisibility(false, true);
            QCOMPARE(button.isVisible(), false);
            button.updateVisibility(false, false);
            QCOMPARE(button.isVisible(), false);

            button.setDirection(ArrowButton::Direction::RIGHT);

            button.updateVisibility(true, true);
            QCOMPARE(button.isVisible(), true);
            button.updateVisibility(false, true);
            QCOMPARE(button.isVisible(), true);
            button.updateVisibility(true, false);
            QCOMPARE(button.isVisible(), false);
            button.updateVisibility(false, false);
            QCOMPARE(button.isVisible(), false);
        };
};

TEST_DECLARE(ArrowButtonTest);
