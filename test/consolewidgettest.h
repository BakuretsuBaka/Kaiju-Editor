#include "multitests.h"
#include "../src/consolewidget.h"
#include "../src/preview/preview.h"
#include "../src/sourcefile.h"

class ConsoleWidgetTest : public QObject {
    Q_OBJECT

    private slots:
        void capturePreview() {
            ConsoleWidget widget;
            QPixmap preview = widget.capturePreview();

            QCOMPARE(preview.size(), QSize(Preview::TOP_SCREEN_WIDTH, Preview::TOP_SCREEN_HEIGHT + Preview::BOTTOM_SCREEN_HEIGHT));
        };

        void checkQuit() {
            ConsoleWidget widget;

            QCOMPARE(widget.checkQuit(), true);

            SourceFile::recentlyModified = true;
        };
};

TEST_DECLARE(ConsoleWidgetTest);
