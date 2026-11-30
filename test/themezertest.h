#include "multitests.h"
#include <QTcpServer>
#include <QTcpSocket>
#include <QJsonDocument>
#include "../src/kaiju/themezer.h"
#include "../src/kaiju/qrcode.h"
#include "../src/kaiju/updater.h"
#include "../src/kaiju/audio.h"
#include "../src/kaiju/themezerdialog.h"
#include "../src/preview/adpcmplayer.h"
#include "../src/kamewidget.h"
#include "../src/sourcefile.h"
#include "../src/miniz.h"
#include "../src/consolemenu.h"

class ThemezerTest : public QObject {
    Q_OBJECT

    private slots:
        // Set KAIJU_QR_DIR to also save the codes and check them with a real scanner.
        void qrCodes() {
            QStringList texts = {"hi", "https://api.themezer.net/3ds/themes/1A20D/download",
                QString("https://storage.example/") + QString(180, 'a') + "?signature=" + QString(90, '7'), QString(600, 'z')};
            QString out = qEnvironmentVariable("KAIJU_QR_DIR");
            for (int i = 0; i < texts.size(); i++) {
                QImage code = QrCode::modules(texts[i].toUtf8());
                QVERIFY(!code.isNull());
                QCOMPARE(code.width() % 4, 1);
                QCOMPARE(code.pixel(0, 0), qRgb(0, 0, 0));
                QCOMPARE(code.pixel(1, 1), qRgb(255, 255, 255));
                if (!out.isEmpty()) {
                    QVERIFY(QrCode::image(texts[i].toUtf8()).save(out + "/" + QString::number(i) + ".png"));
                    QFile text(out + "/" + QString::number(i) + ".txt");
                    QVERIFY(text.open(QIODevice::WriteOnly));
                    text.write(texts[i].toUtf8());
                }
            }
            QVERIFY(QrCode::modules(QByteArray(5000, 'x')).isNull());
        }

        void updates() {
            QVERIFY(Updater::isNewer("2.0.1", "2.0.0"));
            QVERIFY(Updater::isNewer("v2.10.0", "2.9.0"));
            QVERIFY(!Updater::isNewer("2.0.0", "2.0.0"));
            QVERIFY(!Updater::isNewer("1.9", "2.0.0"));
            QVERIFY(!Updater::isNewer("library-pack", "2.0.0"));
            QByteArray json = "{\"tag_name\":\"2.1.0\",\"html_url\":\"https://example.com\",\"assets\":[{\"name\":\"Kaiju-Editor-2.1.0-macOS-"
                + QSysInfo::buildCpuArchitecture().toLatin1() + ".dmg\",\"browser_download_url\":\"https://example.com/a.dmg\",\"digest\":\"sha256:00\"}]}";
            QCOMPARE(Updater::parse(json, "2.0.0").download, QUrl("https://example.com/a.dmg"));
            QVERIFY(Updater::parse(json, "2.1.0").version.isEmpty());

            QTemporaryDir dir;
            auto make = [&dir](const QString &app, const QByteArray &content) {
                QDir().mkpath(dir.filePath(app + "/Contents"));
                QFile file(dir.filePath(app + "/Contents/version"));
                file.open(QIODevice::WriteOnly);
                file.write(content);
            };
            make("New.app", "new");
            make("Old.app", "old");
            QFile::link("version", dir.filePath("New.app/Contents/link"));
            QString error;
            QVERIFY2(Updater::replaceBundle(dir.filePath("New.app"), dir.filePath("Old.app"), &error), qPrintable(error));
            QFile result(dir.filePath("Old.app/Contents/version"));
            QVERIFY(result.open(QIODevice::ReadOnly));
            QCOMPARE(result.readAll(), QByteArray("new"));
            QVERIFY(QFileInfo(dir.filePath("Old.app/Contents/link")).isSymLink());
            // A failed copy leaves the old application alone.
            QVERIFY(!Updater::replaceBundle(dir.filePath("Missing.app"), dir.filePath("Old.app"), &error));
            QVERIFY(QFile::exists(dir.filePath("Old.app/Contents/version")));
        }

