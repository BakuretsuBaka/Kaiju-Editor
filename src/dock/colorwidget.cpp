#include "colorwidget.h"
#include "kameslider.h"
#include "../sourcefile.h"

const QString ColorWidget::WARNING_MESSAGE = "This color appears to be unused. You can modify it, and it will be saved into your theme, but it will not appear in the preview and may not show up on your 3DS.";

ColorWidget::ColorWidget(QWidget * parent) : AccordionWidget(parent) {
    _warning = new Warning();

    addCursorColors();
    addFolderColors();
    addFileColors();
    addGameTextColors();
    addDemoTextColors();
    addArrowButtonBaseColors();
    addArrowButtonArrowColors();
    addOpenCloseColors();
    addFolderViewColors();
    addFolderBackButtonColors();
    addTopCornerButtonColors();
    addBottomCornerButtonColors();

    reset();
}

ColorWidget::~ColorWidget() {
    delete _warning;

    for(auto map : _swatches.keys()) {
        qDeleteAll(_swatches[map]);
    }
}

ColorDialog *ColorWidget::colorDialog(QString layer, QString name) {
    return _swatches[layer][name]->swatch()->dialog();
}

void ColorWidget::load() {
    bool showDefault = true;
    for (auto swatch : _swatches["cursor"].keys()) {
        if (SourceFile::cursorcolors[swatch].isValid()) {
            showDefault = false;
            _swatches["cursor"][swatch]->swatch()->setColor(SourceFile::cursorcolors[swatch]);
        } else {
            _swatches["cursor"][swatch]->swatch()->setColor(QColor(Qt::transparent));
        }
    }
    SourceFile::cursorcolorEnabled = !showDefault;
    _accordion->getContentPane(_accordionindex["cursor"])->setIconVisibility(!showDefault);

    emit cursorColorChanged(showDefault);

    showDefault = true;
    for (auto swatch : _swatches["folder"].keys()) {
        if (SourceFile::foldercolors[swatch].isValid()) {
            showDefault = false;
            _swatches["folder"][swatch]->swatch()->setColor(SourceFile::foldercolors[swatch]);
        } else {
            _swatches["folder"][swatch]->swatch()->setColor(QColor(Qt::transparent));
        }
    }
    SourceFile::foldercolorEnabled = !showDefault;
    _accordion->getContentPane(_accordionindex["folder"])->setIconVisibility(!showDefault);

    emit folderColorChanged(showDefault);

    showDefault = true;
    for (auto swatch : _swatches["file"].keys()) {
        if (SourceFile::filecolors[swatch].isValid()) {
            showDefault = false;
            _swatches["file"][swatch]->swatch()->setColor(SourceFile::filecolors[swatch]);
        } else {
            _swatches["file"][swatch]->swatch()->setColor(QColor(Qt::transparent));
        }
    }
    SourceFile::filecolorEnabled = !showDefault;
    _accordion->getContentPane(_accordionindex["file"])->setIconVisibility(!showDefault);

    emit fileColorChanged(showDefault);
}

void ColorWidget::reset() {
    for (auto swatch : _swatches["cursor"].keys()) {
        _swatches["cursor"][swatch]->swatch()->setColor(QColor(Qt::transparent));
    }

    _accordion->getContentPane(_accordionindex["cursor"])->setIconVisibility(false);
    emit cursorColorChanged(true);

    for (auto swatch : _swatches["folder"].keys()) {
        _swatches["folder"][swatch]->swatch()->setColor(QColor(Qt::transparent));
    }

    _accordion->getContentPane(_accordionindex["folder"])->setIconVisibility(false);
    emit folderColorChanged(true);

    for (auto swatch : _swatches["file"].keys()) {
        _swatches["file"][swatch]->swatch()->setColor(QColor(Qt::transparent));
    }

    _accordion->getContentPane(_accordionindex["file"])->setIconVisibility(false);
    emit fileColorChanged(true);
}

void ColorWidget::saveCursorColor(bool value) {
    if (value) {
        for (auto swatch : _swatches["cursor"].keys()) {
            SourceFile::cursorcolors[swatch] = _swatches["cursor"][swatch]->color();
            SourceFile::cursorcolors[swatch].setAlphaF(1);
        }
        SourceFile::recentlyModified = true;
    }
    _accordion->getContentPane(_accordionindex["cursor"])->setIconVisibility(true);
    emit cursorColorChanged(false);
}

