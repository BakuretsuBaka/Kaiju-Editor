#include <QSlider>

#include "colorwidget.h"
#include "swatchwidget.h"
#include "kameslider.h"

ColorWidget::ColorWidget(QWidget * parent) : QObject() {
    _accordion = new KameAccordion(parent);
    _accordion->setMultiActive(true);

    addTopScreenColors();
    addBottomScreenColors();
    addCursorColors();
    addFolderColors();
    addFileColors();
    addGameTextColors();
    addDemoTextColors();
    addArrowButtonColors();
    addOpenColors();
    addCloseColors();
    addFolderViewColors();
    addTopCornerButtonColors();
    addBottomCornerButtonColors();
}

ColorWidget::~ColorWidget() {
    delete _accordion;
    delete _dockWidget;
}

KameAccordion *ColorWidget::contents() {
    return _accordion;
}

int ColorWidget::createGroup(KameAccordion *accordion, QString title, QString tooltip) {
    ContentPane *header = new ContentPane(title);
    header->setHeaderTooltip(tooltip);
    header->setVisibleIconVisibility(true);
    int index = accordion->addContentPane(header);

    if (index != -1) {
        QFrame *contentFrame = accordion->getContentPane(index)->getContentFrame();
        contentFrame->setLayout(new QVBoxLayout());
    }
    return index;
}

QFrame *ColorWidget::getContent(KameAccordion *accordion, int index) {
    if (index != -1) {
        return accordion->getContentPane(index)->getContentFrame();
    }
    return 0;
}

void ColorWidget::setDockWidget(KameDockWidget *widget) {
    _dockWidget = widget;
}

void ColorWidget::onSwatchChanged(bool isEnabled) {
    _dockWidget->setEnabled(isEnabled);
}

void ColorWidget::addTopScreenColors() {
    SwatchWidget *topscreenbg = new SwatchWidget();
    topscreenbg->setTitle("Background Color");
    topscreenbg->setColorWidget(this);

    QFont font = QFont("Nimbus Sans", 10);

    KameSlider *gradientslider = new KameSlider();
    gradientslider->setTitle("Gradient");
    gradientslider->setUnits("%");
    gradientslider->setRange(0, 100);

    KameSlider *opacityslider = new KameSlider();
    opacityslider->setTitle("Opacity");
    opacityslider->setUnits("%");
    opacityslider->setRange(0, 100);
    
    KameSlider *altopacityslider = new KameSlider();
    altopacityslider->setTitle("Static Texture Opacity");
    altopacityslider->setUnits("%");
    altopacityslider->setRange(0, 100);

    KameSlider *gradientcolorslider = new KameSlider();
    gradientcolorslider->setTitle("Gradient Brightness");
    gradientcolorslider->setUnits("%");
    gradientcolorslider->setRange(0, 100);

    int index = createGroup(_accordion, "Top Screen", "Colors for the top screen when its draw type is set to color or color texture.");
    QFrame *topscreen = getContent(_accordion, index);
    topscreen->layout()->addWidget(topscreenbg);
    topscreen->layout()->addWidget(gradientslider);
    topscreen->layout()->addWidget(opacityslider);
    topscreen->layout()->addWidget(altopacityslider);
    topscreen->layout()->addWidget(gradientcolorslider);
    _accordion->getContentPane(index)->setMaximumHeight(topscreen->sizeHint().height());
}

void ColorWidget::addCursorColors() {
    SwatchWidget *dark = new SwatchWidget();
    dark->setTitle("Dark");
    dark->setColorWidget(this);
    SwatchWidget *main = new SwatchWidget();
    main->setTitle("Main");
    main->setColorWidget(this);
    SwatchWidget *light = new SwatchWidget();
    light->setTitle("Light");
    light->setColorWidget(this);
    SwatchWidget *glow = new SwatchWidget();
    glow->setTitle("Glow");
    glow->setColorWidget(this);

    int index = createGroup(_accordion, "Cursor", "Colors for the bottom screen cursor.");
    QFrame *cursor = getContent(_accordion, index);
    cursor->layout()->addWidget(dark);
    cursor->layout()->addWidget(main);
    cursor->layout()->addWidget(light);
    cursor->layout()->addWidget(glow);
    _accordion->getContentPane(index)->setMaximumHeight(cursor->sizeHint().height());
}

