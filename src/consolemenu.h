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

        bool saveSourceFile();
        void setSkinId(QString value);
        void updateSkin();

    public slots:
        void checkSourceFile();

    signals:
        void resetSource();
        void sourceLoaded();
        void deployPathSelected();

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
        void checkKameTools();
        void init();
        void drawOptionButton(QPushButton *button, QString icon, int index, bool warning=false, bool disabled=false);
        void drawHomeButton(QString icon);
        void mouseMoveEvent(QMouseEvent *event);

        QPixmap combineIcons(QPixmap button, QPixmap option);
        QPixmap overlayIcons(QPixmap button, QPixmap icon, int offsetY = 0);

    protected slots:
        void onLeftButtonClicked();
        void onMiddleButtonClicked();
        void onRightButtonClicked();
        void handleDeploy(int exitcode, QProcess::ExitStatus exitstatus);
        void kameToolsSuccess(int exitcode, QProcess::ExitStatus exitstatus);
        void kameToolsError(QProcess::ProcessError error);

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
        bool _kametoolsFound;
        QString _skinid;
};

#endif // CONSOLEMENU_H
