#include "multitests.h"
#include "../src/sourcefile.h"

class SourceFileTest : public QObject {
    Q_OBJECT

    private slots:
        void reset() {
            SourceFile::reset();
            QCOMPARE(SourceFile::topcornercolorEnabled, false);
        };
};

TEST_DECLARE(SourceFileTest);