void ColorWidget::addFolderColors() {
    SwatchWidget *dark = new SwatchWidget();
    dark->setTitle("Dark");
    dark->setColorWidget(this);
    SwatchWidget *main = new SwatchWidget();
    main->setTitle("Main");
    main->setColorWidget(this);
    SwatchWidget *light = new SwatchWidget();
    light->setTitle("Light");
    light->setColorWidget(this);
    SwatchWidget *shadow = new SwatchWidget();
    shadow->setTitle("Shadow");
    shadow->setColorWidget(this);

    int index = createGroup(_accordion, "3D Folder", "Colors for the 3D folder in the top screen.");
    QFrame *folder = getContent(_accordion, index);
    folder->layout()->addWidget(dark);
    folder->layout()->addWidget(main);
    folder->layout()->addWidget(light);
    folder->layout()->addWidget(shadow);
    _accordion->getContentPane(index)->setMaximumHeight(folder->sizeHint().height());
}

void ColorWidget::addFileColors() {
    SwatchWidget *dark = new SwatchWidget();
    dark->setTitle("Dark");
    dark->setColorWidget(this);
    SwatchWidget *main = new SwatchWidget();
    main->setTitle("Main");
    main->setColorWidget(this);
    SwatchWidget *light = new SwatchWidget();
    light->setTitle("Light");
    light->setColorWidget(this);
    SwatchWidget *shadow = new SwatchWidget();
    shadow->setTitle("Shadow");
    shadow->setColorWidget(this);
    shadow->setShowAlpha(true);

    int index = createGroup(_accordion, "File Frames", "Colors for the frame around the file icons in the bottom screen.");
    QFrame *file = getContent(_accordion, index);
    file->layout()->addWidget(dark);
    file->layout()->addWidget(main);
    file->layout()->addWidget(light);
    file->layout()->addWidget(shadow);
    _accordion->getContentPane(index)->setMaximumHeight(file->sizeHint().height());
}

void ColorWidget::addArrowButtonColors() {
    QFont font = QFont("Nimbus Sans", 11);
    QLabel *button = new QLabel("Button");
    button->setFont(font);

    SwatchWidget *dark = new SwatchWidget();
    dark->setTitle("Dark");
    dark->setColorWidget(this);
    SwatchWidget *main = new SwatchWidget();
    main->setTitle("Main");
    main->setColorWidget(this);
    SwatchWidget *light = new SwatchWidget();
    light->setTitle("Light");
    light->setColorWidget(this);
    SwatchWidget *shadow = new SwatchWidget();
    shadow->setTitle("Shadow");
    shadow->setColorWidget(this);
    shadow->setShowAlpha(true);

    QLabel *arrow = new QLabel("Arrow");
    arrow->setFont(font);
    
    SwatchWidget *border = new SwatchWidget();
    border->setTitle("Border");
    border->setColorWidget(this);
    SwatchWidget *unpressed = new SwatchWidget();
    unpressed->setTitle("Unpressed");
    unpressed->setColorWidget(this);
    SwatchWidget *pressed = new SwatchWidget();
    pressed->setTitle("Pressed");
    pressed->setColorWidget(this);

    int index = createGroup(_accordion, "Arrow Buttons", "Colors for the arrow buttons in the bottom screen.");
    QFrame *arrowbutton = getContent(_accordion, index);
    arrowbutton->layout()->addWidget(button);
    arrowbutton->layout()->addWidget(dark);
    arrowbutton->layout()->addWidget(main);
    arrowbutton->layout()->addWidget(light);
    arrowbutton->layout()->addWidget(shadow);
    arrowbutton->layout()->addWidget(arrow);
    arrowbutton->layout()->addWidget(border);
    arrowbutton->layout()->addWidget(unpressed);
    arrowbutton->layout()->addWidget(pressed);
    _accordion->getContentPane(index)->setMaximumHeight(arrowbutton->sizeHint().height());
}

