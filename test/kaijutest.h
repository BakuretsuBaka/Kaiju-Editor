#include "multitests.h"
#include <QTcpServer>
#include <QTcpSocket>
#include <QTemporaryDir>
#include <QImageReader>
#include "../src/kamewidget.h"
#include "../src/color.h"
#include "../src/appearance.h"
#include "../src/dock/settingswidget.h"
#include <QComboBox>
#include "../src/sourcefile.h"
#include "../src/miniz.h"
#include "../src/kaiju/autocolors.h"
#include "../src/kaiju/librarypage.h"
#include "../src/kaiju/webthemes.h"
#include "../src/kaiju/sendtoconsole.h"
#include "../src/kaiju/extras.h"
#include "../src/kaiju/credits.h"
#include "../src/kametools.h"
#include "../src/kaiju/audio.h"
#include "../src/preview/adpcmplayer.h"
#include "../src/kaiju/previewpanel.h"
#include <QMimeData>
#include <QToolButton>

class KaijuTest : public QObject {
    Q_OBJECT

    private:
        static QString image(const QTemporaryDir &dir, const QString &name, QSize size, QColor color) {
            QImage img(size, QImage::Format_ARGB32);
            img.fill(color);
            QString path = dir.filePath(name);
            img.save(path, "PNG");
            return path;
        }

    private slots:
        // The theme model is global; leave it clean for the other tests.
        void cleanup() {
            SourceFile::reset();
            SourceFile::recentlyModified = false;
        }

        // main.cpp is not part of the tests, so ask for the same OpenGL version the app does.
        void initTestCase() {
            QSurfaceFormat format;
            format.setVersion(3, 3);
            format.setProfile(QSurfaceFormat::CoreProfile);
            format.setDepthBufferSize(24);
            QSurfaceFormat::setDefaultFormat(format);
        }

        // The default is red, the classic green look is untouched, and light and picked colors stay readable.
        void appearanceColors() {
            Color::load(false, QColor());
            QCOMPARE(Color::MAIN, QColor("#e5484d"));
            QCOMPARE(Color::DARK, QColor("#262932"));
            Color::load(false, Color::CLASSIC_GREEN);
            QCOMPARE(Color::MAIN, QColor("#45a463"));
            QCOMPARE(Color::LIGHT, QColor("#e6ffea"));
            QCOMPARE(Color::DARK, QColor("#262932"));
            for (bool light : {false, true}) {
                for (const char *accent : {"#45a463", "#e5484d", "#000000", "#ffffff", "#ffd400", "#10104a", "#e91e63"}) {
                    Color::load(light, QColor(accent));
                    QCOMPARE(Color::DARK.lightness() > 128, light);
                    QVERIFY2(Color::contrast(Color::MAIN, Color::DARK) >= 3.0, accent);
                    QVERIFY2(Color::contrast(Color::LIGHT, Color::MAIN) >= 2.8, accent);
                    QVERIFY2(Color::contrast(Color::STRONG, Color::DARK) >= 7.0, accent);
                }
            }
            Color::load(false, QColor());
        }

        // Choosing an appearance in the settings restyles the open window at once.
        void appearanceAppliesWhileRunning() {
            QSettings settings;
            settings.remove("appearance");
            settings.remove("accent");
            Appearance::apply();
            const QString dark = qApp->styleSheet();
            {
                KameWidget window(nullptr);
                window.show();
                QTest::qWait(1000);
                QComboBox *appearance = nullptr;
                for (QComboBox *box : window.findChild<SettingsWidget*>()->findChildren<QComboBox*>()) {
                    if (box->count() == 3 && box->itemText(2) == "Automatic") {
                        appearance = box;
                    }
                }
                QVERIFY(appearance != nullptr);
                int repainted = 0;
                Appearance::follow(&window, [&repainted]() { repainted++; });
                appearance->setCurrentIndex(1);
                QCOMPARE(settings.value("appearance").toString(), QString("light"));
                QVERIFY(Color::DARK.lightness() > 128);
                QVERIFY(qApp->styleSheet() != dark);
                QCOMPARE(qApp->palette().color(QPalette::Window), Color::DARK);
                QCOMPARE(repainted, 2);
                appearance->setCurrentIndex(0);
                QCOMPARE(qApp->styleSheet(), dark);
                QCOMPARE(Color::MAIN, Color::DEFAULT_ACCENT);
            }
            settings.remove("appearance");
            qApp->setStyleSheet(QString());
        }