        // Listen plays the music inside the theme, not the converted preview.
        void listenPlaysThemeMusic() {
            Audio::Data silence;
            silence.rate = 32728;
            silence.channels = {QVector<qint16>(49092, 0), QVector<qint16>(49092, 0)};
            const QByteArray music = Audio::toBcstm(silence);
            mz_zip_archive zip = {};
            void *buffer = nullptr;
            size_t size = 0;
            QVERIFY(mz_zip_writer_init_heap(&zip, 0, 0));
            QVERIFY(mz_zip_writer_add_mem(&zip, "Theme/bgm.bcstm", music.constData(), music.size(), MZ_DEFAULT_COMPRESSION));
            QVERIFY(mz_zip_writer_finalize_heap_archive(&zip, &buffer, &size));
            const QByteArray theme(static_cast<const char*>(buffer), static_cast<qsizetype>(size));
            mz_zip_writer_end(&zip);
            mz_free(buffer);

            QTcpServer server;
            QVERIFY(server.listen(QHostAddress::LocalHost, 0));
            connect(&server, &QTcpServer::newConnection, &server, [&]() {
                QTcpSocket *socket = server.nextPendingConnection();
                connect(socket, &QTcpSocket::readyRead, socket, [socket, theme]() {
                    const QByteArray request = socket->readAll();
                    const QByteArray body = request.startsWith("GET ") ? theme
                        : QByteArray("{\"data\":{\"threeDs\":{\"theme\":{\"themes\":{\"nodes\":[{\"hexId\":\"1\",\"name\":\"Quiet\",\"bgmPreviewUrl\":\"https://127.0.0.1/unused.ogg\"}]}}}}}");
                    socket->write("HTTP/1.1 200 OK\r\nConnection: close\r\nContent-Length: " + QByteArray::number(body.size()) + "\r\n\r\n" + body);
                    socket->disconnectFromHost();
                });
            });
            Themezer *shared = Themezer::shared();
            const QString base = shared->apiBase;
            shared->apiBase = "http://127.0.0.1:" + QString::number(server.serverPort());
            {
                KameWidget window(nullptr);
                window.show();
                QTest::qWait(1500);
                ThemezerDialog dialog(&window, ThemezerDialog::SEARCH, Themezer::MUSIC);
                dialog.show();
                QListWidget *results = dialog.findChild<QListWidget*>();
                for (QPushButton *button : dialog.findChildren<QPushButton*>()) {
                    if (button->text() == "Search") {
                        button->click();
                    }
                }
                QTRY_COMPARE(results->count(), 1);
                results->setCurrentRow(0);
                for (QPushButton *button : dialog.findChildren<QPushButton*>()) {
                    if (button->text() == "Listen") {
                        button->click();
                    }
                }
                QTRY_VERIFY(dialog.findChild<AdpcmPlayer*>()->filepath().endsWith("listen.bcstm"));
                QTRY_COMPARE(dialog.findChild<AdpcmPlayer*>()->samples(), 49092);
                // While it plays the button stops it; afterwards it offers to listen again.
                QPushButton *listen = nullptr;
                for (QPushButton *button : dialog.findChildren<QPushButton*>()) {
                    if (button->text() == "Stop") {
                        listen = button;
                    }
                }
                QVERIFY(listen != nullptr);
                listen->click();
                QCOMPARE(listen->text(), QString("Listen"));
                QVERIFY(dialog.findChild<AdpcmPlayer*>()->filepath().isEmpty());
                listen->click();
                QCOMPARE(listen->text(), QString("Stop"));
                // The music is a second and a half long.
                QTRY_VERIFY(!dialog.findChild<AdpcmPlayer*>()->filepath().isEmpty());
                QTRY_COMPARE_WITH_TIMEOUT(listen->text(), QString("Listen"), 8000);
                dialog.close();
            }
            shared->apiBase = base;
            SourceFile::recentlyModified = false;
        }