void ColorWidget::addOpenColors() {
    KameSlider *textshadowpos = new KameSlider();
    textshadowpos->setTitle("Text Shadow Position");
    textshadowpos->setUnits("px");
    textshadowpos->setRange(-3, 3);

    SwatchWidget *dark = new SwatchWidget();
    dark->setTitle("Dark");
    dark->setColorWidget(this);
    SwatchWidget *main = new SwatchWidget();
    main->setTitle("Main");
    main->setColorWidget(this);
    SwatchWidget *light = new SwatchWidget();
    light->setTitle("Light");
    light->setColorWidget(this);
    SwatchWidget *shadow = new SwatchWidget();
    shadow->setTitle("Shadow");
    shadow->setShowAlpha(true);
    shadow->setColorWidget(this);
    SwatchWidget *glow = new SwatchWidget();
    glow->setTitle("Glow");
    glow->setColorWidget(this);
    SwatchWidget *textshadow = new SwatchWidget();
    textshadow->setTitle("Text Shadow");
    textshadow->setColorWidget(this);
    SwatchWidget *textmain = new SwatchWidget();
    textmain->setTitle("Text Main");
    textmain->setColorWidget(this);
    SwatchWidget *textselected = new SwatchWidget();
    textselected->setTitle("Text Selected");
    textselected->setColorWidget(this);

    int index = createGroup(_accordion, "Launch Buttons", "Colors for the bottom buttons in the bottom screen.");
    QFrame *open = getContent(_accordion, index);
    open->layout()->addWidget(textshadowpos);
    open->layout()->addWidget(dark);
    open->layout()->addWidget(main);
    open->layout()->addWidget(light);
    open->layout()->addWidget(shadow);
    open->layout()->addWidget(glow);
    open->layout()->addWidget(textshadow);
    open->layout()->addWidget(textmain);
    open->layout()->addWidget(textselected);

    _accordion->getContentPane(index)->setMaximumHeight(open->sizeHint().height());
}

void ColorWidget::addCloseColors() {
    KameSlider *textshadowpos = new KameSlider();
    textshadowpos->setTitle("Text Shadow Position");
    textshadowpos->setUnits("px");
    textshadowpos->setRange(-3, 3);

    SwatchWidget *dark = new SwatchWidget();
    dark->setTitle("Dark");
    dark->setColorWidget(this);
    SwatchWidget *main = new SwatchWidget();
    main->setTitle("Main");
    main->setColorWidget(this);
    SwatchWidget *light = new SwatchWidget();
    light->setTitle("Light");
    light->setColorWidget(this);
    SwatchWidget *shadow = new SwatchWidget();
    shadow->setTitle("Shadow");
    shadow->setColorWidget(this);
    shadow->setShowAlpha(true);
    SwatchWidget *glow = new SwatchWidget();
    glow->setTitle("Glow");
    glow->setColorWidget(this);
    SwatchWidget *textshadow = new SwatchWidget();
    textshadow->setTitle("Text Shadow");
    textshadow->setColorWidget(this);
    SwatchWidget *textmain = new SwatchWidget();
    textmain->setTitle("Text Main");
    textmain->setColorWidget(this);
    SwatchWidget *textselected = new SwatchWidget();
    textselected->setTitle("Text Selected");
    textselected->setColorWidget(this);

    int index = createGroup(_accordion, "Quit Button", "Colors for the quit button (when an app is running) in the bottom screen.");
    QFrame *close = getContent(_accordion, index);
    close->layout()->addWidget(textshadowpos);
    close->layout()->addWidget(dark);
    close->layout()->addWidget(main);
    close->layout()->addWidget(light);
    close->layout()->addWidget(shadow);
    close->layout()->addWidget(glow);
    close->layout()->addWidget(textshadow);
    close->layout()->addWidget(textmain);
    close->layout()->addWidget(textselected);

    _accordion->getContentPane(index)->setMaximumHeight(close->sizeHint().height());
}

