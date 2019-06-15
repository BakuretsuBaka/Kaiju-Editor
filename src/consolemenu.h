#ifndef CONSOLEMENU_H
#define CONSOLEMENU_H

#include <QWidget>
#include <QPushButton>
#include <QSettings>
#include <QFileDialog>

class ConsoleMenu : public QWidget {
    Q_OBJECT

    public:
        explicit ConsoleMenu(QWidget *parent = 0);
        ~ConsoleMenu();

        enum class State {
            SOURCE,
            SOURCEMORE,
            DEPLOY
        };

    protected slots:
        void onMiddleButtonClicked();
        void onRightButtonClicked();

        QPixmap disabledTexture(QString path);
        void saveSourceFile();

    private:
        QPushButton *_leftButton;
        QPushButton *_middleButton;
        QPushButton *_rightButton;

        State _state;

        QSettings *_sourcefile;
        QFileDialog *_filedialog;
};

#endif // CONSOLEMENU_H