        // Picking another kind searches again, and a slow earlier answer is ignored.
        void kindChangeSearchesAgain() {
            QTcpServer server;
            QVERIFY(server.listen(QHostAddress::LocalHost, 0));
            int answered = 0;
            connect(&server, &QTcpServer::newConnection, &server, [&]() {
                QTcpSocket *socket = server.nextPendingConnection();
                connect(socket, &QTcpSocket::readyRead, socket, [socket, &answered]() {
                    const bool music = socket->readAll().contains("hasBgm");
                    const QByteArray body = QByteArray("{\"data\":{\"threeDs\":{\"theme\":{\"themes\":{\"nodes\":[{\"hexId\":\"1\",\"name\":\"")
                        + (music ? "Song" : "Theme") + "\"}]}}}}}";
                    // The first kind answers last.
                    QTimer::singleShot(music ? 0 : 400, socket, [socket, body, &answered]() {
                        socket->write("HTTP/1.1 200 OK\r\nConnection: close\r\nContent-Length: " + QByteArray::number(body.size()) + "\r\n\r\n" + body);
                        socket->disconnectFromHost();
                        answered++;
                    });
                });
            });
            Themezer *shared = Themezer::shared();
            const QString base = shared->apiBase;
            shared->apiBase = "http://127.0.0.1:" + QString::number(server.serverPort());
            {
                KameWidget window(nullptr);
                ThemezerDialog dialog(&window);
                QListWidget *results = dialog.findChild<QListWidget*>();
                QComboBox *kind = dialog.findChild<QComboBox*>();
                for (QLineEdit *line : dialog.findChildren<QLineEdit*>()) {
                    if (line->placeholderText() == "Search Themezer...") {
                        line->setText("sea");
                    }
                }
                kind->setCurrentIndex(Themezer::FOLDERS);
                kind->setCurrentIndex(Themezer::ALL);
                kind->setCurrentIndex(Themezer::MUSIC);
                QTRY_COMPARE(answered, 3);
                QTest::qWait(200);
                QCOMPARE(results->count(), 1);
                QCOMPARE(results->item(0)->text(), QString("Song"));
            }
            shared->apiBase = base;
            SourceFile::recentlyModified = false;
        }