void ColorWidget::addGameTextColors() {
    SwatchWidget *main = new SwatchWidget();
    main->setTitle("Main");
    main->setColorWidget(this);
    SwatchWidget *light = new SwatchWidget();
    light->setTitle("Light");
    light->setColorWidget(this);
    SwatchWidget *shadow = new SwatchWidget();
    shadow->setTitle("Shadow");
    shadow->setColorWidget(this);
    shadow->setShowAlpha(true);
    SwatchWidget *textmain = new SwatchWidget();
    textmain->setTitle("Text");
    textmain->setColorWidget(this);

    int index = createGroup(_accordion, "Game Text", "Colors for the tooltip that appears above bottom screen icons on the highest zoom level.");
    QFrame *gametext = getContent(_accordion, index);
    gametext->layout()->addWidget(main);
    gametext->layout()->addWidget(light);
    gametext->layout()->addWidget(shadow);
    gametext->layout()->addWidget(textmain);
    _accordion->getContentPane(index)->setMaximumHeight(gametext->sizeHint().height());
}

void ColorWidget::addBottomScreenColors() {
    QFont font = QFont("Nimbus Sans", 11);
    QLabel *inner = new QLabel("Inner Frame");
    inner->setFont(font);

    SwatchWidget *dark = new SwatchWidget();
    dark->setTitle("Dark");
    dark->setColorWidget(this);
    SwatchWidget *main = new SwatchWidget();
    main->setTitle("Main");
    main->setColorWidget(this);
    SwatchWidget *light = new SwatchWidget();
    light->setTitle("Light");
    light->setColorWidget(this);
    SwatchWidget *shadow = new SwatchWidget();
    shadow->setTitle("Shadow");
    shadow->setColorWidget(this);
    shadow->setShowAlpha(true);

    QLabel *outer = new QLabel("Background");
    outer->setFont(font);

    SwatchWidget *darkouter = new SwatchWidget();
    darkouter->setTitle("Dark");
    darkouter->setColorWidget(this);
    SwatchWidget *mainouter = new SwatchWidget();
    mainouter->setTitle("Main");
    mainouter->setColorWidget(this);
    SwatchWidget *lightouter = new SwatchWidget();
    lightouter->setTitle("Light");
    lightouter->setColorWidget(this);

    int index = createGroup(_accordion, "Bottom Screen", "Colors for the bottom screen background if its draw type is color.");
    QFrame *bottom = getContent(_accordion, index);
    bottom->layout()->addWidget(inner);
    bottom->layout()->addWidget(dark);
    bottom->layout()->addWidget(main);
    bottom->layout()->addWidget(light);
    bottom->layout()->addWidget(shadow);
    bottom->layout()->addWidget(outer);
    bottom->layout()->addWidget(darkouter);
    bottom->layout()->addWidget(mainouter);
    bottom->layout()->addWidget(lightouter);
    _accordion->getContentPane(index)->setMaximumHeight(bottom->sizeHint().height());
}

