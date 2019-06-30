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

#include <QLabel>
#include <QVBoxLayout>

#include "texturewidget.h"
#include "../sourcefile.h"
#include "icons/unknown.h"

TextureWidget::TextureWidget(QWidget * parent) : AccordionWidget(parent) {
    addTopScreenTextures();
    addBottomScreenTextures();
    addFolderTextures();
    addFileTextures();
    _folderEnabled = true;
    _fileEnabled = true;
}

TextureWidget::~TextureWidget() {
    delete _topdrawtype;
    delete _topframetype;
    delete _bottomdrawtype;
    delete _bottomframetype;

    delete _topscreenbg;
    delete _gradientslider;
    delete _opacityslider;
    delete _altopacityslider;
    delete _gradientcolorslider;
    delete _topcolorgroup;
    delete _bottomcolorgroup;

    delete _toptexture;
    delete _toptextureext;
    delete _bottomtexture;

    delete _topframegroup;
    delete _bottomframegroup;

    delete _folderopen;
    delete _folderclose;

    delete _filelarge;
    delete _filesmall;

    for(auto map : _bottomswatches.keys()) {
        qDeleteAll(_bottomswatches[map]);
    }
    _bottomswatches.clear();
}

void TextureWidget::load() {
    // Prevent signals from overwriting what we intend to load
    int topdraw = SourceFile::topdraw;
    int bottomdraw = SourceFile::bottomdraw;
    int topframe = SourceFile::topframe;
    int bottomframe = SourceFile::bottomframe;
    QString topextpath = SourceFile::topexttexture;
    QString toppath = SourceFile::toptexture[getTopFrameType()];
    QString bottompath = SourceFile::bottomtexture[getBottomFrameType()];

    QColor topbgcolor = qvariant_cast<QColor>(SourceFile::topcolors["color"]);
    float gradientalpha = SourceFile::topcolors["gradientalpha"].toFloat();
    float alpha = SourceFile::topcolors["alpha"].toFloat();
    float alphaext = SourceFile::topcolors["alphaext"].toFloat();
    float gradientbrightness = SourceFile::topcolors["gradientbrightness"].toFloat();

    _topscreenbg->swatch()->setColor(topbgcolor);
    _gradientslider->setValue(gradientalpha);
    _opacityslider->setValue(alpha);
    _altopacityslider->setValue(alphaext);
    _gradientcolorslider->setValue(gradientbrightness);

    for (auto swatch : _bottomswatches["outer"].keys()) {
        _bottomswatches["outer"][swatch]->swatch()->setColor(qvariant_cast<QColor>(SourceFile::bottomoutercolors[swatch]));
    }
    for (auto swatch : _bottomswatches["inner"].keys()) {
        _bottomswatches["inner"][swatch]->swatch()->setColor(qvariant_cast<QColor>(SourceFile::bottominnercolors[swatch]));
    }

    SourceFile::topexttexture = topextpath;

    if (toppath.isEmpty()) {
        _toptexture->reset();
    } else {
        _toptexture->setImage(toppath, false);
    }
    if (topextpath.isEmpty()) {
        _toptextureext->reset();
    } else {
        _toptextureext->setImage(topextpath, false);
    }
    if (bottompath.isEmpty()) {
        _bottomtexture->reset();
    } else {
        _bottomtexture->setImage(bottompath, false);
    }

    _topdrawtype->setCurrentIndex(topdraw);
    _topframetype->setCurrentIndex(topframe);
    _bottomdrawtype->setCurrentIndex(bottomdraw);
    _bottomframetype->setCurrentIndex(bottomframe);

    QFileInfo fileInfo(SourceFile::foldericons[0]);
    if (!fileInfo.isDir() && fileInfo.exists()) {
        _folderclose->setImage(SourceFile::foldericons[0]);
    } else {
        _folderclose->reset();
    }
    fileInfo = QFileInfo(SourceFile::foldericons[1]);
    if (!fileInfo.isDir() && fileInfo.exists()) {
        _folderopen->setImage(SourceFile::foldericons[1]);
    } else {
        _folderopen->reset();
    }
    fileInfo = QFileInfo(SourceFile::fileicons[0]);
    if (!fileInfo.isDir() && fileInfo.exists()) {
        _filelarge->setImage(SourceFile::fileicons[0]);
    } else {
        _filelarge->reset();
    }
    fileInfo = QFileInfo(SourceFile::fileicons[1]);
    if (!fileInfo.isDir() && fileInfo.exists()) {
        _filesmall->setImage(SourceFile::fileicons[1]);
    } else {
        _filesmall->reset();
    }

    // setCurrentIndex doesn't emit anything if it's not different from before...
    emit topDrawTypeChanged(SourceFile::toptexture[getTopFrameType()]);
    emit bottomDrawTypeChanged(SourceFile::bottomtexture[getBottomFrameType()]);

    emit folderImageChanged(FolderIcon::State::OPEN, QPixmap(_folderopen->filepath()));
    emit folderImageChanged(FolderIcon::State::CLOSE, QPixmap(_folderclose->filepath()));

    emit fileImageChanged(GridIcon::Size::LARGE, QPixmap(_filelarge->filepath()));
    emit fileImageChanged(GridIcon::Size::SMALL, QPixmap(_filesmall->filepath()));

    emit setFolderVisibility(true);
    emit setFileVisibility(true);

    SourceFile::recentlyModified = false;
}