void ColorWidget::saveFolderColor(bool value) {
    if (value) {
        for (auto swatch : _swatches["folder"].keys()) {
            SourceFile::foldercolors[swatch] = _swatches["folder"][swatch]->color();
            SourceFile::foldercolors[swatch].setAlphaF(1);
        }
        SourceFile::recentlyModified = true;
    }
    _accordion->getContentPane(_accordionindex["folder"])->setIconVisibility(true);
    emit folderColorChanged(false);
}

void ColorWidget::saveFileColor(bool value) {
    if (value) {
        for (auto swatch : _swatches["file"].keys()) {
            SourceFile::filecolors[swatch] = _swatches["file"][swatch]->color();
            if (swatch != "shadow") {
                SourceFile::filecolors[swatch].setAlphaF(1);
            }
        }
        SourceFile::recentlyModified = true;
    }
    _accordion->getContentPane(_accordionindex["file"])->setIconVisibility(true);
    emit fileColorChanged(false);
}

void ColorWidget::cursorVisibilityChanged(bool visible) {
    SourceFile::cursorcolorEnabled = visible;
    emit cursorColorChanged(!visible);
}

void ColorWidget::folderVisibilityChanged(bool visible) {
    SourceFile::foldercolorEnabled = visible;
    emit folderColorChanged(!visible);
}

void ColorWidget::fileVisibilityChanged(bool visible) {
    SourceFile::filecolorEnabled = visible;
    emit fileColorChanged(!visible);
}

void ColorWidget::addCursorColors() {
    SwatchWidget *dark = new SwatchWidget();
    dark->setTitle("Dark");
    dark->setAccordionWidget(this);
    SwatchWidget *main = new SwatchWidget();
    main->setTitle("Main");
    main->setAccordionWidget(this);
    SwatchWidget *light = new SwatchWidget();
    light->setTitle("Light");
    light->setAccordionWidget(this);
    SwatchWidget *glow = new SwatchWidget();
    glow->setTitle("Glow");
    glow->setAccordionWidget(this);

    int index = createGroup(_accordion, "Cursor", "Colors for the bottom screen cursor.", true);
    _accordionindex["cursor"] = index;
    QFrame *cursor = getContent(_accordion, index);
    cursor->layout()->addWidget(dark);
    cursor->layout()->addWidget(main);
    cursor->layout()->addWidget(light);
    cursor->layout()->addWidget(glow);
    _accordion->getContentPane(index)->setMaximumHeight(cursor->sizeHint().height());

    QMap<QString, SwatchWidget*> cursormap;
    cursormap["dark"] = dark;
    cursormap["main"] = main;
    cursormap["light"] = light;
    cursormap["glow"] = glow;

    _swatches["cursor"] = cursormap;

    connect(dark->swatch(), &ColorSwatch::stateChanged, this, &ColorWidget::saveCursorColor);
    connect(main->swatch(), &ColorSwatch::stateChanged, this, &ColorWidget::saveCursorColor);
    connect(light->swatch(), &ColorSwatch::stateChanged, this, &ColorWidget::saveCursorColor);
    connect(glow->swatch(), &ColorSwatch::stateChanged, this, &ColorWidget::saveCursorColor);
    connect(_accordion->getContentPane(index), &ContentPane::visibilityToggled, this, &ColorWidget::cursorVisibilityChanged);
}

void ColorWidget::addFolderColors() {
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
    shadow->setIndicator(_warning->icon(), tr(qPrintable(WARNING_MESSAGE)));
    shadow->setAccordionWidget(this);

    int index = createGroup(_accordion, "3D Folder", "Colors for the 3D folder in the top screen.", true);
    _accordionindex["folder"] = index;
    QFrame *folder = getContent(_accordion, index);
    folder->layout()->addWidget(dark);
    folder->layout()->addWidget(main);
    folder->layout()->addWidget(light);
    folder->layout()->addWidget(shadow);
    _accordion->getContentPane(index)->setMaximumHeight(folder->sizeHint().height());

    QMap<QString, SwatchWidget*> foldermap;
    foldermap["dark"] = dark;
    foldermap["main"] = main;
    foldermap["light"] = light;
    foldermap["shadow"] = shadow;

    _swatches["folder"] = foldermap;

    connect(dark->swatch(), &ColorSwatch::stateChanged, this, &ColorWidget::saveFolderColor);
    connect(main->swatch(), &ColorSwatch::stateChanged, this, &ColorWidget::saveFolderColor);
    connect(light->swatch(), &ColorSwatch::stateChanged, this, &ColorWidget::saveFolderColor);
    // unused?
    //connect(shadow->swatch(), &ColorSwatch::stateChanged, this, &ColorWidget::saveFolderColor);
    connect(_accordion->getContentPane(index), &ContentPane::visibilityToggled, this, &ColorWidget::folderVisibilityChanged);
}

