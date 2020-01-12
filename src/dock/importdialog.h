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

#ifndef IMPORTDIALOG_H
#define IMPORTDIALOG_H

#include <QDialog>
#include <QFileDialog>
#include <QPushButton>
#include <QLabel>
#include <QCheckBox>

class ImportDialog : public QDialog {
    Q_OBJECT

    public:
        ImportDialog(QWidget *parent = 0);
        ~ImportDialog();

        QString inputPath();
        QString resourcesPath();
        QString outputPath();

        void clear();

    protected slots:
        void inputTypeChanged(bool enabled);
        void inputSelected();
        void outputSelected();
        void resourcesSelected();

        void cancel();
        void import();

    protected:
        void validateImport();

    private:
        QLabel *_inputlabel;
        QLabel *_inputselect;
        QLabel *_resourcesselect;
        QLabel *_outputselect;
        QCheckBox *_inputtype;
        QPushButton *_inputbutton;
        QPushButton *_resourcesbutton;
        QPushButton *_outputbutton;
        QPushButton *_cancelbutton;
        QPushButton *_importbutton;

        QString _inputpath;
        QString _resourcepath;
        QString _outputpath;
};

#endif // IMPORTDIALOG_H
