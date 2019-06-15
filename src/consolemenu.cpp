#include <QHBoxLayout>
#include <QPainter>

#include "consolemenu.h"
#include "sourcefile.h"
#include "preview/topview.h"
#include "preview/bottomview.h"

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
            saveSourceFile();
            break;
    }
}

void ConsoleMenu::saveSourceFile() {
    QString selectedFilter;
    _filedialog->exec();
    QString fileName = _filedialog->selectedFiles().first();
    if (!fileName.isEmpty()) {
        _sourcefile = new QSettings(fileName, QSettings::IniFormat);
        _sourcefile->clear();
        _sourcefile->setIniCodec("UTF-8");
        _sourcefile->beginGroup("info");
        // Save SMDH info
        bool foundShortTitle = false;
        bool foundLongTitle = false;
        bool foundPublisher = false;
        for (int i = 0; i < SourceFile::LANGUAGES.size(); i++) {
            if (!SourceFile::shorttitle[i].isEmpty()) {
                _sourcefile->setValue(SourceFile::LANGUAGES[i] + "shorttitle", SourceFile::shorttitle[i].trimmed());
                foundShortTitle = true;
            }
            if (!SourceFile::longtitle[i].isEmpty()) {
                _sourcefile->setValue(SourceFile::LANGUAGES[i] + "longtitle", SourceFile::longtitle[i].trimmed());
                foundLongTitle = true;
            }
            if (!SourceFile::publisher[i].isEmpty()) {
                _sourcefile->setValue(SourceFile::LANGUAGES[i] + "publisher", SourceFile::publisher[i].trimmed());
                foundPublisher = true;
            }
        }
        if (!SourceFile::smdhIconPath.isEmpty()) {
            _sourcefile->setValue("icon", SourceFile::smdhIconPath);
        }

        // Optional SMDH data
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

        // Save frame and texture data
        _sourcefile->beginGroup("frames");
        _sourcefile->setValue("top.type", SourceFile::TOPDRAW[SourceFile::topdraw]);
        _sourcefile->setValue("top.frame", SourceFile::TOPFRAME[SourceFile::topframe]);
        _sourcefile->setValue("bottom.type", SourceFile::BOTTOMDRAW[SourceFile::bottomdraw]);
        _sourcefile->setValue("bottom.frame", SourceFile::BOTTOMFRAME[SourceFile::bottomframe]);
        _sourcefile->endGroup();

        bool invalidTexture = false;
        int index = 0;
        TopView::DrawType topdrawtype =static_cast<TopView::DrawType>(SourceFile::topdraw);
        switch(topdrawtype) {
            case TopView::DrawType::COLOR:
            case TopView::DrawType::COLORTEXTURE:
                if (SourceFile::topcolors["color"].isValid()) {
                    _sourcefile->setValue("colors/topbgcolor", SourceFile::topcolors["color"].toString());
                }
                _sourcefile->setValue("colors/topbgcolor.gradient", QString::number(SourceFile::topcolors["gradientalpha"].toFloat() * 100));
                _sourcefile->setValue("colors/topbgcolor.opacity", QString::number(SourceFile::topcolors["alpha"].toFloat() * 100));
                _sourcefile->setValue("colors/topbgcolor.altopacity", QString::number(SourceFile::topcolors["alphaext"].toFloat() * 100));
                _sourcefile->setValue("colors/topbgcolor.gradientcolor", QString::number(SourceFile::topcolors["gradientbrightness"].toFloat() * 100));
                if (topdrawtype == TopView::DrawType::COLORTEXTURE) {
                    invalidTexture = SourceFile::toptexture[2].isEmpty();
                    _sourcefile->setValue("textures/top.image", SourceFile::toptexture[2]);
                    if (!SourceFile::topexttexture.isEmpty()) {
                        _sourcefile->setValue("textures/topext.image", SourceFile::topexttexture);
                    }
                }
                break;
            case TopView::DrawType::TEXTURE:
                index = std::min(SourceFile::topframe, 1);
                invalidTexture = SourceFile::toptexture[index].isEmpty();
                _sourcefile->setValue("textures/top.image", SourceFile::toptexture[index]);
                break;
            case TopView::DrawType::NONE:
            default:
                break;
        }

        BottomView::DrawType bottomdrawtype = static_cast<BottomView::DrawType>(SourceFile::bottomdraw);
        switch(bottomdrawtype) {
            case BottomView::DrawType::COLOR:
                if (SourceFile::bottomoutercolors["dark"].isValid()) {
                    _sourcefile->setValue("colors/bottombgoutercolor.dark", SourceFile::bottomoutercolors["dark"].name(QColor::HexRgb));
                }
                if (SourceFile::bottomoutercolors["main"].isValid()) {
                    _sourcefile->setValue("colors/bottombgoutercolor.main", SourceFile::bottomoutercolors["main"].name(QColor::HexRgb));
                }
                if (SourceFile::bottomoutercolors["light"].isValid()) {
                    _sourcefile->setValue("colors/bottombgoutercolor.light", SourceFile::bottomoutercolors["light"].name(QColor::HexRgb));
                }
                if (SourceFile::bottominnercolors["dark"].isValid()) {
                    _sourcefile->setValue("colors/bottombginnercolor.dark", SourceFile::bottominnercolors["dark"].name(QColor::HexRgb));
                }
                if (SourceFile::bottominnercolors["main"].isValid()) {
                    _sourcefile->setValue("colors/bottombginnercolor.main", SourceFile::bottominnercolors["main"].name(QColor::HexRgb));
                }
                if (SourceFile::bottominnercolors["light"].isValid()) {
                    _sourcefile->setValue("colors/bottombginnercolor.light", SourceFile::bottominnercolors["light"].name(QColor::HexRgb));
                }
                if (SourceFile::bottominnercolors["shadow"].isValid()) {
                    _sourcefile->setValue("colors/bottombginnercolor.shadow", SourceFile::bottominnercolors["shadow"].name(QColor::HexArgb));
                }
                break;
            case BottomView::DrawType::TEXTURE:
                index = std::min(SourceFile::bottomframe, 1);
                invalidTexture = SourceFile::bottomtexture[index].isEmpty();
                _sourcefile->setValue("textures/bottom.image", SourceFile::bottomtexture[index]);
                break;
        }

        _sourcefile->beginGroup("textures");
        if (!SourceFile::foldericons[0].isEmpty()) {
            _sourcefile->setValue("folderclose.image", SourceFile::foldericons[0]);
        }
        if (!SourceFile::foldericons[1].isEmpty()) {
            _sourcefile->setValue("folderopen.image", SourceFile::foldericons[1]);
        }

        if (!SourceFile::fileicons[0].isEmpty()) {
            _sourcefile->setValue("filelarge.image", SourceFile::fileicons[0]);
        }
        if (!SourceFile::fileicons[1].isEmpty()) {
            _sourcefile->setValue("filesmall.image", SourceFile::fileicons[1]);
        }
        _sourcefile->endGroup();

        _sourcefile->sync();
        // TODO - when doing the actual export, check that all required fields are filled.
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
