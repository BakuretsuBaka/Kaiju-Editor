#ifndef CONSOLEMENU_H
#define CONSOLEMENU_H

#include <QWidget>
#include <QPushButton>
#include <QSettings>
#include <QFileDialog>
#include <QProcess>
#include <QProgressDialog>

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

        void saveSourceFile();

    public slots:
        void checkSourceFile();

    signals:
        void resetSource();
        void sourceLoaded();

    protected:
        void updateSaveButton();
        QPixmap disabledTexture(QString path);
        QPixmap warningTexture(QString path);
        void loadSourceFile();
        bool validateSourceFile();
        void setSaveDialog();
        void setLoadDialog();
        void setDeployDialog();
        void showLoadDialog();
        void resetSourceFile();

    protected slots:
        void onLeftButtonClicked();
        void onMiddleButtonClicked();
        void onRightButtonClicked();
        void handleDeploy(int exitcode, QProcess::ExitStatus exitstatus);

    private:
        QPushButton *_leftButton;
        QPushButton *_middleButton;
        QPushButton *_rightButton;

        State _state;

        QSettings *_sourcefile;
        QFileDialog *_filedialog;
        QString _validateMessage;

        QString _filepath;
        QString _deploypath;

        QProcess *_kametools;
        QProgressDialog *_progress;

        bool _isvalid;
};

#endif // CONSOLEMENU_H
