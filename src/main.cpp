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

#include <QApplication>
#include <QTranslator>
#include <QLibraryInfo>
#include <QTimer>
#include <QSettings>
#include <algorithm>
#include <QFile>
#include <QFileInfo>

#include "kamewidget.h"
#include "appearance.h"

// Dropdown lists are only as wide as their box, which cuts off long entries next to the
// check mark. Widen each list to fit as it opens.
class PopupFitter : public QObject {
    protected:
        bool eventFilter(QObject *object, QEvent *event) override {
            if (event->type() == QEvent::Show && object->inherits("QComboBoxPrivateContainer")) {
                QWidget *popup = static_cast<QWidget*>(object);
                if (QComboBox *box = qobject_cast<QComboBox*>(popup->parentWidget())) {
                    int widest = 0;
                    for (int i = 0; i < box->count(); i++) {
                        int icon = box->itemIcon(i).isNull() ? 0 : box->iconSize().width() + 4;
                        widest = qMax(widest, box->view()->fontMetrics().horizontalAdvance(box->itemText(i)) + icon);
                    }
                    // Room for the check mark, margins and a scroll bar.
                    int width = widest + 64;
                    if (width > popup->width()) {
                        QRect area = popup->geometry();
                        area.setWidth(width);
                        if (QScreen *screen = box->screen()) {
                            area.moveLeft(qMax(screen->availableGeometry().left(), qMin(area.left(), screen->availableGeometry().right() - width)));
                        }
                        popup->setGeometry(area);
                    }
                }
            }
            return QObject::eventFilter(object, event);
        }
};

int main(int argc, char *argv[]) {
#ifdef Q_OS_LINUX
    // OpenGL fails to start under Wayland on some systems, so X11 is tried first where it exists.
    if (!qEnvironmentVariableIsSet("QT_QPA_PLATFORM") && qEnvironmentVariableIsSet("WAYLAND_DISPLAY")
            && qEnvironmentVariableIsSet("DISPLAY")) {
        qputenv("QT_QPA_PLATFORM", "xcb;wayland");
    }
#endif
    // Unfortunately, it appears Mesa or Intel integrated graphics or some combination of the two haven't been playing nicely with OpenGL multisampling since Qt 5.12, so we make it possible to disable msaa by running it with an extra argument.
    bool msaa = true;
    for (int i = 0; i < argc; i++) {
        if (QString(argv[i]) == "--no-msaa") {
            msaa = false;
        }
    }
    QSurfaceFormat fmt;
    fmt.setDepthBufferSize(24);

    fmt.setSwapInterval(1);
    if (msaa) {
        fmt.setSamples(8);
    }
    fmt.setVersion(3, 3);
    fmt.setProfile(QSurfaceFormat::CoreProfile);
    fmt.setAlphaBufferSize(8);
    QSurfaceFormat::setDefaultFormat(fmt);


    // The interface size chosen in the settings (or offered when the preview does not fit the
    // screen) has to be known before Qt starts.
    {
        QSettings early("kaiju-editor", "kaiju-editor");
        const int scale = std::clamp(early.value("interface/scale", 100).toInt(), 50, 200);
        if (scale != 100 && !qEnvironmentVariableIsSet("QT_SCALE_FACTOR")) {
            qputenv("QT_SCALE_FACTOR", QByteArray::number(scale / 100.0));
        }
    }

    // The console skins and screens are drawn pixel for pixel. A fractional display scale (125 %
    // or 150 % on many Windows laptops) would stretch them and blur them, and make the console too
    // tall for the screen, so it is rounded down to a whole number: 1x at 125 to 175 %, 2x at
    // 200 %. Macs use 2x anyway. QT_SCALE_FACTOR_ROUNDING_POLICY still overrides this.
    QGuiApplication::setHighDpiScaleFactorRoundingPolicy(Qt::HighDpiScaleFactorRoundingPolicy::RoundPreferFloor);
    QApplication a(argc, argv);
    QCoreApplication::setApplicationName("kaiju-editor");
    QCoreApplication::setOrganizationName("kaiju-editor");

    QString locale = QLocale::system().name();
    QSettings settings;
    if (!settings.contains("skin")) {
        settings.setValue("skin", "new3dsxl");
    }
    if (settings.contains("locale")) {
        locale = settings.value("locale").toString();
    }

    QTranslator translator;
    translator.load("kameeditor_" + locale, ":/translations/");
    a.installTranslator(&translator);

    QTranslator baseTranslator;
    baseTranslator.load("qtbase_" + locale, ":/translations/");
    a.installTranslator(&baseTranslator);

    qputenv("PATH", qgetenv("PATH") + ":" + QCoreApplication::applicationDirPath().toLocal8Bit());

#ifndef Q_OS_MACOS
    // On macOS the Dock uses the bundle icon, which has the margin the system expects.
    QIcon appIcon;
    appIcon.addFile(":/resources/icons/icon-64x64.png");
    appIcon.addFile(":/resources/icons/icon-256x256.png");
    a.setWindowIcon(appIcon);
#endif

    QFont font = QFont("Nimbus Sans");
    font.setPixelSize(13);
    a.setFont(font);

    Appearance::apply();
    PopupFitter popups;
    a.installEventFilter(&popups);

    KameWidget k(NULL);
    k.show();

    // Files passed on the command line (and --screenshot <png> for automated checks).
    QStringList arguments = a.arguments().mid(1);
    int shot = arguments.indexOf("--screenshot");
    if (shot >= 0 && shot + 1 < arguments.size()) {
        QString target = arguments.takeAt(shot + 1);
        arguments.removeAt(shot);
        int page = arguments.indexOf("--page");
        if (page >= 0 && page + 1 < arguments.size()) {
            k.showPage(arguments.takeAt(page + 1).toInt());
            arguments.removeAt(page);
        }
        QTimer::singleShot(3500, &k, [&k, target]() {
            k.grab().save(target);
            QCoreApplication::exit(0);
        });
    }
    if (shot < 0) {
        QTimer::singleShot(2000, &k, [&k]() { k.offerSmallerInterface(); });
    }
    if (shot < 0 && settings.value("update/check", true).toBool()) {
        QTimer::singleShot(4000, &k, [&k]() { k.checkForUpdates(true); });
    }
    for (const QString &argument : arguments) {
        if (!argument.startsWith("-") && QFile::exists(argument)) {
            QString path = QFileInfo(argument).absoluteFilePath();
            QTimer::singleShot(500, &k, [&k, path]() { k.openAny(path); });
            break;
        }
    }

    QObject::connect(&a, &QGuiApplication::applicationStateChanged, &k, &KameWidget::handleFocus);

    return k.isValid ? a.exec() : 1;
}
