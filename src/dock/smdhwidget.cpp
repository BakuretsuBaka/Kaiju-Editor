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

#include <QHBoxLayout>
#include <QGridLayout>
#include <QComboBox>
#include <QLineEdit>
#include <QTextEdit>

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
    _shorttitleLocale = 0;
    _longtitleLocale = 0;
    _publisherLocale = 0;
    _ratingsRegion = 0;

    addRequiredFields();
    addOptionalFields();
}

SMDHWidget::~SMDHWidget() {
    delete _shorttitle;
    delete _longtitle;
    delete _publisher;
    delete _agelimit;
    delete _active;
    delete _pending;
    delete _noage;
    delete _iconpicker;
    delete _regionfree;
    QItemSelectionModel *m = _region->selectionModel();
    _region->setSelectionModel(0);
    delete m;
    _region->setModel(0);
    delete _regionModel;
    delete _region;
    delete _matchmaker;
    delete _matchmakerbit;
    delete _flagslayout;
    _eulaversion->setValidator(0);
    delete _rxValidator;
    delete _eulaversion;
    delete _optimalbannerframe;
    delete _streetpass;
}

void SMDHWidget::loadFields() {
    QFileInfo fileInfo(SourceFile::smdhIconPath);
    if (!fileInfo.isDir() && fileInfo.exists()) {
        _iconpicker->setImage(SourceFile::smdhIconPath);
    } else {
        _iconpicker->reset();
    }
    _shorttitle->setText(SourceFile::shorttitle[_shorttitleLocale]);
    _longtitle->setText(SourceFile::longtitle[_longtitleLocale]);
    _publisher->setText(SourceFile::publisher[_publisherLocale]);

    disconnectRatings();
    QMap<QString, QVariant> rating = SourceFile::ratings[_ratingsRegion];
    _agelimit->setValue(rating["age"].toFloat() / 15.0);
    _active->setChecked(rating["active"].toBool());
    _pending->setChecked(rating["pending"].toBool());
    _noage->setChecked(rating["noage"].toBool());

    _regionfree->setChecked(SourceFile::isRegionFree);
    if (SourceFile::isRegionFree) {
        _region->setEnabled(false);
    } else {
        _region->setEnabled(true);
        _region->clearSelection();
        for(int i = 0; i < SourceFile::REGION.size(); i++) {
            if (SourceFile::regions.contains(SourceFile::REGION[i])) {
                _region->selectionModel()->select(_region->model()->index(i, 0), QItemSelectionModel::Select);
            }
        }
    }
    connectRatings();

    for (int i = 0; i < _flagslayout->count(); i++) {
        dynamic_cast<QCheckBox*>(_flagslayout->itemAt(i)->widget())->setChecked(SourceFile::flags.contains(SourceFile::FLAGS[i]));
    }

    _matchmaker->setText(SourceFile::matchmakerid);
    _matchmakerbit->setText(SourceFile::matchmakerbitid);

    _eulaversion->setText(SourceFile::eulaversion);
    _optimalbannerframe->setValue(SourceFile::optimalbannerframe);
    _streetpass->setText(SourceFile::streetpassid);
}

void SMDHWidget::resetFields() {
    _iconpicker->reset();
    _shorttitle->setText("");
    _longtitle->setText("");
    _publisher->setText("");
    disconnectRatings();
    _agelimit->setValue(0);
    _active->setChecked(false);
    _pending->setChecked(false);
    _noage->setChecked(false);
    connectRatings();
    _region->clearSelection();
    _region->setEnabled(true);
    _regionfree->setChecked(false);
    _matchmaker->setText("");
    _matchmakerbit->setText("");
    for (int i = 0; i < _flagslayout->count(); i++) {
        dynamic_cast<QCheckBox*>(_flagslayout->itemAt(i)->widget())->setChecked(false);
    }
    _eulaversion->setText("");
    _optimalbannerframe->setValue(0);
    _streetpass->setText("");
}

void SMDHWidget::shorttitleLocaleChanged(int index) {
    SourceFile::shorttitle[_shorttitleLocale] = _shorttitle->text();
    _shorttitle->setText(SourceFile::shorttitle[index]);
    _shorttitleLocale = index;
}

