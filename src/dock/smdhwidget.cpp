#include <QHBoxLayout>
#include <QGridLayout>
#include <QComboBox>
#include <QLineEdit>
#include <QTextEdit>
#include <QStringListModel>
#include <QDoubleSpinBox>

#include "smdhwidget.h"
#include "../sourcefile.h"

const QStringList SMDHWidget::LANGUAGES = QList<QString>() << "Default"
        << "Japanese"
        << "English"
        << "French"
        << "German"
        << "Italian"
        << "Spanish"
        << "Simplified Chinese"
        << "Korean"
        << "Dutch"
        << "Portuguese"
        << "Russian"
        << "Traditional Chinese";

const QStringList SMDHWidget::RATINGS = QList<QString>() << "CERO (Japan)"
        << "ESRB (USA)"
        << "USK (Germany)"
        << "PEGI GEN (Europe)"
        << "PEGI PRT (Portugal)"
        << "PEGI BBFC (UK)"
        << "COB (Australia)"
        << "GRB (South Korea)"
        << "CGSRR (Taiwan)";

SMDHWidget::SMDHWidget(QWidget * parent) : AccordionWidget(parent) {
    for (int i = 0; i < RATINGS.size(); i++) {
        QMap<QString, QVariant> rating;
        rating["age"] = 0;
        rating["active"] = false;
        rating["pending"] = false;
        rating["noage"] = false;
        SourceFile::ratings[i] = rating;
    }

    _shorttitleLocale = 0;
    _longtitleLocale = 0;
    _publisherLocale = 0;
    _ratingsRegion = 0;

    addRequiredFields();
    addOptionalFields();
}

SMDHWidget::~SMDHWidget() {
    delete _agelimit;
    delete _active;
    delete _pending;
    delete _noage;
    delete _iconpicker;
    delete _region;
    delete _flagslayout;
}

void SMDHWidget::shorttitleLocaleChanged(int index) {
    SourceFile::shorttitle[_shorttitleLocale] = _shorttitle->text();
    _shorttitle->setText(SourceFile::shorttitle[index]);
    _shorttitleLocale = index;
}

void SMDHWidget::shorttitleChanged(const QString &text) {
    SourceFile::shorttitle[_shorttitleLocale] = text;
}

void SMDHWidget::longtitleLocaleChanged(int index) {
    SourceFile::longtitle[_longtitleLocale] = _longtitle->text();
    SourceFile::longtitle[_longtitleLocale] = _longtitle->text();
    _longtitle->setText(SourceFile::longtitle[index]);
    _longtitleLocale = index;
}

void SMDHWidget::longtitleChanged(const QString &text) {
    SourceFile::longtitle[_longtitleLocale] = text;
}

void SMDHWidget::publisherLocaleChanged(int index) {
    SourceFile::publisher[_publisherLocale] = _publisher->text();
    SourceFile::publisher[_publisherLocale] = _publisher->text();
    _publisher->setText(SourceFile::publisher[index]);
    _publisherLocale = index;
}

void SMDHWidget::publisherChanged(const QString &text) {
    SourceFile::publisher[_publisherLocale] = text;
}

void SMDHWidget::iconChanged(bool) {
    SourceFile::smdhIconPath = _iconpicker->filepath();
}

void SMDHWidget::ratingsRegionChanged(int region) {
    SourceFile::ratings[_ratingsRegion]["age"] = _agelimit->value();
    SourceFile::ratings[_ratingsRegion]["active"] = _active->isChecked();
    SourceFile::ratings[_ratingsRegion]["pending"] = _pending->isChecked();
    SourceFile::ratings[_ratingsRegion]["noage"] = _noage->isChecked();
    disconnectRatings();
    _agelimit->setValue(SourceFile::ratings[region]["age"].toFloat());
    _active->setChecked(SourceFile::ratings[region]["active"].toBool());
    _pending->setChecked(SourceFile::ratings[region]["pending"].toBool());
    _noage->setChecked(SourceFile::ratings[region]["noage"].toBool());
    _ratingsRegion = region;
    connectRatings();
}

