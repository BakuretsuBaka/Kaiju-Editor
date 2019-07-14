#include "multitests.h"
#include "../src/preview/topview.h"
#include "../src/sourcefile.h"
#include "../src/preview/preview.h"

class TopViewTest : public QObject {
    Q_OBJECT

    private slots:
        void setScrollPos() {
            TopView topview;

            QCOMPARE(topview.scrollpos(), 0);

            topview.setScrollPos(100);
            QCOMPARE(topview.scrollpos(), 100);
        };

        void onScrollPositionChange() {
            TopView topview;

            topview.onScrollPositionChange(100);
            QCOMPARE(topview.scrollpos(), 100);

            SourceFile::topframe = static_cast<int>(TopView::FrameType::SLOWSCROLL);
            topview.onScrollPositionChange(100);
            QCOMPARE(topview.scrollpos(), 100 * Preview::SLOWSCROLL_DAMPING);
        };
};

TEST_DECLARE(TopViewTest);
