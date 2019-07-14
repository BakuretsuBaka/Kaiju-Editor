#include "multitests.h"
#include "../src/dock/kameslider.h"

class KameSliderTest : public QObject {
    Q_OBJECT

    private slots:
        void setValue() {
            KameSlider slider;

            QCOMPARE(slider.value(), 0);

            slider.setValue(0.05);
            qFuzzyCompare(slider.value(), 0.05);
        };

        void setRange() {
            KameSlider slider;

            slider.setRange(-10, 10);
           slider.setValue(0.75);
            QCOMPARE(slider.value(), 0.75);

        };
};

TEST_DECLARE(KameSliderTest);