void SMDHWidget::onAgeLimitChanged(int value) {
    SourceFile::ratings[_ratingsRegion]["age"] = value;
}

void SMDHWidget::onActiveChanged(int) {
    SourceFile::ratings[_ratingsRegion]["active"] = _active->isChecked();
}

void SMDHWidget::onPendingChanged(int) {
    SourceFile::ratings[_ratingsRegion]["pending"] = _pending->isChecked();
}

void SMDHWidget::onNoAgeChanged(int) {
    SourceFile::ratings[_ratingsRegion]["noage"] = _noage->isChecked();
}

void SMDHWidget::regionFreeChanged(bool state) {
    _region->setEnabled(!state);
    SourceFile::isRegionFree = state;
}

void SMDHWidget::regionChanged(const QModelIndex &) {
    SourceFile::regions = QList<QString>();
    QList<QModelIndex> selection = _region->selectionModel()->selectedIndexes();
    for (int i = 0; i < selection.size(); i++) {
        QModelIndex select = selection[i];
        SourceFile::regions << SourceFile::REGION[select.row()];
    }
}

void SMDHWidget::flagsChanged(bool state) {
    QCheckBox *checkbox = dynamic_cast<QCheckBox*>(QObject::sender());
    int index = _flagslayout->indexOf(checkbox);
    if (state) {
        SourceFile::flags.append(SourceFile::FLAGS[index]);
    } else {
        int sourceindex = SourceFile::flags.indexOf(SourceFile::FLAGS[index]);
        SourceFile::flags.removeAt(sourceindex);
    }
}

void SMDHWidget::optimalBannerFrameChanged(double value) {
    SourceFile::optimalbannerframe = float(value);
}

void SMDHWidget::matchMakerIdChanged(const QString &text) {
    SourceFile::matchmakerid = text;
}

void SMDHWidget::matchMakerBitIdChanged(const QString &text) {
    SourceFile::matchmakerbitid = text;
}

void SMDHWidget::eulaVersionChanged(const QString &text) {
    SourceFile::eulaversion = text;
}

void SMDHWidget::streetpassChanged(const QString &text) {
    SourceFile::streetpassid = text;
}

QVBoxLayout *SMDHWidget::createTextField(QString title, bool isMultiline) {
    QVBoxLayout *layout = new QVBoxLayout();
    layout->setContentsMargins(0, 0, 0, 0);

    QLabel *titleLabel = new QLabel(title);

    QHBoxLayout *hlayout = new QHBoxLayout();
    hlayout->setContentsMargins(0, 0, 0, 0);

    QComboBox *locale = new QComboBox();
    locale->addItems(LANGUAGES);

    if (isMultiline) {
        QTextEdit *textarea = new QTextEdit();
        textarea->setAcceptRichText(false);
        hlayout->addWidget(textarea, 1);
    } else {
        QLineEdit *inputfield = new QLineEdit();
        hlayout->addWidget(inputfield, 1);
    }

    hlayout->addWidget(locale, 0, Qt::AlignTop);

    layout->addWidget(titleLabel);
    layout->addLayout(hlayout);

    return layout;
}

