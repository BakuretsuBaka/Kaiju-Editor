#ifndef KAMESLIDER_H
#define KAMESLIDER_H

#include <QWidget>
#include <QSlider>
#include <QLabel>

class KameSlider : public QWidget {
    Q_OBJECT
    public:
        explicit KameSlider(QWidget *parent = 0);
        ~KameSlider();

        void setTitle(QString value);
        void setUnits(QString value);
        void setRange(float min, float max);
        void setValue(float value);
        void setStep(float value);
        float value();
        void updateSlider();

    signals:
        void valueChanged(int value);

    public slots:
        void onValueChanged(int value);

    protected:
        void paintEvent(QPaintEvent *event);

    private:
        QSlider *_slider;
        QLabel *_maxlabel;
        QLabel *_minlabel;
        QLabel *_currentlabel;
        QLabel *_titlelabel;
        QString _units;
        float _scaleFactor;
        float _shift;
        float _totalrange;
        float _stepsize;
};

#endif // KAMESLIDER_H
