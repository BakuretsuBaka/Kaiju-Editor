#include "multitests.h"
#include "../src/consolepad.h"

class ConsolePadTest : public QObject {
    Q_OBJECT

    private slots:
        void up() {
            ConsolePad pad;

            QCOMPARE(pad.up()->isCheckable(), true);
            QCOMPARE(pad.up()->isChecked(), true);
            QCOMPARE(pad.up()->isEnabled(), true);
        };

        void down() {
            ConsolePad pad;

            QCOMPARE(pad.down()->isCheckable(), true);
            QCOMPARE(pad.down()->isChecked(), false);
            QCOMPARE(pad.down()->isEnabled(), false);
        };

        void left() {
            ConsolePad pad;

            QCOMPARE(pad.left()->isCheckable(), true);
            QCOMPARE(pad.left()->isChecked(), false);
            QCOMPARE(pad.left()->isEnabled(), false);
        };

        void right() {
            ConsolePad pad;

            QCOMPARE(pad.right()->isCheckable(), true);
            QCOMPARE(pad.right()->isChecked(), false);
            QCOMPARE(pad.right()->isEnabled(), false);
        };
};

TEST_DECLARE(ConsolePadTest);