void TextureWidget::reset() {
    _toptexture->reset();
    _toptextureext->reset();
    _bottomtexture->reset();
    _topdrawtype->setCurrentIndex(0);
    _topframetype->setCurrentIndex(0);
    _bottomdrawtype->setCurrentIndex(0);
    _bottomframetype->setCurrentIndex(0);

    _folderopen->reset();
    _folderclose->reset();
    _filelarge->reset();
    _filesmall->reset();

    _topscreenbg->swatch()->setColor(QColor(Qt::transparent));
    _gradientslider->setValue(0);
    _opacityslider->setValue(1.0);
    _altopacityslider->setValue(1.0);
    _gradientcolorslider->setValue(1.0);

    for (auto swatch : _bottomswatches["outer"].keys()) {
        _bottomswatches["outer"][swatch]->swatch()->setColor(QColor(Qt::transparent));
    }
    for (auto swatch : _bottomswatches["inner"].keys()) {
        _bottomswatches["inner"][swatch]->swatch()->setColor(QColor(Qt::transparent));
    }

    emit topDrawTypeChanged("");
    emit bottomDrawTypeChanged("");

    emit folderImageChanged(FolderIcon::State::OPEN, QPixmap());
    emit folderImageChanged(FolderIcon::State::CLOSE, QPixmap());

    emit fileImageChanged(GridIcon::Size::LARGE, QPixmap());
    emit fileImageChanged(GridIcon::Size::SMALL, QPixmap());

    emit setFolderVisibility(true);
    emit setFileVisibility(true);

    SourceFile::recentlyModified = false;
}

void TextureWidget::setTopEmptyData() {
    SourceFile::topdraw = _topdrawtype->currentIndex();
}

void TextureWidget::setTopColorData() {
    SourceFile::topdraw = _topdrawtype->currentIndex();
    SourceFile::topcolors["color"] = _topscreenbg->color();
    SourceFile::topcolors["alpha"] = _opacityslider->value();
    SourceFile::topcolors["gradientalpha"] = _gradientslider->value();
    SourceFile::topcolors["gradientbrightness"] = _gradientcolorslider->value();
    SourceFile::topcolors["alphaext"] = _altopacityslider->value();
}

QString TextureWidget::setTopColorTextureData() {
    setTopColorData();
    SourceFile::topexttexture = _toptextureext->filepath();
    return SourceFile::toptexture[2];
}

QString TextureWidget::setTopTextureData() {
    SourceFile::topdraw = _topdrawtype->currentIndex();
    SourceFile::topframe = _topframetype->currentIndex();
    return SourceFile::toptexture[getTopFrameType()];
}

void TextureWidget::onTopDrawTypeChanged(const QString &selection) {
    QString path;
    if (selection == "Color") {
        _toptexture->hide();
        _toptextureext->hide();
        _topcolorgroup->show();
        _topframegroup->hide();
        setTopColorData();
    } else if (selection == "Color Texture") {
        _toptexture->show();
        setTopTextureDimensions();
        _toptextureext->show();
        _topcolorgroup->show();
        _topframegroup->hide();
        path = setTopColorTextureData();
    } else if (selection == "Texture") {
        _toptexture->show();
        setTopTextureDimensions();
        _toptextureext->hide();
        _topcolorgroup->hide();
        _topframegroup->show();
        path = setTopTextureData();
    } else {
        _toptexture->hide();
        _toptextureext->hide();
        _topcolorgroup->hide();
        _topframegroup->hide();
        setTopEmptyData();
    }
    SourceFile::recentlyModified = true;
    emit topDrawTypeChanged(path);
}

