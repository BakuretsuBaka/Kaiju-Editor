#ifndef COLORWIDGET_H
#define COLORWIDGET_H

#include "accordionwidget.h"
#include "kameslider.h"
#include "swatchwidget.h"
#include "icons/warning.h"
#include "icons/unknown.h"

class ColorWidget : public AccordionWidget {
    Q_OBJECT

    public:
        explicit ColorWidget(QWidget *parent = 0);
        ~ColorWidget();

        ColorDialog *colorDialog(QString layer, QString name);
        KameSlider *slider(QString name);

    public slots:
        void reset();
        void load();

    signals:
        void cursorColorChanged(bool defaultvalue);
        void folderColorChanged(bool defaultvalue);
        void fileColorChanged(bool defaultvalue);
        void opencloseColorChanged(bool defaultvalue);
        void folderbackbuttonColorChanged(bool defaultvalue);
        void arrowbuttonbaseColorChanged(bool defaultvalue);
        void arrowbuttonarrowColorChanged(bool defaultvalue);
        void bottomcornerColorChanged(bool defaultvalue);
        void topcornerColorChanged(bool defaultvalue);
        void folderviewColorChanged(bool defaultvalue);
        void gametextColorChanged(bool defaultvalue);
        void demotextColorChanged(bool defaultvalue);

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

        void saveOpenCloseColor(bool value);
        void opencloseVisibilityChanged(bool visible);

        void saveFolderBackButtonColor(bool value);
        void folderbackbuttonVisibilityChanged(bool visible);

        void saveArrowButtonBaseColor(bool value);
        void arrowButtonBaseVisibilityChanged(bool visible);

        void saveArrowButtonArrowColor(bool value);
        void arrowButtonArrowVisibilityChanged(bool visible);

        void saveBottomCornerColor(bool value);
        void bottomCornerVisibilityChanged(bool visible);

        void saveTopCornerColor(bool value);
        void topCornerVisibilityChanged(bool visible);

        void saveFolderViewColor(bool value);
        void folderViewVisibilityChanged(bool visible);

        void saveGameTextColor(bool value);
        void gameTextVisibilityChanged(bool visible);

        void saveDemoTextColor(bool value);
        void demoTextVisibilityChanged(bool visible);

    private:
        QMap<QString, QMap<QString, SwatchWidget*>> _swatches;
        QMap<QString, KameSlider*> _sliders;
        QMap<QString, int> _accordionindex;
        Warning *_warning;
        Unknown *_unknown;
};

#endif // COLORWIDGET_H
