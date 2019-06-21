#ifndef COLORWIDGET_H
#define COLORWIDGET_H

#include "accordionwidget.h"
#include "swatchwidget.h"
#include "icons/warning.h"

class ColorWidget : public AccordionWidget {
    Q_OBJECT

    public:
        explicit ColorWidget(QWidget *parent = 0);
        ~ColorWidget();

        static const QString WARNING_MESSAGE;

        ColorDialog *colorDialog(QString layer, QString name);

    public slots:
        void reset();
        void load();

    signals:
        void cursorColorChanged(bool defaultvalue);
        void folderColorChanged(bool defaultvalue);
        void fileColorChanged(bool defaultvalue);

    protected:
        void addCursorColors();
        void addFolderColors();
        void addFileColors();
        void addArrowButtonBaseColors();
        void addArrowButtonArrowColors();
        void addOpenCloseColors();
        void addGameTextColors();
        void addFolderViewColors();
        void addFolderBackButtonColors();
        void addTopCornerButtonColors();
        void addBottomCornerButtonColors();
        void addDemoTextColors();

    protected slots:
        void saveCursorColor(bool value);
        void cursorVisibilityChanged(bool visible);

        void saveFolderColor(bool value);
        void folderVisibilityChanged(bool visible);

        void saveFileColor(bool value);
        void fileVisibilityChanged(bool visible);

    private:
        QMap<QString, QMap<QString, SwatchWidget*>> _swatches;
        QMap<QString, int> _accordionindex;
        Warning *_warning;
};

#endif // COLORWIDGET_H