void SMDHWidget::shorttitleChanged(const QString &text) {
    SourceFile::shorttitle[_shorttitleLocale] = text;
    emit smdhRequiredFieldsChanged();
    SourceFile::recentlyModified = true;
}

void SMDHWidget::longtitleLocaleChanged(int index) {
    SourceFile::longtitle[_longtitleLocale] = _longtitle->text();
    SourceFile::longtitle[_longtitleLocale] = _longtitle->text();
    _longtitle->setText(SourceFile::longtitle[index]);
    _longtitleLocale = index;
}

void SMDHWidget::longtitleChanged(const QString &text) {
    SourceFile::longtitle[_longtitleLocale] = text;
    emit smdhRequiredFieldsChanged();
    SourceFile::recentlyModified = true;
}

void SMDHWidget::publisherLocaleChanged(int index) {
    SourceFile::publisher[_publisherLocale] = _publisher->text();
    SourceFile::publisher[_publisherLocale] = _publisher->text();
    _publisher->setText(SourceFile::publisher[index]);
    _publisherLocale = index;
}

void SMDHWidget::publisherChanged(const QString &text) {
    SourceFile::publisher[_publisherLocale] = text;
    emit smdhRequiredFieldsChanged();
    SourceFile::recentlyModified = true;
}

void SMDHWidget::iconChanged(bool) {
    SourceFile::smdhIconPath = _iconpicker->filepath();
    emit smdhRequiredFieldsChanged();
    SourceFile::recentlyModified = true;
}

void SMDHWidget::ratingsRegionChanged(int region) {
    SourceFile::ratings[_ratingsRegion]["age"] = _agelimit->value() * 15.0;
    SourceFile::ratings[_ratingsRegion]["active"] = _active->isChecked();
    SourceFile::ratings[_ratingsRegion]["pending"] = _pending->isChecked();
    SourceFile::ratings[_ratingsRegion]["noage"] = _noage->isChecked();
    disconnectRatings();
    _agelimit->setValue(SourceFile::ratings[region]["age"].toFloat() / 15.0);
    _active->setChecked(SourceFile::ratings[region]["active"].toBool());
    _pending->setChecked(SourceFile::ratings[region]["pending"].toBool());
    _noage->setChecked(SourceFile::ratings[region]["noage"].toBool());
    _ratingsRegion = region;
    connectRatings();
}

void SMDHWidget::onAgeLimitChanged(int value) {
    SourceFile::ratings[_ratingsRegion]["age"] = value;
    SourceFile::recentlyModified = true;
}

void SMDHWidget::onActiveChanged(int) {
    SourceFile::ratings[_ratingsRegion]["active"] = _active->isChecked();
    SourceFile::recentlyModified = true;
}

void SMDHWidget::onPendingChanged(int) {
    SourceFile::ratings[_ratingsRegion]["pending"] = _pending->isChecked();
    SourceFile::recentlyModified = true;
}

void SMDHWidget::onNoAgeChanged(int) {
    SourceFile::ratings[_ratingsRegion]["noage"] = _noage->isChecked();
    SourceFile::recentlyModified = true;
}

void SMDHWidget::regionFreeChanged(bool state) {
    _region->setEnabled(!state);
    SourceFile::isRegionFree = state;
    SourceFile::recentlyModified = true;
}

void SMDHWidget::regionChanged(const QModelIndex &) {
    SourceFile::regions = QList<QString>();
    QList<QModelIndex> selection = _region->selectionModel()->selectedIndexes();
    for (int i = 0; i < selection.size(); i++) {
        QModelIndex select = selection[i];
        SourceFile::regions << SourceFile::REGION[select.row()];
    }
    SourceFile::recentlyModified = true;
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
    SourceFile::recentlyModified = true;
}

void SMDHWidget::optimalBannerFrameChanged(double value) {
    SourceFile::optimalbannerframe = float(value);
    SourceFile::recentlyModified = true;
}

void SMDHWidget::matchMakerIdChanged(const QString &text) {
    SourceFile::matchmakerid = text;
    SourceFile::recentlyModified = true;
}

void SMDHWidget::matchMakerBitIdChanged(const QString &text) {
    SourceFile::matchmakerbitid = text;
    SourceFile::recentlyModified = true;
}