void TextureWidget::onTopColorChanged(bool) {
    if (_topdrawtype->currentText() == "Color") {
        setTopColorData();
        emit topDrawTypeChanged("");
    } else {
        emit topDrawTypeChanged(setTopColorTextureData());
    }
    SourceFile::recentlyModified = true;
}

void TextureWidget::onBottomColorChanged(bool) {
    setBottomColorData();
    SourceFile::recentlyModified = true;
    emit bottomDrawTypeChanged("");
}

void TextureWidget::onTopValuesChanged(int) {
    if (_topdrawtype->currentText() == "Color") {
        setTopColorData();
        emit topDrawTypeChanged("");
    } else {
        emit topDrawTypeChanged(setTopColorTextureData());
    }
    SourceFile::recentlyModified = true;
}

void TextureWidget::onTopFrameTypeChanged(const QString &) {
    setTopTextureDimensions();
    emit topDrawTypeChanged(setTopTextureData());
    SourceFile::recentlyModified = true;
}

void TextureWidget::setBottomEmptyData() {
    SourceFile::bottomdraw = _bottomdrawtype->currentIndex();
}

void TextureWidget::setBottomColorData() {
    SourceFile::bottomdraw = _bottomdrawtype->currentIndex();
    for (auto swatch : _bottomswatches["outer"].keys()) {
        SourceFile::bottomoutercolors[swatch] = _bottomswatches["outer"][swatch]->color();
    }
    for (auto swatch : _bottomswatches["inner"].keys()) {
        SourceFile::bottominnercolors[swatch] = _bottomswatches["inner"][swatch]->color();
    }
}

QString TextureWidget::setBottomTextureData() {
    SourceFile::bottomdraw = _bottomdrawtype->currentIndex();
    SourceFile::bottomframe = _bottomframetype->currentIndex();
    return SourceFile::bottomtexture[getBottomFrameType()];
}

void TextureWidget::onBottomDrawTypeChanged(const QString &selection) {
    QString path;
    if (selection == "Color") {
        _bottomcolorgroup->show();
        _bottomtexture->hide();
        _bottomframegroup->hide();
        setBottomColorData();
    } else if (selection == "Texture") {
        _bottomcolorgroup->hide();
        setBottomTextureDimensions();
        _bottomtexture->show();
        _bottomframegroup->show();
        path = setBottomTextureData();
    } else {
        _bottomcolorgroup->hide();
        _bottomtexture->hide();
        _bottomframegroup->hide();
        setBottomEmptyData();
    }
    SourceFile::recentlyModified = true;
    emit bottomDrawTypeChanged(path);
}

void TextureWidget::onBottomFrameTypeChanged(const QString &) {
    setBottomTextureDimensions();
    emit bottomDrawTypeChanged(setBottomTextureData());
    SourceFile::recentlyModified = true;
}

int TextureWidget::getTopFrameType() {
    int index = std::max(std::min(_topframetype->currentIndex(), 1), 0);
    if (_topdrawtype->currentIndex() == 2) {
        index = 2;
    }
    return index;
}

int TextureWidget::getBottomFrameType() {
    return std::min(std::max(_bottomframetype->currentIndex(), 0), 1);
}

ColorDialog *TextureWidget::topColorDialog() {
    return _topscreenbg->swatch()->dialog();
}

ColorDialog *TextureWidget::bottomColorDialog(QString layer, QString name) {
    return _bottomswatches[layer][name]->swatch()->dialog();
}

void TextureWidget::setTopTextureDimensions() {
    int index = getTopFrameType(); 
    switch (index) {
        case static_cast<int>(ImageType::SINGLE):
            _toptexture->setDimensions(QSize(512, 256));
            break;
        case static_cast<int>(ImageType::SCROLL):
            _toptexture->setDimensions(QSize(1024, 256));
            break;
        case static_cast<int>(ImageType::TILING):
        default:
            _toptexture->setDimensions(QSize(64, 64));
            break;
    }
    _toptexture->setImage(SourceFile::toptexture[index]);
}