void ColorWidget::addFileColors() {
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

    int index = createGroup(_accordion, "File Frames", "Colors for the frame around the file icons in the bottom screen.", true);
    _accordionindex["file"] = index;
    QFrame *file = getContent(_accordion, index);
    file->layout()->addWidget(dark);
    file->layout()->addWidget(main);
    file->layout()->addWidget(light);
    file->layout()->addWidget(shadow);
    _accordion->getContentPane(index)->setMaximumHeight(file->sizeHint().height());

    QMap<QString, SwatchWidget*> filemap;
    filemap["dark"] = dark;
    filemap["main"] = main;
    filemap["light"] = light;
    filemap["shadow"] = shadow;

    _swatches["file"] = filemap;

    connect(dark->swatch(), &ColorSwatch::stateChanged, this, &ColorWidget::saveFileColor);
    connect(main->swatch(), &ColorSwatch::stateChanged, this, &ColorWidget::saveFileColor);
    connect(light->swatch(), &ColorSwatch::stateChanged, this, &ColorWidget::saveFileColor);
    connect(shadow->swatch(), &ColorSwatch::stateChanged, this, &ColorWidget::saveFileColor);
    connect(_accordion->getContentPane(index), &ContentPane::visibilityToggled, this, &ColorWidget::fileVisibilityChanged);
}

void ColorWidget::addArrowButtonBaseColors() {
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
    
    int index = createGroup(_accordion, "Arrow Buttons (Base)", "Background colors for the arrow buttons in the bottom screen.", true);
    QFrame *arrowbutton = getContent(_accordion, index);
    arrowbutton->layout()->addWidget(dark);
    arrowbutton->layout()->addWidget(main);
    arrowbutton->layout()->addWidget(light);
    arrowbutton->layout()->addWidget(shadow);
    _accordion->getContentPane(index)->setMaximumHeight(arrowbutton->sizeHint().height());
}

void ColorWidget::addArrowButtonArrowColors() {
    SwatchWidget *border = new SwatchWidget();
    border->setTitle("Border");
    border->setAccordionWidget(this);
    SwatchWidget *unpressed = new SwatchWidget();
    unpressed->setTitle("Unpressed");
    unpressed->setAccordionWidget(this);
    SwatchWidget *pressed = new SwatchWidget();
    pressed->setTitle("Pressed");
    pressed->setAccordionWidget(this);

    int index = createGroup(_accordion, "Arrow Buttons (Arrow)", "Colors for the icon on the arrow buttons in the bottom screen.", true);
    QFrame *arrowbutton = getContent(_accordion, index);
    arrowbutton->layout()->addWidget(border);
    arrowbutton->layout()->addWidget(unpressed);
    arrowbutton->layout()->addWidget(pressed);
    _accordion->getContentPane(index)->setMaximumHeight(arrowbutton->sizeHint().height());
}