void ColorWidget::addFolderViewColors() {
    QFont font = QFont("Nimbus Sans", 11);
    QLabel *bg = new QLabel("Background");
    bg->setFont(font);

    SwatchWidget *bgdark = new SwatchWidget();
    bgdark->setTitle("Dark");
    bgdark->setColorWidget(this);
    SwatchWidget *bgmain = new SwatchWidget();
    bgmain->setTitle("Main");
    bgmain->setColorWidget(this);
    SwatchWidget *bglight = new SwatchWidget();
    bglight->setTitle("Light");
    bglight->setColorWidget(this);
    SwatchWidget *bgshadow = new SwatchWidget();
    bgshadow->setTitle("Shadow");
    bgshadow->setColorWidget(this);
    bgshadow->setShowAlpha(true);

    QLabel *arrow = new QLabel("Back Button");
    arrow->setFont(font);

    KameSlider *textshadowpos = new KameSlider();
    textshadowpos->setTitle("Text Shadow Position");
    textshadowpos->setUnits("px");
    textshadowpos->setRange(-3, 3);

    SwatchWidget *dark = new SwatchWidget();
    dark->setTitle("Dark");
    dark->setColorWidget(this);
    SwatchWidget *main = new SwatchWidget();
    main->setTitle("Main");
    main->setColorWidget(this);
    SwatchWidget *light = new SwatchWidget();
    light->setTitle("Light");
    light->setColorWidget(this);
    SwatchWidget *shadow = new SwatchWidget();
    shadow->setTitle("Shadow");
    shadow->setColorWidget(this);
    shadow->setShowAlpha(true);
    SwatchWidget *glow = new SwatchWidget();
    glow->setTitle("Glow");
    glow->setColorWidget(this);
    SwatchWidget *textshadow = new SwatchWidget();
    textshadow->setTitle("Text Shadow");
    textshadow->setColorWidget(this);
    SwatchWidget *textmain = new SwatchWidget();
    textmain->setTitle("Text Main");
    textmain->setColorWidget(this);
    SwatchWidget *textselected = new SwatchWidget();
    textselected->setTitle("Text Selected");
    textselected->setColorWidget(this);


    int index = createGroup(_accordion, "Folder View", "Colors for the bottom screen when you open a folder.");
    QFrame *folder = getContent(_accordion, index);
    folder->layout()->addWidget(bg);
    folder->layout()->addWidget(bgdark);
    folder->layout()->addWidget(bgmain);
    folder->layout()->addWidget(bglight);
    folder->layout()->addWidget(bgshadow);

    folder->layout()->addWidget(arrow);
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
    main->setColorWidget(this);
    SwatchWidget *light = new SwatchWidget();
    light->setTitle("Light");
    light->setColorWidget(this);
    SwatchWidget *shadow = new SwatchWidget();
    shadow->setTitle("Shadow");
    shadow->setColorWidget(this);
    SwatchWidget *textmain = new SwatchWidget();
    textmain->setTitle("Text");
    textmain->setColorWidget(this);

    int index = createGroup(_accordion, "Top Corner Buttons", "Colors for the corner buttons in the top screen.");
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
    dark->setColorWidget(this);
    SwatchWidget *main = new SwatchWidget();
    main->setTitle("Main");
    main->setColorWidget(this);
    SwatchWidget *light = new SwatchWidget();
    light->setTitle("Light");
    light->setColorWidget(this);
    SwatchWidget *shadow = new SwatchWidget();
    shadow->setTitle("Shadow");
    shadow->setColorWidget(this);
    SwatchWidget *iconmain = new SwatchWidget();
    iconmain->setTitle("Icon Main");
    iconmain->setColorWidget(this);
    SwatchWidget *iconlight = new SwatchWidget();
    iconlight->setTitle("Icon Light");
    iconlight->setColorWidget(this);
    SwatchWidget *icontextmain = new SwatchWidget();
    icontextmain->setTitle("Icon Text Main");
    icontextmain->setColorWidget(this);

    int index = createGroup(_accordion, "Bottom Corner Buttons", "Colors for the corner buttons on the bottom screen.");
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
    main->setColorWidget(this);
    SwatchWidget *textmain = new SwatchWidget();
    textmain->setTitle("Text");
    textmain->setColorWidget(this);

    int index = createGroup(_accordion, "Demo Text", "Colors for the text that appears at the bottom of the top screen when certain apps in the bottom screen are selected.");
    QFrame *demo = getContent(_accordion, index);
    demo->layout()->addWidget(main);
    demo->layout()->addWidget(textmain);
    _accordion->getContentPane(index)->setMaximumHeight(demo->sizeHint().height());
}