void SMDHWidget::eulaVersionChanged(const QString &text) {
    SourceFile::eulaversion = text;
    SourceFile::recentlyModified = true;
}

void SMDHWidget::streetpassChanged(const QString &text) {
    SourceFile::streetpassid = text;
    SourceFile::recentlyModified = true;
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

    QLabel *regionLabel = new QLabel("Region");
    regionLabel->setFont(font);
    _regionfree = new QCheckBox("Region Free");
    _region = new QListView();
    _regionModel = new QStringListModel(QStringList()
            << "Japan"
            << "North America"
            << "Europe"
            << "Australia"
            << "China"
            << "Korea"
            << "Taiwan");
    _region->setModel(_regionModel);

    _region->setSelectionMode(QAbstractItemView::ExtendedSelection);
    _region->setAlternatingRowColors(true);

    QLabel *matchmakerLabel = new QLabel("Match Maker ID");

    _matchmaker = new QLineEdit();

    QLabel *matchmakerbitLabel = new QLabel("Match Maker BIT ID");

    _matchmakerbit = new QLineEdit();

    QLabel *eulaversionLabel = new QLabel("EULA Version");
    _eulaversion = new QLineEdit();
    QRegExp regex("^(\\d+\\.)?(\\d+\\.)?(\\*|\\d+)$");
    _rxValidator = new QRegExpValidator(regex);
    _eulaversion->setValidator(_rxValidator);
    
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
    _optimalbannerframe = new QDoubleSpinBox();
    _optimalbannerframe->setMaximum(0xffffffff);

    QLabel *streetpassLabel = new QLabel("CEC (StreetPass) ID");
    _streetpass = new QLineEdit();

    optional->layout()->addWidget(ratingsLabel);
    optional->layout()->addWidget(ratingregion);
    optional->layout()->addWidget(_agelimit);
    dynamic_cast<QVBoxLayout*>(optional->layout())->addLayout(ratingslayout);
    optional->layout()->addWidget(regionLabel);
    optional->layout()->addWidget(_regionfree);
    optional->layout()->addWidget(_region);
    dynamic_cast<QVBoxLayout*>(optional->layout())->addSpacerItem(new QSpacerItem(0, 15));
    optional->layout()->addWidget(matchmakerLabel);
    optional->layout()->addWidget(_matchmaker);
    optional->layout()->addWidget(matchmakerbitLabel);
    optional->layout()->addWidget(_matchmakerbit);
    dynamic_cast<QVBoxLayout*>(optional->layout())->addSpacerItem(new QSpacerItem(0, 15));
    optional->layout()->addWidget(flagsLabel);
    dynamic_cast<QVBoxLayout*>(optional->layout())->addLayout(_flagslayout);
    optional->layout()->addWidget(eulaversionLabel);
    optional->layout()->addWidget(_eulaversion);
    dynamic_cast<QVBoxLayout*>(optional->layout())->addSpacerItem(new QSpacerItem(0, 15));
    optional->layout()->addWidget(bnrLabel);
    optional->layout()->addWidget(_optimalbannerframe);
    dynamic_cast<QVBoxLayout*>(optional->layout())->addSpacerItem(new QSpacerItem(0, 15));
    optional->layout()->addWidget(streetpassLabel);
    optional->layout()->addWidget(_streetpass);
    _accordion->getContentPane(index)->setMaximumHeight(optional->sizeHint().height());

    connect(ratingregion, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &SMDHWidget::ratingsRegionChanged);
    connectRatings();
    connect(_regionfree, &QCheckBox::stateChanged, this, &SMDHWidget::regionFreeChanged);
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
    connect(_optimalbannerframe, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &SMDHWidget::optimalBannerFrameChanged);
    connect(_matchmaker, &QLineEdit::textEdited, this, &SMDHWidget::matchMakerIdChanged);
    connect(_matchmakerbit, &QLineEdit::textEdited, this, &SMDHWidget::matchMakerBitIdChanged);
    connect(_eulaversion, &QLineEdit::textEdited, this, &SMDHWidget::eulaVersionChanged);
    connect(_streetpass, &QLineEdit::textEdited, this, &SMDHWidget::streetpassChanged);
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