void TextureWidget::setBottomTextureDimensions() {
    int index = getBottomFrameType();
    switch (index) {
        case static_cast<int>(ImageType::SINGLE):
            _bottomtexture->setDimensions(QSize(512, 256));
            break;
        case static_cast<int>(ImageType::SCROLL):
        default:
            _bottomtexture->setDimensions(QSize(1024, 256));
            break;
    }
    _bottomtexture->setImage(SourceFile::bottomtexture[index]);
}

void TextureWidget::onTopTextureChanged(bool) {
    int index = getTopFrameType();
    SourceFile::toptexture[index] = _toptexture->filepath();
    if (_topdrawtype->currentText() == "Texture") {
        emit topDrawTypeChanged(setTopTextureData());
    } else {
        emit topDrawTypeChanged(setTopColorTextureData());
    }
    SourceFile::recentlyModified = true;
}

void TextureWidget::onTopTextureExtChanged(bool) {
    emit topDrawTypeChanged(setTopColorTextureData());
    SourceFile::recentlyModified = true;
}

void TextureWidget::onBottomTextureChanged(bool) {
    SourceFile::bottomtexture[getBottomFrameType()] = _bottomtexture->filepath();
    emit bottomDrawTypeChanged(setBottomTextureData());
    SourceFile::recentlyModified = true;
}

void TextureWidget::onFolderOpenTextureChanged(bool value) {
    if (value && _folderEnabled) {
        QString path = _folderopen->filepath().isEmpty() ? "" : _folderopen->filepath();
        SourceFile::foldericons[1] = path;
        emit folderImageChanged(FolderIcon::State::OPEN, QPixmap(path));
        SourceFile::recentlyModified = true;
    }
}

void TextureWidget::onFolderCloseTextureChanged(bool value) {
    if (value && _folderEnabled) {
        QString path = _folderclose->filepath().isEmpty() ? "" : _folderclose->filepath();
        SourceFile::foldericons[0] = path;
        emit folderImageChanged(FolderIcon::State::CLOSE, QPixmap(path));
        SourceFile::recentlyModified = true;
    }
}

void TextureWidget::folderVisibilityChanged(bool value) {
    _folderEnabled = value;
    if (value) {
        onFolderOpenTextureChanged(true);
        onFolderCloseTextureChanged(true);
    } else {
        SourceFile::foldericons = QList<QString>() << "" << "";
        emit folderImageChanged(FolderIcon::State::OPEN, QPixmap());
        emit folderImageChanged(FolderIcon::State::CLOSE, QPixmap());
        SourceFile::recentlyModified = true;
    }
}

void TextureWidget::onFileLargeTextureChanged(bool value) {
    if (value && _fileEnabled) {
        QString path = _filelarge->filepath();
        SourceFile::fileicons[0] = path;
        emit fileImageChanged(GridIcon::Size::LARGE, QPixmap(path));
        SourceFile::recentlyModified = true;
    }
}

void TextureWidget::onFileSmallTextureChanged(bool value) {
    if (value && _fileEnabled) {
        QString path = _filesmall->filepath();
        SourceFile::fileicons[1] = path;
        emit fileImageChanged(GridIcon::Size::SMALL, QPixmap(path));
        SourceFile::recentlyModified = true;
    }
}

void TextureWidget::fileVisibilityChanged(bool value) {
    _fileEnabled = value;
    if (value) {
        onFileLargeTextureChanged(true);
        onFileSmallTextureChanged(true);
    } else {
        SourceFile::fileicons = QList<QString>() << "" << "";
        emit fileImageChanged(GridIcon::Size::LARGE, QPixmap());
        emit fileImageChanged(GridIcon::Size::SMALL, QPixmap());
        SourceFile::recentlyModified = true;
    }
}