        // Apply to Theme takes only the searched part from a theme.
        void applyPartToTheme() {
            QTemporaryDir dir;
            auto picture = [&dir](const QString &name, QSize size, QColor color) {
                QImage image(size, QImage::Format_RGB888);
                image.fill(color);
                image.save(dir.filePath(name), "PNG");
                return dir.filePath(name);
            };
            Audio::Data silence;
            silence.rate = 32728;
            silence.channels = {QVector<qint16>(32728, 0), QVector<qint16>(32728, 0)};
            // Music that does not loop would bring up a warning while building.
            silence.loop = true;
            silence.loopEnd = silence.samples();
            QFile music(dir.filePath("music.bcstm"));
            QVERIFY(music.open(QIODevice::WriteOnly));
            music.write(Audio::toBcstm(silence));
            music.close();

            SourceFile::reset();
            KameWidget window(nullptr);
            window.show();
            QTest::qWait(1500);
            const QString cursor = QFileInfo("mock/cursor.bcwav").absoluteFilePath();
            window.applyEdit([&]() {
                SourceFile::foldericons = {picture("closed.png", QSize(128, 64), Qt::red), picture("open.png", QSize(128, 64), Qt::blue)};
                SourceFile::fileicons = {picture("large.png", QSize(64, 128), Qt::green), picture("small.png", QSize(32, 64), Qt::yellow)};
                SourceFile::bgm = music.fileName();
                SourceFile::sfxes["cursor"] = cursor;
            });
            QTest::qWait(1000);
            QSignalSpy built(window.consolewidget()->consoleMenu(), &ConsoleMenu::archiveBuilt);
            const QString zip = dir.filePath("theme.zip");
            QVERIFY2(window.consolewidget()->consoleMenu()->buildArchive(zip), "kame-tools must be on PATH");
            QVERIFY(built.wait(30000));
            QFile archive(zip);
            QVERIFY(archive.open(QIODevice::ReadOnly));
            const QByteArray theme = archive.readAll();

            QTcpServer server;
            QVERIFY(server.listen(QHostAddress::LocalHost, 0));
            connect(&server, &QTcpServer::newConnection, &server, [&]() {
                QTcpSocket *socket = server.nextPendingConnection();
                connect(socket, &QTcpSocket::readyRead, socket, [socket, theme]() {
                    const QByteArray request = socket->readAll();
                    const QByteArray body = request.startsWith("GET ") ? theme
                        : QByteArray("{\"data\":{\"threeDs\":{\"theme\":{\"themes\":{\"nodes\":[{\"hexId\":\"9\",\"name\":\"Parts\","
                            "\"folderClosedUrl\":\"x\",\"iconBorderLargeUrl\":\"x\"}]}}}}}");
                    socket->write("HTTP/1.1 200 OK\r\nConnection: close\r\nContent-Length: " + QByteArray::number(body.size()) + "\r\n\r\n" + body);
                    socket->disconnectFromHost();
                });
            });
            Themezer *shared = Themezer::shared();
            const QString base = shared->apiBase;
            shared->apiBase = "http://127.0.0.1:" + QString::number(server.serverPort());
            for (Themezer::Search kind : {Themezer::MUSIC, Themezer::FOLDERS, Themezer::ICONS, Themezer::SOUNDS}) {
                window.applyEdit([]() { SourceFile::reset(); });
                ThemezerDialog dialog(&window, ThemezerDialog::SEARCH, kind);
                dialog.show();
                QListWidget *results = dialog.findChild<QListWidget*>();
                QPushButton *apply = nullptr;
                for (QPushButton *button : dialog.findChildren<QPushButton*>()) {
                    if (button->text() == "Search") {
                        button->click();
                    } else if (button->text() == "Apply to Theme") {
                        apply = button;
                    }
                }
                QVERIFY(apply != nullptr);
                QTRY_COMPARE(results->count(), 1);
                results->setCurrentRow(0);
                QVERIFY(apply->isEnabled() && apply->isVisible());
                apply->click();
                auto stored = [](const QString &path) { return path.contains("/themezer/T9/") && QFileInfo(path).size() > 0; };
                QTRY_VERIFY_WITH_TIMEOUT(stored(SourceFile::bgm) || stored(SourceFile::foldericons[0])
                    || stored(SourceFile::fileicons[0]) || stored(SourceFile::sfxes["cursor"]), 20000);
                QCOMPARE(stored(SourceFile::bgm), kind == Themezer::MUSIC);
                QCOMPARE(stored(SourceFile::foldericons[0]) && stored(SourceFile::foldericons[1]), kind == Themezer::FOLDERS);
                QCOMPARE(stored(SourceFile::fileicons[0]) && stored(SourceFile::fileicons[1]), kind == Themezer::ICONS);
                QCOMPARE(stored(SourceFile::sfxes["cursor"]), kind == Themezer::SOUNDS);
                dialog.close();
            }
            // A whole theme is opened, not applied.
            ThemezerDialog dialog(&window);
            dialog.show();
            for (QPushButton *button : dialog.findChildren<QPushButton*>()) {
                if (button->text() == "Apply to Theme") {
                    QVERIFY(!button->isVisible());
                }
            }
            shared->apiBase = base;
            SourceFile::reset();
            SourceFile::recentlyModified = false;
        }

