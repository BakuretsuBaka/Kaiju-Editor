// This file is part of Kame Editor.
// Copyright (C) 2019 beelzy
// 
// Kame Editor is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
// 
// Kame Editor is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
// 
// You should have received a copy of the GNU General Public License
// along with Kame Editor.  If not, see <https://www.gnu.org/licenses/>.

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