void TextureWidget::addTopScreenTextures() {
    
    QLabel *topdrawlabel = new QLabel("Draw Type");
    QLabel *topframelabel = new QLabel("Frame Type");

    _topdrawtype = new QComboBox();
    _topdrawtype->addItems(QStringList()
        << "None"
        << "Color"
        << "Color Texture"
        << "Texture"
        );

    _toptexture = new ImagePicker();
    _toptexture->setAccordionWidget(this);
    _toptexture->setTitle("Image");
    _toptexture->setTooltip("Image file for the top screen background, or the moving tiles pattern for the color texture draw type.");
    _toptexture->setDimensions(QSize(512, 256));

    _toptextureext= new ImagePicker();
    _toptextureext->setAccordionWidget(this);
    _toptextureext->setTitle("Image Extra");
    _toptextureext->setTooltip("Image file for the static tiles.");
    _toptextureext->setDimensions(QSize(64, 64));
    _toptextureext->setClearable(true);

    addTopScreenColors();

    _topframetype = new QComboBox();
    _topframetype->addItems(QStringList()
            << "Single"
            << "Fast Scroll"
            << "Slow Scroll"
            );

    _topframegroup = new QWidget();

    QVBoxLayout *topframelayout = new QVBoxLayout();
    topframelayout->setContentsMargins(0, 0, 0, 0);

    topframelayout->addWidget(topframelabel);
    topframelayout->addWidget(_topframetype);

    _topframegroup->setLayout(topframelayout);

    int index = createGroup(_accordion, "Top Screen", "Textures for the top screen.", false);

    QFrame *topscreen = getContent(_accordion, index);
    topscreen->layout()->addWidget(topdrawlabel);
    topscreen->layout()->addWidget(_topdrawtype);
    topscreen->layout()->addWidget(_toptexture);
    topscreen->layout()->addWidget(_toptextureext);
    topscreen->layout()->addWidget(_topcolorgroup);
    topscreen->layout()->addWidget(_topframegroup);
    _accordion->getContentPane(index)->setMaximumHeight(topscreen->sizeHint().height());

    _toptexture->hide();
    _toptextureext->hide();
    _topcolorgroup->hide();
    _topframegroup->hide();

    connect(_topdrawtype, QOverload<const QString &>::of(&QComboBox::currentIndexChanged), this, &TextureWidget::onTopDrawTypeChanged);
    connect(_topframetype, QOverload<const QString &>::of(&QComboBox::currentIndexChanged), this, &TextureWidget::onTopFrameTypeChanged);
    connect(_toptexture, &ImagePicker::stateChanged, this, &TextureWidget::onTopTextureChanged);
    connect(_toptextureext, &ImagePicker::stateChanged, this, &TextureWidget::onTopTextureExtChanged);
    connect(_topscreenbg->swatch(), &ColorSwatch::stateChanged, this, &TextureWidget::onTopColorChanged);
    connect(_gradientslider, &KameSlider::valueChanged, this, &TextureWidget::onTopValuesChanged);
    connect(_opacityslider, &KameSlider::valueChanged, this, &TextureWidget::onTopValuesChanged);
    connect(_altopacityslider, &KameSlider::valueChanged, this, &TextureWidget::onTopValuesChanged);
    connect(_gradientcolorslider, &KameSlider::valueChanged, this, &TextureWidget::onTopValuesChanged);
}

void TextureWidget::addTopScreenColors() {
    _topscreenbg = new SwatchWidget();
    _topscreenbg->setTitle("Background Color");
    _topscreenbg->setAccordionWidget(this);

    QFont font = QFont("Nimbus Sans", 10);

    _gradientslider = new KameSlider();
    _gradientslider->setTitle("Gradient");
    _gradientslider->setUnits("%");
    _gradientslider->setRange(0, 100);

    _opacityslider = new KameSlider();
    _opacityslider->setTitle("Opacity");
    _opacityslider->setUnits("%");
    _opacityslider->setRange(0, 100);
    _opacityslider->setValue(1.0);

    _altopacityslider = new KameSlider();
    _altopacityslider->setTitle("Static Texture Opacity");
    _altopacityslider->setUnits("%");
    _altopacityslider->setRange(0, 100);
    _altopacityslider->setValue(1.0);

    _gradientcolorslider = new KameSlider();
    _gradientcolorslider->setTitle("Gradient Brightness");
    _gradientcolorslider->setUnits("%");
    _gradientcolorslider->setRange(0, 100);
    _gradientcolorslider->setValue(1.0);

    _topcolorgroup = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout();
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(_topscreenbg);
    layout->addWidget(_gradientslider);
    layout->addWidget(_opacityslider);
    layout->addWidget(_altopacityslider);
    layout->addWidget(_gradientcolorslider);
    _topcolorgroup->setLayout(layout);
}

