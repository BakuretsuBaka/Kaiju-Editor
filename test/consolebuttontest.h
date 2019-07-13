#include "multitests.h"
#include "../src/consolebutton.h"

class ConsoleButtonTest : public QObject {
    Q_OBJECT

    private slots:
        void consoleButtonTest() {
            ConsoleButton button;

            QCOMPARE(button.isCheckable(), true);
            QCOMPARE(button.isChecked(), true);
        };
};

TEST_DECLARE(ConsoleButtonTest);