        // Copies Kaiju makes of a picture go to the app's hidden folder, not beside the picture.
        void generatedCopiesStayHidden() {
            QStandardPaths::setTestModeEnabled(true);
            QTemporaryDir dir;
            QString picture = image(dir, "wallpaper.png", QSize(512, 256), Qt::red);
            QString target = SourceFile::ditherTarget(picture);
            QVERIFY(!target.startsWith(dir.path()));
            QVERIFY(target.startsWith(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)));
            QVERIFY(target.endsWith(".rgb565.png"));
            QCOMPARE(SourceFile::rgb565path(picture), picture);
            QVERIFY(QImage(picture).save(target, "PNG"));
            QCOMPARE(SourceFile::rgb565path(picture), QFileInfo(target).canonicalFilePath());
            // Another picture with the same name gets its own copy.
            QTemporaryDir other;
            QString twin = image(other, "wallpaper.png", QSize(512, 256), Qt::blue);
            QVERIFY(SourceFile::ditherTarget(twin) != target);
            QFile::remove(target);
            QCOMPARE(QDir(dir.path()).entryList(QDir::Files), QStringList{"wallpaper.png"});
        }

        // Every picture type the file dialogs offer can be read; WebP needs Qt's image formats module.
        void offeredImageTypesAreReadable() {
            const QList<QByteArray> formats = QImageReader::supportedImageFormats();
            for (const char *type : {"png", "jpg", "jpeg", "bmp", "gif", "webp"}) {
                QVERIFY2(formats.contains(type), type);
            }
        }

        void snapshotRoundTrip() {
            SourceFile::reset();
            QByteArray empty = SourceFile::snapshot();
            SourceFile::shorttitle[2] = "Kaiju";
            SourceFile::cursorcolors["main"] = QColor("#123456");
            QByteArray edited = SourceFile::snapshot();
            QVERIFY(empty != edited);
            SourceFile::restore(empty);
            QVERIFY(SourceFile::shorttitle[2].isEmpty());
            QVERIFY(!SourceFile::cursorcolors["main"].isValid());
            SourceFile::restore(edited);
            QCOMPARE(SourceFile::shorttitle[2], QString("Kaiju"));
            QCOMPARE(SourceFile::cursorcolors["main"], QColor("#123456"));
        }

        void autoColorsFillsEverything() {
            SourceFile::reset();
            AutoColors::generate(AutoColors::DARK);
            QVERIFY(SourceFile::demotextcolorEnabled);
            for (const QColor &color : SourceFile::bottomcornercolors) {
                QVERIFY(color.isValid());
            }
            QVERIFY(SourceFile::opencolors["textmain"].value<QColor>().isValid());
        }

        void autoColorsFollowThePictures() {
            QTemporaryDir dir;
            SourceFile::reset();
            SourceFile::topdraw = 3;
            SourceFile::topframe = 0;
            // A warm gray picture gives nearly neutral surfaces, not a saturated brown.
            SourceFile::toptexture[0] = image(dir, "gray.png", QSize(512, 256), QColor(118, 112, 104));
            // A strong picture that is stored but not shown must not count.
            SourceFile::toptexture[1] = image(dir, "unused.png", QSize(1024, 256), QColor(0, 255, 0));
            AutoColors::generate(AutoColors::DARK);
            const QColor surface = SourceFile::filecolors["main"];
            QVERIFY2(surface.hsvSaturation() < 60, qPrintable(surface.name()));
            QVERIFY(surface.lightness() < 90);
            const QColor shown = AutoColors::swatches(AutoColors::DARK)[2];
            QVERIFY2(std::abs(shown.red() - 118) < 6 && std::abs(shown.green() - 112) < 6, qPrintable(shown.name()));

            // A colorful picture gives an accent of its own hue, and text that can be read.
            SourceFile::toptexture[0] = image(dir, "blue.png", QSize(512, 256), QColor(30, 80, 220));
            for (AutoColors::Style style : {AutoColors::LIGHT, AutoColors::DARK, AutoColors::SOFT}) {
                AutoColors::generate(style);
                const QColor folder = SourceFile::foldercolors["main"];
                QVERIFY2(std::abs(folder.hsvHue() - 222) < 25, qPrintable(folder.name()));
                const QColor face = SourceFile::opencolors["main"].value<QColor>();
                const QColor text = SourceFile::opencolors["textmain"].value<QColor>();
                QVERIFY(std::abs(face.lightness() - text.lightness()) > 90);
            }
            SourceFile::reset();
        }

        void libraryRecolorAndCategories() {
            QTemporaryDir dir;
            QCOMPARE(LibraryPage::categoryOf(image(dir, "a.png", QSize(128, 64), Qt::red)), int(LibraryPage::FOLDER));
            QCOMPARE(LibraryPage::categoryOf(image(dir, "b.png", QSize(10, 10), Qt::red)), -1);
            QImage red(2, 2, QImage::Format_ARGB32);
            red.fill(QColor(255, 0, 0, 128));
            QCOMPARE(LibraryPage::recolor(red, 120, 100, 100).pixelColor(0, 0), QColor(0, 255, 0, 128));
        }

        void webAddresses() {
            QCOMPARE(WebThemes::sources("T1a20d").first().toString(), QString("https://api.themezer.net/3ds/themes/1A20D/download"));
            QCOMPARE(WebThemes::sources("https://themezer.net/3ds/themes/some-name-1A20D").first().toString(), QString("https://api.themezer.net/3ds/themes/1A20D/download"));
            QCOMPARE(WebThemes::sources("12345").size(), 2);
            QVERIFY(WebThemes::sources("not a theme").isEmpty());
            QVERIFY(WebThemes::sources("http://example.com/a.zip").isEmpty());
        }

        void undoRedoThroughWindow() {
            KameWidget window(nullptr);
            window.show();
            QTest::qWait(1500);
            window.applyEdit([]() { AutoColors::generate(AutoColors::VIVID); });
            QColor chosen = SourceFile::cursorcolors["main"];
            QVERIFY(chosen.isValid());
            QVERIFY(SourceFile::cursorcolorEnabled);
            QTest::qWait(1600);
            QMetaObject::invokeMethod(&window, "undo");
            QVERIFY(!SourceFile::cursorcolorEnabled);
            QVERIFY(!SourceFile::recentlyModified);
            QTest::qWait(1600);
            QMetaObject::invokeMethod(&window, "redo");
            QCOMPARE(SourceFile::cursorcolors["main"], chosen);
            QVERIFY(SourceFile::recentlyModified);
            SourceFile::recentlyModified = false;
        }

        void dropImageOnBottomScreen() {
            QTemporaryDir dir;
            QString path = image(dir, "drop.png", QSize(512, 256), Qt::darkGreen);
            KameWidget window(nullptr);
            window.show();
            QTest::qWait(1500);
            QWidget *screen = window.consolewidget()->bottomwidget();
            QMimeData data;
            data.setUrls(QList<QUrl>() << QUrl::fromLocalFile(path));
            QDropEvent drop(screen->mapTo(&window, screen->rect().center()), Qt::CopyAction, &data, Qt::LeftButton, Qt::NoModifier);
            QDragEnterEvent enter(drop.position().toPoint(), Qt::CopyAction, &data, Qt::LeftButton, Qt::NoModifier);
            QCoreApplication::sendEvent(&window, &enter);
            QVERIFY(enter.isAccepted());
            QCoreApplication::sendEvent(&window, &drop);
            QTRY_COMPARE(SourceFile::bottomdraw, 2);
            QTRY_COMPARE(QFileInfo(SourceFile::bottomtexture[0]).fileName(), QString("drop.png"));
            SourceFile::recentlyModified = false;
        }

        // One picture runs across both screens, with the hinge strip left out.
        void bothScreens() {
            const int gap = 73;
            QImage source(412, 480 + gap, QImage::Format_ARGB32);
            source.fill(Qt::red);
            QPainter p(&source);
            p.fillRect(0, 240, 412, gap, Qt::green);
            p.fillRect(0, 240 + gap, 412, 240, Qt::blue);
            p.fillRect(46, 240 + gap, 1, 240, Qt::white);
            p.end();
            QImage top, bottom;
            Extras::splitBothScreens(source, true, gap, &top, &bottom);
            QCOMPARE(top.size(), QSize(512, 256));
            QCOMPARE(bottom.size(), QSize(512, 256));
            QCOMPARE(top.pixelColor(200, 239), QColor(Qt::red));
            QCOMPARE(top.pixelColor(500, 250), QColor(Qt::red));
            QCOMPARE(bottom.pixelColor(0, 0), QColor(Qt::white));
            QCOMPARE(bottom.pixelColor(200, 100), QColor(Qt::blue));
            QImage joined = Extras::joinBothScreens(top, bottom, gap);
            QCOMPARE(joined.size(), source.size());
            QCOMPARE(joined.pixelColor(46, 240 + gap), QColor(Qt::white));
            QCOMPARE(joined.pixelColor(200, 250).alpha(), 0);
        }

        void colorsAndFlagsRoundTrip() {
            SourceFile::reset();
            AutoColors::generate(AutoColors::SOFT);
            SourceFile::topdraw = 1;
            SourceFile::opencolors["textshadowpos"] = 2.0;
            QJsonObject colors = Extras::colorsToJson();
            QJsonObject flags = Extras::flagsToJson();
            QColor main = SourceFile::cursorcolors["main"];
            SourceFile::reset();
            Extras::colorsFromJson(colors);
            Extras::flagsFromJson(flags);
            QCOMPARE(SourceFile::cursorcolors["main"].name(), main.name());
            QCOMPARE(SourceFile::topdraw, 1);
            QVERIFY(SourceFile::cursorcolorEnabled);
            QCOMPARE(SourceFile::opencolors["textshadowpos"].toDouble(), 2.0);
            QVERIFY(Extras::themeProblems().isEmpty());
        }

        void recolorOneHue() {
            QImage image(2, 1, QImage::Format_ARGB32);
            image.setPixelColor(0, 0, Qt::red);
            image.setPixelColor(1, 0, Qt::blue);
            QImage result = LibraryPage::recolor(image, 120, 100, 100, 0);
            QCOMPARE(result.pixelColor(0, 0), QColor(Qt::green));
            QCOMPARE(result.pixelColor(1, 0), QColor(Qt::blue));
        }

        void archiveSearchAndCredits() {
            const QList<WebThemes::Entry> found = WebThemes::search("mario");
            QVERIFY(found.size() > 5);
            QVERIFY(!WebThemes::archiveSources(found.first().source, found.first().id).isEmpty());
            QVERIFY(WebThemes::search("m").isEmpty());
            QStandardPaths::setTestModeEnabled(true);
            QTemporaryDir lib;
            const QString song = lib.filePath("song.bcstm");
            QFile(song).open(QIODevice::WriteOnly);
            Credits::remember(song, "Sea", "ona", "https://themezer.net/x");
            Credits::remember("themezer-TAB", "Base", "kim", QString());
            QString text = Credits::markdown({song, "/tmp/themezer-TAB/a.png", "/mine.png"}, "me");
            QVERIFY(text.contains("[Sea](https://themezer.net/x) by ona"));
            QVERIFY(text.contains("Based on \"Base\" by kim"));
            QVERIFY(Credits::markdown({song}, "ona").isEmpty());
            // Credits of files that are gone are dropped the next time the list is written.
            QFile::remove(song);
            Credits::remember("themezer-TCD", "Other", "lee", QString());
            QVERIFY(!Credits::markdown({song}, "me").contains("Sea"));
            // A second import of the same theme goes to "themezer-TAB (2)" and keeps its credit.
            QVERIFY(Credits::markdown({"/tmp/themezer-TAB (2)/a.png"}, "me").contains("Based on \"Base\" by kim"));
            QStandardPaths::setTestModeEnabled(false);
        }

        void keyboardMovesTheCursor() {
            KameWidget window(nullptr);
            window.show();
            QTest::qWait(1500);
            GridWidget *grid = window.consolewidget()->bottomwidget()->gridwidget();
            QSignalSpy moved(grid, &GridWidget::iconChanged);
            grid->moveSelection(1, 0);
            QCOMPARE(grid->screenIndex(), 1);
            grid->moveSelection(-1, 0);
            QCOMPARE(grid->screenIndex(), 0);
            grid->moveSelection(-1, 0);
            QCOMPARE(moved.count(), 2);
        }

        // Bugs inherited from Kame Editor.
        void savedThemeKeepsEverything() {
            QTemporaryDir dir;
            QFile::copy("mock/kameeditor.rc", dir.filePath("theme.rc"));
            const QStringList files = QDir("mock").entryList(QDir::Files);
            for (const QString &name : files) {
                QFile::copy("mock/" + name, dir.filePath(name));
            }
            KameWidget window(nullptr);
            window.show();
            QTest::qWait(1500);
            ConsoleMenu *menu = window.consolewidget()->consoleMenu();
            SourceFile::recentlyModified = false;
            menu->openPath(dir.filePath("theme.rc"));
            QTest::qWait(2500);
            // The ninth rating board used to be dropped.
            SourceFile::ratings[8]["age"] = 15;
            SourceFile::ratings[8]["active"] = true;
            SourceFile::folderbackbuttoncolorEnabled = false;
            SourceFile::folderbackbuttoncolors["textshadowpos"] = 3.0;
            QCheckBox *autoboot = nullptr;
            for (QCheckBox *box : window.findChildren<QCheckBox*>()) {
                if (box->text() == "Autoboot") {
                    autoboot = box;
                }
            }
            QVERIFY(autoboot != nullptr);
            autoboot->setChecked(!autoboot->isChecked());
            QCOMPARE(SourceFile::flags.contains("autoboot"), autoboot->isChecked());
            QVERIFY(menu->saveTheme());
            SourceFile::reset();
            menu->openPath(dir.filePath("theme.rc"));
            QCOMPARE(SourceFile::ratings[8]["age"].toInt(), 15);
            QCOMPARE(SourceFile::folderbackbuttoncolors["textshadowpos"].toDouble(), 3.0);
            QTest::qWait(1000);

            // The autosave goes to the app's hidden folder, and its files are still found from there.
            QVERIFY(menu->saveSourceFile(true));
            QDir autosaves(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/autosave");
            const QStringList found = autosaves.entryList({"*-theme.rc.autosave"}, QDir::Files);
            QVERIFY(!found.isEmpty());
            QSettings autosave(autosaves.filePath(found.first()), QSettings::IniFormat);
            QVERIFY(QFileInfo::exists(autosaves.absoluteFilePath(autosave.value("textures/top.image").toString())));
            menu->deleteAutosave();
            QVERIFY(!QFileInfo::exists(autosaves.filePath(found.first())));

            // Building works from the temporary copy, and nothing new appears beside the theme.
            QTemporaryDir out;
            QSignalSpy built(menu, &ConsoleMenu::archiveBuilt);
            QVERIFY2(menu->buildArchive(out.filePath("theme.zip")), "kame-tools must be on PATH");
            QVERIFY(built.wait(30000));
            QVERIFY(built.first().first().toBool());
            QStringList expected = files;
            expected << "theme.rc";
            expected.removeDuplicates();
            expected.sort();
            QStringList present = QDir(dir.path()).entryList(QDir::Files);
            present.sort();
            QCOMPARE(present, expected);
            SourceFile::recentlyModified = false;
        }

        void colorsKeepTwoAlphaDigits() {
            QColor faint(0x11, 0x22, 0x33, 0x05);
            QString text = SourceFile::colorToHex(faint, QColor::HexArgb);
            QCOMPARE(text, QString("0x11223305"));
            QCOMPARE(SourceFile::hexToColor(text), faint);
        }

        void missingToolReportsFailure() {
            QByteArray path = qgetenv("PATH");
            qputenv("PATH", "/nonexistent");
            KameTools tools;
            QSignalSpy spy(&tools, &KameTools::themeExtracted);
            tools.extractTheme("/nonexistent.zip", "/nonexistent/theme.rc", "/nonexistent");
            bool reported = spy.count() > 0 || spy.wait(5000);
            qputenv("PATH", path);
            QVERIFY(reported);
            QCOMPARE(spy.first().first().toBool(), false);
        }

        void libraryApply() {
            QTemporaryDir dir;
            QStandardPaths::setTestModeEnabled(true);
            QDir(LibraryPage::root()).removeRecursively();
            QString path = image(dir, "closed.png", QSize(128, 64), Qt::blue);
            QVERIFY(LibraryPage::store(path));
            QVERIFY(!LibraryPage::store(path));
            KameWidget window(nullptr);
            window.show();
            QTest::qWait(1500);
            LibraryPage *library = window.findChild<LibraryPage*>();
            QVERIFY(library != nullptr);
            library->findChild<QTabBar*>("category")->setCurrentIndex(LibraryPage::FOLDER);
            library->findChild<QListWidget*>()->setCurrentRow(0);
            // The selection highlight leaves the texture's own colors alone.
            const QIcon thumbnail = library->findChild<QListWidget*>()->item(0)->icon();
            QCOMPARE(thumbnail.pixmap(QSize(80, 40), QIcon::Selected).toImage(), thumbnail.pixmap(QSize(80, 40), QIcon::Normal).toImage());
            for (QPushButton *button : library->findChildren<QPushButton*>()) {
                if (button->text() == "Use as Closed Folder") {
                    button->click();
                }
            }
            QVERIFY(SourceFile::foldericons[0].startsWith(LibraryPage::root()));

            // A sound stops when the library is left.
            Audio::Data quiet;
            quiet.rate = 32000;
            quiet.channels = {QVector<qint16>(64000, 0)};
            QFile sound(dir.filePath("quiet.bcwav"));
            QVERIFY(sound.open(QIODevice::WriteOnly));
            sound.write(Audio::toBcwav(quiet));
            sound.close();
            QVERIFY(LibraryPage::store(sound.fileName()));
            window.showPage(KameWidget::LIBRARY);
            library->findChild<QTabBar*>("category")->setCurrentIndex(LibraryPage::SOUND);
            library->findChild<QListWidget*>()->setCurrentRow(0);
            QPushButton *listen = nullptr;
            for (QPushButton *button : library->findChildren<QPushButton*>()) {
                if (button->text() == "Listen") {
                    listen = button;
                }
            }
            QVERIFY(listen != nullptr);
            listen->click();
            QCOMPARE(listen->text(), QString("Stop"));
            window.showPage(KameWidget::COLORS);
            QCOMPARE(listen->text(), QString("Listen"));
            QVERIFY(library->findChild<AdpcmPlayer*>()->filepath().isEmpty());
            QDir(LibraryPage::root()).removeRecursively();
            QStandardPaths::setTestModeEnabled(false);
            SourceFile::recentlyModified = false;
        }

        void paletteFormats() {
            const QList<QColor> expected = {QColor(255, 0, 0), QColor(0, 128, 255)};
            QCOMPARE(ColorWidget::readPalette("#ff0000\n#0080ff\n"), expected);
            QCOMPARE(ColorWidget::readPalette("ff0000\r\n0080ff\r\n"), expected);
            QCOMPARE(ColorWidget::readPalette("JASC-PAL\r\n0100\r\n2\r\n255 0 0\r\n0 128 255\r\n"), expected);
            QCOMPARE(ColorWidget::readPalette("GIMP Palette\nName: Test\nColumns: 2\n# note\n255   0   0\tRed\n  0 128 255 Blue\n"), expected);
            QByteArray riff("RIFF\x14\0\0\0PAL data\x0c\0\0\0\0\x03\x02\0\xff\0\0\0\0\x80\xff\0", 32);
            QCOMPARE(ColorWidget::readPalette(riff), expected);
            // Paint.NET writes AARRGGBB; the web's notation is #RRGGBBAA.
            QCOMPARE(ColorWidget::readPalette(";paint.net Palette File\nFFFF0000\n800080FF\n"), (QList<QColor>{QColor(255, 0, 0), QColor(0, 128, 255, 128)}));
            QCOMPARE(ColorWidget::readPalette("#ff000080\n#0080ffff\n"), (QList<QColor>{QColor(255, 0, 0, 128), QColor(0, 128, 255)}));
            QVERIFY(ColorWidget::readPalette("not a palette").isEmpty());
            QVERIFY(ColorWidget::readPalette(QByteArray()).isEmpty());
        }

        void previewControls() {
            QTemporaryDir dir;
            KameWidget window(nullptr);
            window.show();
            QTest::qWait(1500);
            window.showPage(KameWidget::TEXTURES);

            // An image dropped on a tile lands in that slot.
            QString path = image(dir, "large.png", QSize(64, 128), Qt::red);
            DropTile *tile = nullptr;
            for (DropTile *candidate : window.findChildren<DropTile*>()) {
                if (candidate->accessibleName() == "Large icon") {
                    tile = candidate;
                }
            }
            QVERIFY(tile != nullptr);
            QMimeData data;
            data.setUrls(QList<QUrl>() << QUrl::fromLocalFile(path));
            QDragEnterEvent enter(QPoint(5, 5), Qt::CopyAction, &data, Qt::LeftButton, Qt::NoModifier);
            QApplication::sendEvent(tile, &enter);
            QDropEvent drop(QPointF(5, 5), Qt::CopyAction, &data, Qt::LeftButton, Qt::NoModifier);
            QApplication::sendEvent(tile, &drop);
            QTRY_COMPARE(SourceFile::fileicons[0], path);

            // The folder switch opens and closes the folder in the preview.
            QToolButton *folder = nullptr;
            for (QToolButton *button : window.findChild<PreviewPanel*>()->findChildren<QToolButton*>()) {
                if (button->text() == "Folder") {
                    folder = button;
                }
            }
            QVERIFY(folder != nullptr);
            FolderBackButton *back = window.consolewidget()->bottomwidget()->folderbackbutton();
            folder->click();
            QTRY_VERIFY(back->isVisible());
            QVERIFY(folder->isChecked());
            QTest::qWait(600);
            folder->click();
            QTRY_VERIFY(!back->isVisible());
            QVERIFY(!folder->isChecked());

            // The library takes the preview's place and gives it back.
            window.showPage(KameWidget::LIBRARY);
            QVERIFY(!window.findChild<PreviewPanel*>()->isVisible());
            window.showPage(KameWidget::COLORS);
            QVERIFY(window.findChild<PreviewPanel*>()->isVisible());
            SourceFile::recentlyModified = false;
        }

        void wallpapersBuildAndSend() {
            QTemporaryDir dir;
            KameWidget window(nullptr);
            window.show();
            QTest::qWait(2000);
            window.applyEdit([&dir]() {
                SourceFile::topdraw = 3;
                SourceFile::toptexture[0] = image(dir, "top.png", QSize(512, 256), Qt::darkCyan);
                SourceFile::bottomdraw = 2;
                SourceFile::bottomtexture[0] = image(dir, "bottom.png", QSize(512, 256), Qt::darkMagenta);
            });
            QTest::qWait(2000);
            QCOMPARE(SourceFile::topdraw, 3);
            QVERIFY(!SourceFile::bottomtexture[0].isEmpty());

            QSignalSpy built(window.consolewidget()->consoleMenu(), &ConsoleMenu::archiveBuilt);
            QString zip = dir.filePath("theme.zip");
            QVERIFY2(window.consolewidget()->consoleMenu()->buildArchive(zip), "kame-tools must be on PATH");
            QVERIFY(built.wait(30000));
            QVERIFY(built.first().first().toBool());

            QByteArray packed = SendToConsole::repackage(zip, "Name");
            mz_zip_archive archive = {};
            QVERIFY(mz_zip_reader_init_mem(&archive, packed.constData(), packed.size(), 0));
            QStringList names;
            for (mz_uint i = 0; i < mz_zip_reader_get_num_files(&archive); i++) {
                char name[256];
                mz_zip_reader_get_filename(&archive, i, name, sizeof(name));
                names << name;
            }
            mz_zip_reader_end(&archive);
            QVERIFY2(names.contains("Name/body_LZ.bin", Qt::CaseInsensitive), qPrintable(names.join(", ")));
            QVERIFY(names.contains("Name/preview.png"));
            QVERIFY(names.contains("Name/info.smdh"));

            // A stand-in for CHMM2 on this computer.
            QTcpServer server;
            if (!server.listen(QHostAddress::LocalHost, 5000)) {
                QSKIP("port 5000 is in use");
            }
            QByteArray received;
            connect(&server, &QTcpServer::newConnection, &server, [&]() {
                QTcpSocket *socket = server.nextPendingConnection();
                socket->write("YATA SENDER");
                connect(socket, &QTcpSocket::readyRead, socket, [&received, socket]() {
                    received += socket->readAll();
                    // The end-of-central-directory record closes a ZIP.
                    if (received.size() > 22 && received.mid(received.size() - 22, 4) == QByteArray("PK\x05\x06", 4)) {
                        socket->write("YATA TERM");
                    }
                });
            });
            SendToConsole send(&window);
            send.findChild<QLineEdit*>()->setText("127.0.0.1");
            for (QPushButton *button : send.findChildren<QPushButton*>()) {
                if (button->text() == "Send") {
                    button->click();
                }
            }
            auto sent = [&send]() {
                for (QLabel *label : send.findChildren<QLabel*>()) {
                    if (label->text() == "Theme sent.") {
                        return true;
                    }
                }
                return false;
            };
            QTRY_VERIFY_WITH_TIMEOUT(sent(), 30000);
            QVERIFY(received.startsWith("PK"));
            SourceFile::recentlyModified = false;
        }
};

TEST_DECLARE(KaijuTest);