void SMDHWidget::addRequiredFields() {
    _iconpicker = new ImagePicker();
    _iconpicker->setAccordionWidget(this);
    _iconpicker->setTitle("Icon");
    _iconpicker->setTooltip("Icon used for the entry displayed in Anemone 3DS.");
    _iconpicker->setDimensions(QSize(48, 48));

    QVBoxLayout *titlefield = createTextField("Short Title");
    _shorttitle = dynamic_cast<QLineEdit*>(dynamic_cast<QHBoxLayout*>(titlefield->itemAt(1))->itemAt(0)->widget());
    QVBoxLayout *descriptionfield = createTextField("Long Title");
    _longtitle = dynamic_cast<QLineEdit*>(dynamic_cast<QHBoxLayout*>(descriptionfield->itemAt(1))->itemAt(0)->widget());
    QVBoxLayout *publisherfield = createTextField("Publisher");
    _publisher = dynamic_cast<QLineEdit*>(dynamic_cast<QHBoxLayout*>(publisherfield->itemAt(1))->itemAt(0)->widget());
    
    int index = createGroup(_accordion, "Required Fields", "Required information metadata.", false);

    QFrame *required = getContent(_accordion, index);
    required->layout()->addWidget(_iconpicker);
    dynamic_cast<QVBoxLayout*>(required->layout())->addLayout(titlefield);
    dynamic_cast<QVBoxLayout*>(required->layout())->addLayout(descriptionfield);
    dynamic_cast<QVBoxLayout*>(required->layout())->addLayout(publisherfield);
    _accordion->getContentPane(index)->setMaximumHeight(required->sizeHint().height());

    connect(_iconpicker, &ImagePicker::stateChanged, this, &SMDHWidget::iconChanged);
    connect(dynamic_cast<QComboBox*>(dynamic_cast<QHBoxLayout*>(titlefield->itemAt(1))->itemAt(1)->widget()), QOverload<int>::of(&QComboBox::currentIndexChanged), this, &SMDHWidget::shorttitleLocaleChanged);
    connect(dynamic_cast<QLineEdit*>(dynamic_cast<QHBoxLayout*>(titlefield->itemAt(1))->itemAt(0)->widget()), &QLineEdit::textEdited, this, &SMDHWidget::shorttitleChanged);
    connect(dynamic_cast<QComboBox*>(dynamic_cast<QHBoxLayout*>(descriptionfield->itemAt(1))->itemAt(1)->widget()), QOverload<int>::of(&QComboBox::currentIndexChanged), this, &SMDHWidget::longtitleLocaleChanged);
    connect(dynamic_cast<QLineEdit*>(dynamic_cast<QHBoxLayout*>(descriptionfield->itemAt(1))->itemAt(0)->widget()), &QLineEdit::textEdited, this, &SMDHWidget::longtitleChanged);
    connect(dynamic_cast<QComboBox*>(dynamic_cast<QHBoxLayout*>(publisherfield->itemAt(1))->itemAt(1)->widget()), QOverload<int>::of(&QComboBox::currentIndexChanged), this, &SMDHWidget::publisherLocaleChanged);
    connect(dynamic_cast<QLineEdit*>(dynamic_cast<QHBoxLayout*>(publisherfield->itemAt(1))->itemAt(0)->widget()), &QLineEdit::textEdited, this, &SMDHWidget::publisherChanged);
}

