#include "multitests.h"
#include "../src/preview/bottomview.h"
#include "../src/preview/preview.h"
#include "../src/sourcefile.h"

class BottomViewTest : public QObject {
    Q_OBJECT

    private slots:
        void setScrollPos() {
            BottomView bottomview;

            QCOMPARE(bottomview.scrollpos(), 0);

            bottomview.setScrollPos(100);
            QCOMPARE(bottomview.scrollpos(), 100);
        };

        void onScrollPositionChange() {
            BottomView bottomview;

            bottomview.onScrollPositionChange(100);
            QCOMPARE(bottomview.scrollpos(), 0);

            SourceFile::bottomdraw = static_cast<int>(BottomView::DrawType::TEXTURE);
            bottomview.onScrollPositionChange(100);
            QCOMPARE(bottomview.scrollpos(), 100);

            SourceFile::bottomframe = static_cast<int>(BottomView::FrameType::SLOWSCROLL);
            bottomview.onScrollPositionChange(100);
            QCOMPARE(bottomview.scrollpos(), 100 * Preview::SLOWSCROLL_DAMPING);
        };

        void updateFrameType() {
            BottomView bottomview;

            bottomview.updateFrameType();
            QCOMPARE(bottomview.scrollpos(), 0);

            SourceFile::bottomdraw = static_cast<int>(BottomView::DrawType::TEXTURE);
            SourceFile::bottomframe = static_cast<int>(BottomView::FrameType::FASTSCROLL);
            bottomview.updateFrameType();
            QCOMPARE(bottomview.scrollpos(), 0);

            bottomview.setScrollPos(100);
            bottomview.updateFrameType();
            QCOMPARE(bottomview.scrollpos(), 100);
            SourceFile::bottomframe = static_cast<int>(BottomView::FrameType::SLOWSCROLL);

            bottomview.updateFrameType();
            QCOMPARE(bottomview.scrollpos(), 100 * Preview::SLOWSCROLL_DAMPING);
        };
};

TEST_DECLARE(BottomViewTest);
