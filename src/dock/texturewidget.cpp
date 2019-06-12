#include <QLabel>
#include <QVBoxLayout>

#include "texturewidget.h"

TextureWidget::TextureWidget(QWidget * parent) : AccordionWidget(parent) {
    addTopScreenTextures();
    addBottomScreenTextures();
    addFolderTextures();
    addFileTextures();
    // top texture frames, top color textures, bottom textures
    _imagepaths << "" << "" << "" << "" << "" << "";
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

QMap<QString, QVariant> TextureWidget::createTopEmptyData() {
    QMap<QString, QVariant> data;
    data["type"] = _topdrawtype->currentIndex();
    return data;
}

QMap<QString, QVariant> TextureWidget::createTopColorData() {
    QMap<QString, QVariant> data;
    data["type"] = _topdrawtype->currentIndex();
    data["color"] = _topscreenbg->color();
    data["alpha"] = _opacityslider->value();
    data["gradientalpha"] = _gradientslider->value();
    data["gradientbrightness"] = _gradientcolorslider->value();
    data["alphaext"] = _altopacityslider->value();
    return data;
}

QMap<QString, QVariant> TextureWidget::createTopColorTextureData() {
    QMap<QString, QVariant> data = createTopColorData();
    data["texture"] = _imagepaths[3];
    data["textureext"] = _toptextureext->filepath();
    return data;
}

QMap<QString, QVariant> TextureWidget::createTopTextureData() {
    QMap<QString, QVariant> data;
    data["type"] = _topdrawtype->currentIndex();
    data["texture"] = _imagepaths[_topframetype->currentIndex()];
    data["frame"] = _topframetype->currentIndex();
    return data;
}

void TextureWidget::onTopDrawTypeChanged(const QString &selection) {
    QMap<QString, QVariant> data;
    if (selection == "Color") {
        _toptexture->hide();
        _toptextureext->hide();
        _topcolorgroup->show();
        _topframegroup->hide();
        data = createTopColorData();
    } else if (selection == "Color Texture") {
        _toptexture->show();
        setTopTextureDimensions();
        _toptextureext->show();
        _topcolorgroup->show();
        _topframegroup->hide();
        data = createTopColorTextureData();
    } else if (selection == "Texture") {
        _toptexture->show();
        setTopTextureDimensions();
        _toptextureext->hide();
        _topcolorgroup->hide();
        _topframegroup->show();
        data = createTopTextureData();
    } else {
        _toptexture->hide();
        _toptextureext->hide();
        _topcolorgroup->hide();
        _topframegroup->hide();
        data = createTopEmptyData();
    }

    emit topDrawTypeChanged(data);
}

void TextureWidget::onTopColorChanged(bool) {
    if (_topdrawtype->currentText() == "Color") {
        emit topDrawTypeChanged(createTopColorData());
    } else {
        emit topDrawTypeChanged(createTopColorTextureData());
    }
}

void TextureWidget::onBottomColorChanged(bool) {
    emit bottomDrawTypeChanged(createBottomColorData());
}

void TextureWidget::onTopValuesChanged(int) {
    if (_topdrawtype->currentText() == "Color") {
        emit topDrawTypeChanged(createTopColorData());
    } else {
        emit topDrawTypeChanged(createTopColorTextureData());
    }
}

void TextureWidget::onTopFrameTypeChanged(const QString &) {
    setTopTextureDimensions();
    emit topDrawTypeChanged(createTopTextureData());
}

QMap <QString, QVariant> TextureWidget::createBottomEmptyData() {
    QMap <QString, QVariant> data;
    data["type"] = _bottomdrawtype->currentIndex();
    return data;
}

QMap <QString, QVariant> TextureWidget::createBottomColorData() {
    QMap <QString, QVariant> data;
    data["type"] = _bottomdrawtype->currentIndex();
    for (auto layer : _bottomswatches.keys()) {
        QMap<QString, QVariant> colors;
        for (auto swatch : _bottomswatches[layer].keys()) {
            colors[swatch] = _bottomswatches[layer][swatch]->color();
        }
        data[layer] = colors;
    }
    return data;
}

QMap <QString, QVariant> TextureWidget::createBottomTextureData() {
    QMap <QString, QVariant> data;
    data["type"] = _bottomdrawtype->currentIndex();
    data["frame"] = _bottomframetype->currentIndex();
    data["texture"] = _imagepaths[getBottomFrameType() + 4];
    return data;
}

void TextureWidget::onBottomDrawTypeChanged(const QString &selection) {
    QMap<QString, QVariant> data;
    if (selection == "Color") {
        _bottomcolorgroup->show();
        _bottomtexture->hide();
        _bottomframegroup->hide();
        data = createBottomColorData();
    } else if (selection == "Texture") {
        _bottomcolorgroup->hide();
        setBottomTextureDimensions();
        _bottomtexture->show();
        _bottomframegroup->show();
        data = createBottomTextureData();
    } else {
        _bottomcolorgroup->hide();
        _bottomtexture->hide();
        _bottomframegroup->hide();
        data = createBottomEmptyData();
    }
    emit bottomDrawTypeChanged(data);
}

void TextureWidget::onBottomFrameTypeChanged(const QString &) {
    setBottomTextureDimensions();
    emit bottomDrawTypeChanged(createBottomTextureData());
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
    _toptexture->setImage(_imagepaths[index]);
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
    _bottomtexture->setImage(_imagepaths[index + 4]);
}

void TextureWidget::onTopTextureChanged(bool) {
    int index = getTopFrameType();
    _imagepaths[index] = _toptexture->filepath();
    if (_topdrawtype->currentText() == "Texture") {
        emit topDrawTypeChanged(createTopTextureData());
    } else {
        emit topDrawTypeChanged(createTopColorTextureData());
    }
}

void TextureWidget::onTopTextureExtChanged(bool) {
    emit topDrawTypeChanged(createTopColorTextureData());
}

void TextureWidget::onBottomTextureChanged(bool) {
    int index = getBottomFrameType() + 4;
    _imagepaths[index] = _bottomtexture->filepath();
    emit bottomDrawTypeChanged(createBottomTextureData());
}

void TextureWidget::onFolderOpenTextureChanged(bool value) {
    if (value && _folderEnabled) {
        QString path = _folderopen->filepath().isEmpty() ? FolderIcon::DEFAULT_OPEN_ICON : _folderopen->filepath();
        emit folderImageChanged(FolderIcon::State::OPEN, QPixmap(path));
    }
}

void TextureWidget::onFolderCloseTextureChanged(bool value) {
    if (value && _folderEnabled) {
        QString path = _folderclose->filepath().isEmpty() ? FolderIcon::DEFAULT_CLOSE_ICON : _folderclose->filepath();
        emit folderImageChanged(FolderIcon::State::CLOSE, QPixmap(path));
    }
}

void TextureWidget::folderVisibilityChanged(bool value) {
    _folderEnabled = value;
    if (value) {
        onFolderOpenTextureChanged(true);
        onFolderCloseTextureChanged(true);
    } else {
        emit folderImageChanged(FolderIcon::State::OPEN, QPixmap(FolderIcon::DEFAULT_OPEN_ICON));
        emit folderImageChanged(FolderIcon::State::CLOSE, QPixmap(FolderIcon::DEFAULT_CLOSE_ICON));
    }
}

void TextureWidget::onFileLargeTextureChanged(bool value) {
    if (value && _fileEnabled) {
        QString path = _filelarge->filepath();
        emit fileImageChanged(GridIcon::Size::LARGE, QPixmap(path));
    }
}

void TextureWidget::onFileSmallTextureChanged(bool value) {
    if (value && _fileEnabled) {
        QString path = _filesmall->filepath();
        emit fileImageChanged(GridIcon::Size::SMALL, QPixmap(path));
    }
}

void TextureWidget::fileVisibilityChanged(bool value) {
    _fileEnabled = value;
    if (value) {
        onFileLargeTextureChanged(true);
        onFileSmallTextureChanged(true);
    } else {
        emit fileImageChanged(GridIcon::Size::LARGE, QPixmap());
        emit fileImageChanged(GridIcon::Size::SMALL, QPixmap());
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
}