void ColorWidget::addOpenCloseColors() {
    QFont font = QFont("Nimbus Sans", 11);
    QLabel *openbutton = new QLabel("Open Button");
    openbutton->setFont(font);

    KameSlider *opentextshadowpos = new KameSlider();
    opentextshadowpos->setTitle("Text Shadow Position");
    opentextshadowpos->setUnits("px");
    opentextshadowpos->setRange(-3, 3);

    SwatchWidget *opendark = new SwatchWidget();
    opendark->setTitle("Dark");
    opendark->setAccordionWidget(this);
    SwatchWidget *openmain = new SwatchWidget();
    openmain->setTitle("Main");
    openmain->setAccordionWidget(this);
    SwatchWidget *openlight = new SwatchWidget();
    openlight->setTitle("Light");
    openlight->setAccordionWidget(this);
    SwatchWidget *openshadow = new SwatchWidget();
    openshadow->setTitle("Shadow");
    openshadow->setShowAlpha(true);
    openshadow->setAccordionWidget(this);
    SwatchWidget *openglow = new SwatchWidget();
    openglow->setTitle("Glow");
    openglow->setAccordionWidget(this);
    SwatchWidget *opentextshadow = new SwatchWidget();
    opentextshadow->setTitle("Text Shadow");
    opentextshadow->setAccordionWidget(this);
    SwatchWidget *opentextmain = new SwatchWidget();
    opentextmain->setTitle("Text Main");
    opentextmain->setAccordionWidget(this);
    SwatchWidget *opentextselected = new SwatchWidget();
    opentextselected->setTitle("Text Selected");
    opentextselected->setAccordionWidget(this);

    QLabel *closebutton = new QLabel("Close Button");
    closebutton->setFont(font);

    KameSlider *closetextshadowpos = new KameSlider();
    closetextshadowpos->setTitle("Text Shadow Position");
    closetextshadowpos->setUnits("px");
    closetextshadowpos->setRange(-3, 3);

    SwatchWidget *closedark = new SwatchWidget();
    closedark->setTitle("Dark");
    closedark->setAccordionWidget(this);
    SwatchWidget *closemain = new SwatchWidget();
    closemain->setTitle("Main");
    closemain->setAccordionWidget(this);
    SwatchWidget *closelight = new SwatchWidget();
    closelight->setTitle("Light");
    closelight->setAccordionWidget(this);
    SwatchWidget *closeshadow = new SwatchWidget();
    closeshadow->setTitle("Shadow");
    closeshadow->setAccordionWidget(this);
    closeshadow->setShowAlpha(true);
    SwatchWidget *closeglow = new SwatchWidget();
    closeglow->setTitle("Glow");
    closeglow->setAccordionWidget(this);
    SwatchWidget *closetextshadow = new SwatchWidget();
    closetextshadow->setTitle("Text Shadow");
    closetextshadow->setAccordionWidget(this);
    SwatchWidget *closetextmain = new SwatchWidget();
    closetextmain->setTitle("Text Main");
    closetextmain->setAccordionWidget(this);
    SwatchWidget *closetextselected = new SwatchWidget();
    closetextselected->setTitle("Text Selected");
    closetextselected->setAccordionWidget(this);

    int index = createGroup(_accordion, "Open/Close Buttons", "Colors for the bottom buttons in the bottom screen.", true);
    QFrame *openclose = getContent(_accordion, index);
    openclose->layout()->addWidget(openbutton);
    openclose->layout()->addWidget(opentextshadowpos);
    openclose->layout()->addWidget(opendark);
    openclose->layout()->addWidget(openmain);
    openclose->layout()->addWidget(openlight);
    openclose->layout()->addWidget(openshadow);
    openclose->layout()->addWidget(openglow);
    openclose->layout()->addWidget(opentextshadow);
    openclose->layout()->addWidget(opentextmain);
    openclose->layout()->addWidget(opentextselected);
    openclose->layout()->addWidget(closebutton);
    openclose->layout()->addWidget(closetextshadowpos);
    openclose->layout()->addWidget(closedark);
    openclose->layout()->addWidget(closemain);
    openclose->layout()->addWidget(closelight);
    openclose->layout()->addWidget(closeshadow);
    openclose->layout()->addWidget(closeglow);
    openclose->layout()->addWidget(closetextshadow);
    openclose->layout()->addWidget(closetextmain);
    openclose->layout()->addWidget(closetextselected);

    _accordion->getContentPane(index)->setMaximumHeight(openclose->sizeHint().height());
}

void ColorWidget::addGameTextColors() {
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
    SwatchWidget *textmain = new SwatchWidget();
    textmain->setTitle("Text");
    textmain->setAccordionWidget(this);

    int index = createGroup(_accordion, "Game Text", "Colors for the tooltip that appears above bottom screen icons on the highest zoom level.", true);
    QFrame *gametext = getContent(_accordion, index);
    gametext->layout()->addWidget(main);
    gametext->layout()->addWidget(light);
    gametext->layout()->addWidget(shadow);
    gametext->layout()->addWidget(textmain);
    _accordion->getContentPane(index)->setMaximumHeight(gametext->sizeHint().height());
}

void ColorWidget::addFolderViewColors() {
    SwatchWidget *bgdark = new SwatchWidget();
    bgdark->setTitle("Dark");
    bgdark->setAccordionWidget(this);
    SwatchWidget *bgmain = new SwatchWidget();
    bgmain->setTitle("Main");
    bgmain->setAccordionWidget(this);
    SwatchWidget *bglight = new SwatchWidget();
    bglight->setTitle("Light");
    bglight->setAccordionWidget(this);
    SwatchWidget *bgshadow = new SwatchWidget();
    bgshadow->setTitle("Shadow");
    bgshadow->setAccordionWidget(this);
    bgshadow->setShowAlpha(true);

    int index = createGroup(_accordion, "Folder View", "Colors for the bottom screen when you open a folder.", true);
    QFrame *folder = getContent(_accordion, index);
    folder->layout()->addWidget(bgdark);
    folder->layout()->addWidget(bgmain);
    folder->layout()->addWidget(bglight);
    folder->layout()->addWidget(bgshadow);
    _accordion->getContentPane(index)->setMaximumHeight(folder->sizeHint().height());
}

