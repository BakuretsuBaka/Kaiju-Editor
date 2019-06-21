#ifndef TEXTUREWIDGET_H
#define TEXTUREWIDGET_H

#include <QWidget>
#include <QComboBox>
#include <QMap>
#include "QtColorWidgets/color_dialog.hpp"

#include "accordionwidget.h"
#include "imagepicker.h"
#include "swatchwidget.h"
#include "kameslider.h"
#include "../preview/foldericon.h"
#include "../preview/gridicon.h"

class TextureWidget : public AccordionWidget {
    Q_OBJECT
    public:
        explicit TextureWidget(QWidget *parent = 0);
        ~TextureWidget();

        static const QString UNKNOWN_MESSAGE;

        enum class ImageType {
            SINGLE = 0,
            SCROLL = 1,
            TILING = 2
        };

        int getTopFrameType();
        int getBottomFrameType();
        ColorDialog *topColorDialog();
        ColorDialog *bottomColorDialog(QString layer, QString name);

    public slots:
        void reset();
        void load();

    signals:
        void topDrawTypeChanged(QString path);
        void topColorChanged(QColor color);
        void bottomDrawTypeChanged(QString path);
        void folderImageChanged(FolderIcon::State state, QPixmap image);
        void fileImageChanged(GridIcon::Size, QPixmap image);

        void setFolderVisibility(bool visible);
        void setFileVisibility(bool visible);

    protected:
        void addTopScreenTextures();
        void addBottomScreenTextures();
        void addTopScreenColors();
        void addBottomScreenColors();
        void addFolderTextures();
        void addFileTextures();
        void setTopTextureDimensions();
        void setBottomTextureDimensions();

    protected slots:
        void onTopDrawTypeChanged(const QString &selection);
        void onBottomDrawTypeChanged(const QString &selection);
        void onTopFrameTypeChanged(const QString &selection);
        void onBottomFrameTypeChanged(const QString &selection);
        void onTopTextureChanged(bool value);
        void onTopTextureExtChanged(bool value);
        void onBottomTextureChanged(bool value);
        void onTopColorChanged(bool value);
        void onBottomColorChanged(bool value);
        void onTopValuesChanged(int value);
        void onFolderOpenTextureChanged(bool value);
        void onFolderCloseTextureChanged(bool value);
        void folderVisibilityChanged(bool value);
        void onFileLargeTextureChanged(bool value);
        void onFileSmallTextureChanged(bool value);
        void fileVisibilityChanged(bool value);

        void setTopEmptyData();
        void setTopColorData();
        QString setTopColorTextureData();
        QString setTopTextureData();

        void setBottomEmptyData();
        void setBottomColorData();
        QString setBottomTextureData();

    private:
        QComboBox *_topdrawtype;
        QComboBox *_topframetype;
        QComboBox *_bottomdrawtype;
        QComboBox *_bottomframetype;

        ImagePicker *_toptexture;
        ImagePicker *_toptextureext;
        ImagePicker *_bottomtexture;

        QWidget *_topcolorgroup;
        QWidget *_topframegroup;

        QWidget *_bottomcolorgroup;
        QWidget *_bottomframegroup;

        ImagePicker *_folderopen;
        ImagePicker *_folderclose;
        ImagePicker *_filelarge;
        ImagePicker *_filesmall;

        SwatchWidget *_topscreenbg;
        KameSlider *_gradientslider;
        KameSlider *_opacityslider;
        KameSlider *_altopacityslider;
        KameSlider *_gradientcolorslider;

        QMap<QString, QMap<QString, SwatchWidget*>> _bottomswatches;
        bool _folderEnabled;
        bool _fileEnabled;
};

#endif // TEXTUREWIDGET_H
