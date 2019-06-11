#include <QHBoxLayout>

#include "consolemenu.h"

ConsoleMenu::ConsoleMenu(QWidget *parent) : QWidget(parent) {
    QHBoxLayout *layout = new QHBoxLayout();
    layout->setContentsMargins(0, 0, 0, 0);

    setFixedSize(371, 20);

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

    delete _sourcefile;
    delete _filedialog;
}

void ConsoleMenu::onMiddleButtonClicked() {
    switch(_state) {
        case State::SOURCE:
            _leftButton->setIcon(QIcon(":/resources/skins/3ds/button-save.png"));
            _rightButton->setIcon(QIcon(":/resources/skins/3ds/button-saveas.png"));
            break;
        case State::SOURCEMORE:
            _leftButton->setIcon(QIcon(":/resources/skins/3ds/button-load.png"));
            _middleButton->setIcon(QIcon(":/resources/skins/3ds/button-deploy.png"));
            _rightButton->setIcon(QIcon(":/resources/skins/3ds/button-save.png"));
            break;
        case State::DEPLOY:
        default:
            _leftButton->setIcon(QIcon(":/resources/skins/3ds/button-new.png"));
            _middleButton->setIcon(QIcon(":/resources/skins/3ds/button-source.png"));
            _rightButton->setIcon(QIcon(":/resources/skins/3ds/button-load.png"));
            break;
    }

    _state = static_cast<State>((static_cast<int>(_state) + 1) % (static_cast<int>(State::DEPLOY) + 1));
}

void ConsoleMenu::onRightButtonClicked() {
    switch(_state) {
        case State::SOURCEMORE:
            const QFileDialog::Options options = QFlag(QFileDialog::DontUseNativeDialog);
            QString selectedFilter;
            _filedialog->exec();
            QString fileName = _filedialog->selectedFiles().first();
            if (!fileName.isEmpty()) {
                _sourcefile = new QSettings(fileName, QSettings::IniFormat);
                _sourcefile->beginGroup("info");
                _sourcefile->setValue("shorttitle", "short title");
                _sourcefile->endGroup();
                _sourcefile->sync();
            }
            break;
    }
}
