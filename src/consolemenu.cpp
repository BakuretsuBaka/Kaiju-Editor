#include <QHBoxLayout>
#include <QPainter>

#include "consolemenu.h"
#include "sourcefile.h"

ConsoleMenu::ConsoleMenu(QWidget *parent) : QWidget(parent) {
    QHBoxLayout *layout = new QHBoxLayout();
    layout->setContentsMargins(0, 0, 0, 0);

    setFixedSize(371, 20);

    _sourcefile = nullptr;
    _state = State::SOURCE;

    _filedialog = new QFileDialog();
    _filedialog->setDefaultSuffix("rc");
    _filedialog->setAcceptMode(QFileDialog::AcceptSave);
    _filedialog->setNameFilters(QStringList() << tr("Source Files (*.rc)"));
    _filedialog->setWindowTitle(tr("Save Source File..."));

    _leftButton = new QPushButton();
    _leftButton->setFlat(true);
    _leftButton->setIconSize(QSize(371 / 3, 20));
    _leftButton->setIcon(QIcon(":/resources/skins/3ds/button-new.png"));
    _leftButton->setCursor(Qt::PointingHandCursor);

    _middleButton = new QPushButton();
    _middleButton->setFlat(true);
    _middleButton->setIconSize(QSize(371 / 3, 20));
    _middleButton->setIcon(QIcon(":/resources/skins/3ds/button-source.png"));
    _middleButton->setCursor(Qt::PointingHandCursor);

    _rightButton = new QPushButton();
    _rightButton->setFlat(true);
    _rightButton->setIconSize(QSize(371 / 3, 20));
    _rightButton->setIcon(QIcon(":/resources/skins/3ds/button-load.png"));
    _rightButton->setCursor(Qt::PointingHandCursor);

    layout->addWidget(_leftButton, 1, Qt::AlignCenter);
    layout->addWidget(_middleButton, 1, Qt::AlignCenter);
    layout->addWidget(_rightButton, 1, Qt::AlignCenter);

    setLayout(layout);

    connect(_middleButton, &QAbstractButton::clicked, this, &ConsoleMenu::onMiddleButtonClicked);
    connect(_rightButton, &QAbstractButton::clicked, this, &ConsoleMenu::onRightButtonClicked);
}

ConsoleMenu::~ConsoleMenu() {
    delete _leftButton;
    delete _middleButton;
    delete _rightButton;

    if (_sourcefile != nullptr) {
        delete _sourcefile;
    }
    delete _filedialog;
}

void ConsoleMenu::onMiddleButtonClicked() {
    switch(_state) {
        case State::SOURCE:
            _leftButton->setIcon(QIcon(":/resources/skins/3ds/button-save.png"));
            _leftButton->setEnabled(true);
            _rightButton->setIcon(QIcon(":/resources/skins/3ds/button-saveas.png"));
            break;
        case State::SOURCEMORE:
            _leftButton->setIcon(QIcon(disabledTexture(":/resources/skins/3ds/button-load.png")));
            _leftButton->setEnabled(false);
            _middleButton->setIcon(QIcon(":/resources/skins/3ds/button-deploy.png"));
            _rightButton->setIcon(QIcon(":/resources/skins/3ds/button-save.png"));
            break;
        case State::DEPLOY:
        default:
            _leftButton->setIcon(QIcon(":/resources/skins/3ds/button-new.png"));
            _leftButton->setEnabled(true);
            _middleButton->setIcon(QIcon(":/resources/skins/3ds/button-source.png"));
            _rightButton->setIcon(QIcon(":/resources/skins/3ds/button-load.png"));
            break;
    }

    _state = static_cast<State>((static_cast<int>(_state) + 1) % (static_cast<int>(State::DEPLOY) + 1));
}

void ConsoleMenu::onRightButtonClicked() {
    switch(_state) {
        case State::SOURCEMORE:
            QString selectedFilter;
            _filedialog->exec();
            QString fileName = _filedialog->selectedFiles().first();
            if (!fileName.isEmpty()) {
                _sourcefile = new QSettings(fileName, QSettings::IniFormat);
                _sourcefile->beginGroup("info");
                bool foundShortTitle = false;
                bool foundLongTitle = false;
                bool foundPublisher = false;
                for (int i = 0; i < SourceFile::LANGUAGES.size(); i++) {
                    if (!SourceFile::shorttitle[i].isEmpty()) {
                        _sourcefile->setValue(SourceFile::LANGUAGES[i] + "shorttitle", SourceFile::shorttitle[i]);
                        foundShortTitle = true;
                    }
                    if (!SourceFile::longtitle[i].isEmpty()) {
                        _sourcefile->setValue(SourceFile::LANGUAGES[i] + "longtitle", SourceFile::longtitle[i]);
                        foundLongTitle = true;
                    }
                    if (!SourceFile::publisher[i].isEmpty()) {
                        _sourcefile->setValue(SourceFile::LANGUAGES[i] + "publisher", SourceFile::publisher[i]);
                        foundPublisher = true;
                    }
                }
                if (!SourceFile::smdhIconPath.isEmpty()) {
                    _sourcefile->setValue("icon", SourceFile::smdhIconPath);
                }
                for (int i = 0; i < SourceFile::ratings->size(); i++) {
                    QMap<QString, QVariant> rating = SourceFile::ratings[i];
                    if (!rating.isEmpty()) {
                        int value = rating["age"].toInt()
                            + (rating["noage"].toBool() ? 0x20 : 0)
                            + (rating["pending"].toBool() ? 0x40 : 0)
                            + (rating["active"].toBool() ? 0x80 : 0);
                        if (value > 0) {
                            _sourcefile->setValue(SourceFile::RATINGS[i], value);
                        }
                    }
                }

                QString regions = "";
                if (SourceFile::isRegionFree) {
                    regions = "regionfree";
                } else {
                    regions = SourceFile::regions.join(",");
                }
                if (!regions.isEmpty()) {
                    _sourcefile->setValue("regions", regions);
                }
                if (!SourceFile::flags.isEmpty()) {
                    _sourcefile->setValue("flags", SourceFile::flags.join(","));
                }
                if (SourceFile::optimalbannerframe > 0.0) {
                    _sourcefile->setValue("optimalbannerframe", QString::number(SourceFile::optimalbannerframe));
                }
                if (!SourceFile::matchmakerid.isEmpty()) {
                    _sourcefile->setValue("matchmakerid", SourceFile::matchmakerid);
                }
                if (!SourceFile::matchmakerbitid.isEmpty()) {
                    _sourcefile->setValue("matchmakerbitid", SourceFile::matchmakerbitid);
                }
                if (!SourceFile::eulaversion.isEmpty()) {
                    _sourcefile->setValue("eulaversion", SourceFile::eulaversion);
                }
                if (!SourceFile::streetpassid.isEmpty()) {
                    _sourcefile->setValue("streetpassid", SourceFile::streetpassid);
                }
                _sourcefile->endGroup();
                _sourcefile->sync();
                // TODO - when doing the actual export, check that all required fields are filled.
            }
            break;
    }
}

QPixmap ConsoleMenu::disabledTexture(QString path) {
    QPixmap pixmap = QPixmap(path);
    QPixmap result = QPixmap(pixmap.width(), pixmap.height());
    result.fill(Qt::transparent);
    QPainter painter;

    painter.begin(&result);
    painter.setOpacity(0.5);
    painter.drawPixmap(0, 0, pixmap);
    painter.end();

    return result;
}