        void signInSearchAndInstall() {
            QTcpServer server;
            QVERIFY(server.listen(QHostAddress::LocalHost, 0));
            QString base = "http://127.0.0.1:" + QString::number(server.serverPort());
            QList<QByteArray> requests;
            connect(&server, &QTcpServer::newConnection, &server, [&]() {
                QTcpSocket *socket = server.nextPendingConnection();
                auto buffer = std::make_shared<QByteArray>();
                connect(socket, &QTcpSocket::readyRead, socket, [&requests, socket, buffer, base]() {
                    *buffer += socket->readAll();
                    int end = buffer->indexOf("\r\n\r\n");
                    if (end < 0) {
                        return;
                    }
                    QRegularExpressionMatch length = QRegularExpression("content-length: (\\d+)", QRegularExpression::CaseInsensitiveOption)
                        .match(QString::fromLatin1(buffer->left(end)));
                    if (buffer->size() < end + 4 + length.captured(1).toInt()) {
                        return;
                    }
                    QByteArray request = *buffer;
                    buffer->clear();
                    requests << request;
                    QByteArray body = "{}";
                    if (request.startsWith("POST /oauth/token")) {
                        body = "{\"access_token\":\"secret\"}";
                    } else if (request.contains("auth { me")) {
                        body = "{\"data\":{\"auth\":{\"me\":{\"username\":\"tester\",\"uuid\":\"u1\"}}}}";
                    } else if (request.contains("themes(query")) {
                        body = "{\"data\":{\"threeDs\":{\"theme\":{\"themes\":{\"nodes\":[{\"hexId\":\"AB\",\"name\":\"Sea\",\"creator\":{\"username\":\"me\"}}]}}}}}";
                    } else if (request.contains("initializeRemoteInstallTheme")) {
                        body = "{\"data\":{\"threeDs\":{\"theme\":{\"initializeRemoteInstallTheme\":{\"uuid\":\"r1\",\"uploadUrl\":\"" + base.toLatin1() + "/upload\"}}}}}";
                    } else if (request.contains("completeRemoteInstallTheme")) {
                        body = "{\"data\":{\"threeDs\":{\"theme\":{\"completeRemoteInstallTheme\":{\"downloadUrl\":\"https://example.com/t.zip\",\"code\":\"42\"}}}}}";
                    }
                    socket->write("HTTP/1.1 200 OK\r\nContent-Type: application/json\r\nConnection: close\r\nContent-Length: "
                        + QByteArray::number(body.size()) + "\r\n\r\n" + body);
                    socket->disconnectFromHost();
                });
            });

            Themezer client;
            client.apiBase = base;
            bool done = false;
            QString failure = "unset";
            QUrl page = client.startSignIn([&](const QString &error) { done = true; failure = error; });
            QUrlQuery query(page);
            QString redirect = query.queryItemValue("redirect_uri", QUrl::FullyDecoded);
            QVERIFY(redirect.startsWith("http://127.0.0.1:"));
            QCOMPARE(query.queryItemValue("code_challenge_method"), QString("S256"));
            // A request without the right state must not complete the sign-in.
            QNetworkAccessManager browser;
            browser.get(QNetworkRequest(QUrl(redirect + "?code=bad&state=wrong")));
            QTest::qWait(500);
            QVERIFY(!done);
            browser.get(QNetworkRequest(QUrl(redirect + "?code=good&state=" + query.queryItemValue("state"))));
            // The token is not stored: Credentials are exercised only by a real sign-in.
            QTRY_VERIFY_WITH_TIMEOUT(done, 10000);
            QCOMPARE(failure, QString());
            QCOMPARE(client.username(), QString("tester"));

            QList<Themezer::Theme> found;
            client.search("sea", Themezer::ALL, [&](const QList<Themezer::Theme> &themes, const QString &) { found = themes; });
            QTRY_COMPARE_WITH_TIMEOUT(found.size(), 1, 10000);
            QCOMPARE(found.first().creator, QString("me"));

            QString url, code;
            client.remoteInstall("Sea", "PKzip", [&](const QString &u, const QString &c, const QString &) { url = u; code = c; });
            QTRY_COMPARE_WITH_TIMEOUT(url, QString("https://example.com/t.zip"), 10000);
            QCOMPARE(code, QString("42"));
            bool uploaded = false;
            for (const QByteArray &r : requests) {
                if (r.startsWith("PUT /upload")) {
                    uploaded = true;
                    QVERIFY(!r.contains("Authorization"));
                }
            }
            QVERIFY(uploaded);
        }
};

TEST_DECLARE(ThemezerTest);