void TextureWidget::addBottomScreenTextures() {
    QVBoxLayout *bottomframelayout = new QVBoxLayout();

    bottomframelayout->setContentsMargins(0, 0, 0, 0);

    QLabel *bottomdrawlabel = new QLabel("Draw Type");
    QLabel *bottomframelabel = new QLabel("Frame Type");

    _bottomdrawtype = new QComboBox();
    _bottomdrawtype->addItems(QStringList()
            << "None"
            << "Color"
            << "Texture"
            );

    addBottomScreenColors();

    _bottomtexture = new ImagePicker();
    _bottomtexture->setAccordionWidget(this);
    _bottomtexture->setTitle("Image");
    _bottomtexture->setTooltip("Image file for the bottom screen background.");
    _bottomtexture->setDimensions(QSize(512, 256));

    _bottomframetype = new QComboBox();
    _bottomframetype->addItems(QStringList()
            << "Single"
            << "Fast Scroll"
            << "Slow Scroll"
            << "Page Scroll"
            << "Bounce Scroll"
            );

    _bottomframegroup = new QWidget();

    bottomframelayout->addWidget(bottomframelabel);
    bottomframelayout->addWidget(_bottomframetype);

    _bottomframegroup->setLayout(bottomframelayout);

    int index = createGroup(_accordion, "Bottom Screen", "Textures for the bottom screen.", false);
    QFrame *bottomscreen = getContent(_accordion, index);
    bottomscreen->layout()->addWidget(bottomdrawlabel);
    bottomscreen->layout()->addWidget(_bottomdrawtype);
    bottomscreen->layout()->addWidget(_bottomcolorgroup);
    bottomscreen->layout()->addWidget(_bottomtexture);
    bottomscreen->layout()->addWidget(_bottomframegroup);
    _accordion->getContentPane(index)->setMaximumHeight(bottomscreen->sizeHint().height());

    _bottomcolorgroup->hide();
    _bottomtexture->hide();
    _bottomframegroup->hide();

    connect(_bottomdrawtype, QOverload<const QString &>::of(&QComboBox::currentIndexChanged), this, &TextureWidget::onBottomDrawTypeChanged);
    connect(_bottomframetype, QOverload<const QString &>::of(&QComboBox::currentIndexChanged), this, &TextureWidget::onBottomFrameTypeChanged);
    connect(_bottomtexture, &ImagePicker::stateChanged, this, &TextureWidget::onBottomTextureChanged);
}

void TextureWidget::addBottomScreenColors() {
    QFont font = QFont("Nimbus Sans", 11);
    QLabel *inner = new QLabel("Inner Frame");
    inner->setFont(font);

    SwatchWidget *dark = new SwatchWidget();
    dark->setTitle("Dark");
    dark->setAccordionWidget(this);
    SwatchWidget *main = new SwatchWidget();
    main->setTitle("Main");
    main->setAccordionWidget(this);
    SwatchWidget *light = new SwatchWidget();
    light->setTitle("Light");
    light->setAccordionWidget(this);
    SwatchWidget *shadow = new SwatchWidget();
    shadow->setTitle("Shadow");
    shadow->setAccordionWidget(this);
    shadow->setShowAlpha(true);

    QLabel *outer = new QLabel("Background");
    outer->setFont(font);

    SwatchWidget *darkouter = new SwatchWidget();
    darkouter->setTitle("Dark");
    darkouter->setAccordionWidget(this);
    SwatchWidget *mainouter = new SwatchWidget();
    mainouter->setTitle("Main");
    mainouter->setAccordionWidget(this);
    SwatchWidget *lightouter = new SwatchWidget();
    lightouter->setTitle("Light");
    Unknown *unknown = new Unknown();
    lightouter->setIndicator(unknown->icon(), tr(qPrintable(SwatchWidget::UNKNOWN_MESSAGE)));
    lightouter->setAccordionWidget(this);

    QVBoxLayout *layout = new QVBoxLayout();
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(inner);
    layout->addWidget(dark);
    layout->addWidget(main);
    layout->addWidget(light);
    layout->addWidget(shadow);
    layout->addWidget(outer);
    layout->addWidget(darkouter);
    layout->addWidget(mainouter);
    layout->addWidget(lightouter);

    _bottomcolorgroup = new QWidget();
    _bottomcolorgroup->setLayout(layout);

    QMap<QString, SwatchWidget*> innerMap;
    QMap<QString, SwatchWidget*> outerMap;

    connect(dark->swatch(), &ColorSwatch::stateChanged, this, &TextureWidget::onBottomColorChanged);
    connect(main->swatch(), &ColorSwatch::stateChanged, this, &TextureWidget::onBottomColorChanged);
    connect(light->swatch(), &ColorSwatch::stateChanged, this, &TextureWidget::onBottomColorChanged);
    connect(shadow->swatch(), &ColorSwatch::stateChanged, this, &TextureWidget::onBottomColorChanged);

    connect(darkouter->swatch(), &ColorSwatch::stateChanged, this, &TextureWidget::onBottomColorChanged);
    connect(mainouter->swatch(), &ColorSwatch::stateChanged, this, &TextureWidget::onBottomColorChanged);
    connect(lightouter->swatch(), &ColorSwatch::stateChanged, this, &TextureWidget::onBottomColorChanged);

    innerMap["dark"] = dark;
    innerMap["main"] = main;
    innerMap["light"] = light;
    innerMap["shadow"] = shadow;

    outerMap["dark"] = darkouter;
    outerMap["main"] = mainouter;
    outerMap["light"] = lightouter;

    _bottomswatches["inner"] = innerMap;
    _bottomswatches["outer"] = outerMap;

    delete unknown;
}