void SMDHWidget::addOptionalFields() {
    int index = createGroup(_accordion, "Optional Fields", "Optional information metadata.", false);

    QFont font = QFont("Nimbus Sans", 11);
    QFrame *optional = getContent(_accordion, index);

    QLabel *ratingsLabel = new QLabel("Ratings");
    ratingsLabel->setFont(font);

    QComboBox *ratingregion = new QComboBox();
    ratingregion->addItems(RATINGS);
    
    _agelimit = new KameSlider();
    _agelimit->setTitle("Age Limit");
    _agelimit->setUnits("years");
    _agelimit->setRange(0, 15);
    _agelimit->setStep(1);

    QGridLayout *ratingslayout = new QGridLayout();

    _active = new QCheckBox("Active");
    _pending = new QCheckBox("Rating Pending");
    _noage = new QCheckBox("No Age Restriction");

    ratingslayout->setContentsMargins(0, 0, 0, 10);
    ratingslayout->addWidget(_active, 0, 0);
    ratingslayout->addWidget(_pending, 0, 1);
    ratingslayout->addWidget(_noage, 0, 2);

    QLabel *matchmakerLabel = new QLabel("Match Maker ID");

    QLineEdit *matchmaker = new QLineEdit();

    QLabel *matchmakerbitLabel = new QLabel("Match Maker BIT ID");

    QLineEdit *matchmakerbit = new QLineEdit();

    QLabel *regionLabel = new QLabel("Region");
    regionLabel->setFont(font);
    QCheckBox *regionfree = new QCheckBox("Region Free");
    _region = new QListView();
    _region->setModel(new QStringListModel(QStringList()
            << "Japan"
            << "North America"
            << "Europe"
            << "Australia"
            << "China"
            << "Korea"
            << "Taiwan"));

    _region->setSelectionMode(QAbstractItemView::ExtendedSelection);
    _region->setAlternatingRowColors(true);

    QLabel *eulaversionLabel = new QLabel("EULA Version");
    QLineEdit *eulaversion = new QLineEdit();
    QRegExp regex("^(\\d+\\.)?(\\d+\\.)?(\\*|\\d+)$");
    eulaversion->setValidator(new QRegExpValidator(regex));
    
    _flagslayout = new QGridLayout();
    _flagslayout->setContentsMargins(0, 0, 0, 0);

    QLabel *flagsLabel = new QLabel("Flags");
    flagsLabel->setFont(font);
    QCheckBox *visible = new QCheckBox("Visible");
    QCheckBox *autoboot = new QCheckBox("Autoboot");
    QCheckBox *allow3d = new QCheckBox("Allow 3D");
    QCheckBox *requireeula = new QCheckBox("Require EULA");
    QCheckBox *autosave = new QCheckBox("Autosave");
    QCheckBox *extendedbanner = new QCheckBox("Extended Banner");
    QCheckBox *ratingrequired = new QCheckBox("Rating Required");
    QCheckBox *savedata = new QCheckBox("Save Data");
    QCheckBox *recordusage = new QCheckBox("Record Usage");
    QCheckBox *nosavebackups = new QCheckBox("No Save Backups");
    QCheckBox *new3ds = new QCheckBox("New 3DS");

    _flagslayout->setContentsMargins(0, 0, 0, 10);
    _flagslayout->addWidget(visible);
    _flagslayout->addWidget(autoboot, 0, 1);
    _flagslayout->addWidget(allow3d, 1, 0);
    _flagslayout->addWidget(requireeula, 1, 1);
    _flagslayout->addWidget(autosave, 2, 0);
    _flagslayout->addWidget(extendedbanner, 2, 1);
    _flagslayout->addWidget(ratingrequired, 3, 0);
    _flagslayout->addWidget(savedata, 3, 1);
    _flagslayout->addWidget(recordusage, 4, 0);
    _flagslayout->addWidget(nosavebackups, 4, 1);
    _flagslayout->addWidget(new3ds, 5, 0);

    QLabel *bnrLabel = new QLabel("Optimal Animation Default Frame (for BNR)");
    bnrLabel->setFont(font);
    QDoubleSpinBox *bnr = new QDoubleSpinBox();
    bnr->setMaximum(0xffffffff);

    QLabel *streetpassLabel = new QLabel("CEC (StreetPass) ID");
    QLineEdit *streetpass = new QLineEdit();

    optional->layout()->addWidget(ratingsLabel);
    optional->layout()->addWidget(ratingregion);
    optional->layout()->addWidget(_agelimit);
    dynamic_cast<QVBoxLayout*>(optional->layout())->addLayout(ratingslayout);
    optional->layout()->addWidget(regionLabel);
    optional->layout()->addWidget(regionfree);
    optional->layout()->addWidget(_region);
    dynamic_cast<QVBoxLayout*>(optional->layout())->addSpacerItem(new QSpacerItem(0, 15));
    optional->layout()->addWidget(matchmakerLabel);
    optional->layout()->addWidget(matchmaker);
    optional->layout()->addWidget(matchmakerbitLabel);
    optional->layout()->addWidget(matchmakerbit);
    dynamic_cast<QVBoxLayout*>(optional->layout())->addSpacerItem(new QSpacerItem(0, 15));
    optional->layout()->addWidget(flagsLabel);
    dynamic_cast<QVBoxLayout*>(optional->layout())->addLayout(_flagslayout);
    optional->layout()->addWidget(eulaversion);
    optional->layout()->addWidget(eulaversionLabel);
    optional->layout()->addWidget(eulaversion);
    dynamic_cast<QVBoxLayout*>(optional->layout())->addSpacerItem(new QSpacerItem(0, 15));
    optional->layout()->addWidget(bnrLabel);
    optional->layout()->addWidget(bnr);
    dynamic_cast<QVBoxLayout*>(optional->layout())->addSpacerItem(new QSpacerItem(0, 15));
    optional->layout()->addWidget(streetpassLabel);
    optional->layout()->addWidget(streetpass);
    _accordion->getContentPane(index)->setMaximumHeight(optional->sizeHint().height());

    connect(ratingregion, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &SMDHWidget::ratingsRegionChanged);
    connectRatings();
    connect(regionfree, &QCheckBox::stateChanged, this, &SMDHWidget::regionFreeChanged);
    connect(_region, &QAbstractItemView::clicked, this, &SMDHWidget::regionChanged);
    connect(visible, &QCheckBox::stateChanged, this, &SMDHWidget::flagsChanged);
    connect(allow3d, &QCheckBox::stateChanged, this, &SMDHWidget::flagsChanged);
    connect(requireeula, &QCheckBox::stateChanged, this, &SMDHWidget::flagsChanged);
    connect(autosave, &QCheckBox::stateChanged, this, &SMDHWidget::flagsChanged);
    connect(extendedbanner, &QCheckBox::stateChanged, this, &SMDHWidget::flagsChanged);
    connect(ratingrequired, &QCheckBox::stateChanged, this, &SMDHWidget::flagsChanged);
    connect(savedata, &QCheckBox::stateChanged, this, &SMDHWidget::flagsChanged);
    connect(recordusage, &QCheckBox::stateChanged, this, &SMDHWidget::flagsChanged);
    connect(nosavebackups, &QCheckBox::stateChanged, this, &SMDHWidget::flagsChanged);
    connect(new3ds, &QCheckBox::stateChanged, this, &SMDHWidget::flagsChanged);
    connect(bnr, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &SMDHWidget::optimalBannerFrameChanged);
    connect(matchmaker, &QLineEdit::textEdited, this, &SMDHWidget::matchMakerIdChanged);
    connect(matchmakerbit, &QLineEdit::textEdited, this, &SMDHWidget::matchMakerBitIdChanged);
    connect(eulaversion, &QLineEdit::textEdited, this, &SMDHWidget::eulaVersionChanged);
    connect(streetpass, &QLineEdit::textEdited, this, &SMDHWidget::streetpassChanged);
}

void SMDHWidget::connectRatings() {
    connect(_agelimit, &KameSlider::valueChanged, this, &SMDHWidget::onAgeLimitChanged);
    connect(_active, &QCheckBox::stateChanged, this, &SMDHWidget::onActiveChanged);
    connect(_pending, &QCheckBox::stateChanged, this, &SMDHWidget::onPendingChanged);
    connect(_noage, &QCheckBox::stateChanged, this, &SMDHWidget::onNoAgeChanged);
}

void SMDHWidget::disconnectRatings() {
    disconnect(_agelimit, &KameSlider::valueChanged, this, &SMDHWidget::onAgeLimitChanged);
    disconnect(_active, &QCheckBox::stateChanged, this, &SMDHWidget::onActiveChanged);
    disconnect(_pending, &QCheckBox::stateChanged, this, &SMDHWidget::onPendingChanged);
    disconnect(_noage, &QCheckBox::stateChanged, this, &SMDHWidget::onNoAgeChanged);
}
