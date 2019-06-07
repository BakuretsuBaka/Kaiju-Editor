#ifndef TEXTUREWIDGET_H
#define TEXTUREWIDGET_H

#include <QWidget>
#include <QComboBox>
#include "QtColorWidgets/color_dialog.hpp"

#include "accordionwidget.h"
#include "imagepicker.h"

class TextureWidget : public AccordionWidget {
    Q_OBJECT
    public:
        explicit TextureWidget(QWidget *parent = 0);
        ~TextureWidget();

        enum class ImageType {
            SINGLE = 0,
            SCROLL = 1,
            TILING = 2
        };

        int getTopFrameType();
        int getBottomFrameType();
        ColorDialog *topColorDialog();

    signals:
        void topColorChanged(QColor color);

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
        void onBottomTextureChanged(bool value);
        void onTopColorChanged(bool value);
        void updateTopColor(QColor color);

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

        QStringList _imagepaths;

        SwatchWidget *_topscreenbg;
};

#endif // TEXTUREWIDGET_H
