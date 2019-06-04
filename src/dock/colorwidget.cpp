#include "colorwidget.h"
#include "swatchwidget.h"
#include "kameslider.h"

ColorWidget::ColorWidget(QWidget * parent) : AccordionWidget(parent) {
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

    int index = createGroup(_accordion, "3D Folder", "Colors for the 3D folder in the top screen.", true);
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

    QLabel *arrow = new QLabel("Arrow");
    arrow->setFont(font);
    
    SwatchWidget *border = new SwatchWidget();
    border->setTitle("Border");
    border->setAccordionWidget(this);
    SwatchWidget *unpressed = new SwatchWidget();
    unpressed->setTitle("Unpressed");
    unpressed->setAccordionWidget(this);
    SwatchWidget *pressed = new SwatchWidget();
    pressed->setTitle("Pressed");
    pressed->setAccordionWidget(this);

    int index = createGroup(_accordion, "Arrow Buttons", "Colors for the arrow buttons in the bottom screen.", true);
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
    dark->setAccordionWidget(this);
    SwatchWidget *main = new SwatchWidget();
    main->setTitle("Main");
    main->setAccordionWidget(this);
    SwatchWidget *light = new SwatchWidget();
    light->setTitle("Light");
    light->setAccordionWidget(this);
    SwatchWidget *shadow = new SwatchWidget();
    shadow->setTitle("Shadow");
    shadow->setShowAlpha(true);
    shadow->setAccordionWidget(this);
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

    int index = createGroup(_accordion, "Launch Buttons", "Colors for the bottom buttons in the bottom screen.", true);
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

    int index = createGroup(_accordion, "Quit Button", "Colors for the quit button (when an app is running) in the bottom screen.", true);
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
    QFont font = QFont("Nimbus Sans", 11);
    QLabel *bg = new QLabel("Background");
    bg->setFont(font);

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

    QLabel *arrow = new QLabel("Back Button");
    arrow->setFont(font);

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


    int index = createGroup(_accordion, "Folder View", "Colors for the bottom screen when you open a folder.", true);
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