void ColorWidget::addFolderBackButtonColors() {
    KameSlider *textshadowpos = new KameSlider();
    textshadowpos->setTitle("Text Shadow Position");
    textshadowpos->setUnits("px");
    textshadowpos->setRange(-3, 3);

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
    SwatchWidget *glow = new SwatchWidget();
    glow->setTitle("Glow");
    glow->setAccordionWidget(this);
    SwatchWidget *textshadow = new SwatchWidget();
    textshadow->setTitle("Text Shadow");
    textshadow->setAccordionWidget(this);
    SwatchWidget *textmain = new SwatchWidget();
    textmain->setTitle("Text Main");
    textmain->setAccordionWidget(this);
    SwatchWidget *textselected = new SwatchWidget();
    textselected->setTitle("Text Selected");
    textselected->setAccordionWidget(this);

    int index = createGroup(_accordion, "Folder Back Buttons", "Colors for the folder view back button.", true);
    QFrame *folder = getContent(_accordion, index);
    folder->layout()->addWidget(textshadowpos);
    folder->layout()->addWidget(dark);
    folder->layout()->addWidget(main);
    folder->layout()->addWidget(light);
    folder->layout()->addWidget(shadow);
    folder->layout()->addWidget(glow);
    folder->layout()->addWidget(textshadow);
    folder->layout()->addWidget(textmain);
    folder->layout()->addWidget(textselected);
    _accordion->getContentPane(index)->setMaximumHeight(folder->sizeHint().height());
}

void ColorWidget::addTopCornerButtonColors() {
    SwatchWidget *main = new SwatchWidget();
    main->setTitle("Main");
    main->setAccordionWidget(this);
    SwatchWidget *light = new SwatchWidget();
    light->setTitle("Light");
    light->setAccordionWidget(this);
    SwatchWidget *shadow = new SwatchWidget();
    shadow->setTitle("Shadow");
    shadow->setAccordionWidget(this);
    SwatchWidget *textmain = new SwatchWidget();
    textmain->setTitle("Text");
    textmain->setAccordionWidget(this);

    int index = createGroup(_accordion, "Top Corner Buttons", "Colors for the corner buttons in the top screen.", true);
    QFrame *topcorner = getContent(_accordion, index);
    topcorner->layout()->addWidget(main);
    topcorner->layout()->addWidget(light);
    topcorner->layout()->addWidget(shadow);
    topcorner->layout()->addWidget(textmain);
    _accordion->getContentPane(index)->setMaximumHeight(topcorner->sizeHint().height());
}

void ColorWidget::addBottomCornerButtonColors() {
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
    SwatchWidget *iconmain = new SwatchWidget();
    iconmain->setTitle("Icon Main");
    iconmain->setAccordionWidget(this);
    SwatchWidget *iconlight = new SwatchWidget();
    iconlight->setTitle("Icon Light");
    iconlight->setAccordionWidget(this);
    SwatchWidget *icontextmain = new SwatchWidget();
    icontextmain->setTitle("Icon Text Main");
    icontextmain->setAccordionWidget(this);

    int index = createGroup(_accordion, "Bottom Corner Buttons", "Colors for the corner buttons on the bottom screen.", true);
    QFrame *bottomcorner = getContent(_accordion, index);
    bottomcorner->layout()->addWidget(dark);
    bottomcorner->layout()->addWidget(main);
    bottomcorner->layout()->addWidget(light);
    bottomcorner->layout()->addWidget(shadow);
    bottomcorner->layout()->addWidget(iconmain);
    bottomcorner->layout()->addWidget(iconlight);
    bottomcorner->layout()->addWidget(icontextmain);

    _accordion->getContentPane(index)->setMaximumHeight(bottomcorner->sizeHint().height());
}

void ColorWidget::addDemoTextColors() {
    SwatchWidget *main = new SwatchWidget();
    main->setTitle("Main");
    main->setAccordionWidget(this);
    SwatchWidget *textmain = new SwatchWidget();
    textmain->setTitle("Text");
    textmain->setAccordionWidget(this);

    int index = createGroup(_accordion, "Demo Text", "Colors for the text that appears at the bottom of the top screen when certain apps in the bottom screen are selected.", true);
    QFrame *demo = getContent(_accordion, index);
    demo->layout()->addWidget(main);
    demo->layout()->addWidget(textmain);
    _accordion->getContentPane(index)->setMaximumHeight(demo->sizeHint().height());
}