void TextureWidget::addFolderTextures() {
    _folderopen = new ImagePicker();
    _folderopen->setAccordionWidget(this);
    _folderopen->setTitle("Open");
    _folderopen->setDimensions(QSize(128, 64));
    _folderopen->setTooltip("Image for the folder icon when it is opened.");

    _folderclose = new ImagePicker();
    _folderclose->setAccordionWidget(this);
    _folderclose->setTitle("Default");
    _folderclose->setDimensions(QSize(128, 64));
    _folderclose->setTooltip("Image for the folder icon when it is closed.");

    int index = createGroup(_accordion, "Folder Icons", "Textures for the folder icons in the bottom screen.", true);
    QFrame *folder = getContent(_accordion, index);
    folder->layout()->addWidget(_folderclose);
    folder->layout()->addWidget(_folderopen);
    _accordion->getContentPane(index)->setMaximumHeight(folder->sizeHint().height());

    connect(_folderopen, &ImagePicker::stateChanged, this, &TextureWidget::onFolderOpenTextureChanged);
    connect(_folderclose, &ImagePicker::stateChanged, this, &TextureWidget::onFolderCloseTextureChanged);
    connect(_accordion->getContentPane(index), &ContentPane::visibilityToggled, this, &TextureWidget::folderVisibilityChanged);
    connect(this, &TextureWidget::setFolderVisibility, _accordion->getContentPane(index), &ContentPane::setIconVisibility);
}

void TextureWidget::addFileTextures() {
    _filelarge = new ImagePicker();
    _filelarge->setAccordionWidget(this);
    _filelarge->setTitle("Large");
    _filelarge->setDimensions(QSize(64, 128));
    _filelarge->setTooltip("Image for the file icon when bottom screen grid zoom is large enough.");

    _filesmall = new ImagePicker();
    _filesmall->setAccordionWidget(this);
    _filesmall->setTitle("Small");
    _filesmall->setDimensions(QSize(32, 64));
    _filesmall->setTooltip("Image for the file icon when bottom screen grid zoom is small enough.");

    int index = createGroup(_accordion, "File Icons", "Textures for the file icons in the bottom screen.", true);
    QFrame *file = getContent(_accordion, index);
    file->layout()->addWidget(_filelarge);
    file->layout()->addWidget(_filesmall);
    _accordion->getContentPane(index)->setMaximumHeight(file->sizeHint().height());

    connect(_filelarge, &ImagePicker::stateChanged, this, &TextureWidget::onFileLargeTextureChanged);
    connect(_filesmall, &ImagePicker::stateChanged, this, &TextureWidget::onFileSmallTextureChanged);
    connect(_accordion->getContentPane(index), &ContentPane::visibilityToggled, this, &TextureWidget::fileVisibilityChanged);
    connect(this, &TextureWidget::setFileVisibility, _accordion->getContentPane(index), &ContentPane::setIconVisibility);
}
