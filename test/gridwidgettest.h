#include "multitests.h"
#include "../src/preview/gridwidget.h"

class GridWidgetTest : public QObject {
    Q_OBJECT

    private slots:
        void zoom() {
            GridWidget grid;
            GridWidget folder(NULL, true);

            QCOMPARE(grid.zoomLevel(), 0);
            QCOMPARE(folder.zoomLevel(), 1);

            grid.zoomIn();
            QCOMPARE(grid.zoomLevel(), 1);
            grid.zoomIn();
            QCOMPARE(grid.zoomLevel(), 2);
            grid.zoomIn();
            QCOMPARE(grid.zoomLevel(), 3);
            grid.zoomIn();
            QCOMPARE(grid.zoomLevel(), 4);
            grid.zoomIn();
            QCOMPARE(grid.zoomLevel(), 5);
            grid.zoomIn();
            QCOMPARE(grid.zoomLevel(), 5);

            grid.zoomOut();
            QCOMPARE(grid.zoomLevel(), 4);
            grid.zoomOut();
            QCOMPARE(grid.zoomLevel(), 3);
            grid.zoomOut();
            QCOMPARE(grid.zoomLevel(), 2);
            grid.zoomOut();
            QCOMPARE(grid.zoomLevel(), 1);
            grid.zoomOut();
            QCOMPARE(grid.zoomLevel(), 0);
            grid.zoomOut();
            QCOMPARE(grid.zoomLevel(), 0);

            folder.zoomIn();
            QCOMPARE(folder.zoomLevel(), 2);
            folder.zoomIn();
            QCOMPARE(folder.zoomLevel(), 3);
            folder.zoomIn();
            QCOMPARE(folder.zoomLevel(), 4);
            folder.zoomIn();
            QCOMPARE(folder.zoomLevel(), 5);
            folder.zoomIn();
            QCOMPARE(folder.zoomLevel(), 5);

            folder.zoomOut();
            QCOMPARE(folder.zoomLevel(), 4);
            folder.zoomOut();
            QCOMPARE(folder.zoomLevel(), 3);
            folder.zoomOut();
            QCOMPARE(folder.zoomLevel(), 2);
            folder.zoomOut();
            QCOMPARE(folder.zoomLevel(), 1);
            folder.zoomOut();
            QCOMPARE(folder.zoomLevel(), 1);
        };
};

TEST_DECLARE(GridWidgetTest);
