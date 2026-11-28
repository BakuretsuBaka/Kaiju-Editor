// This file is part of Kaiju Editor, a fork of Kame Editor.
// Kaiju Editor is free software under the GNU GPL v3 or later.

#ifndef UPDATER_H
#define UPDATER_H

#include <QNetworkAccessManager>
#include <QObject>
#include <QUrl>

class QWidget;
class QProgressDialog;

// Looks for newer releases on GitHub. The macOS app replaces itself; elsewhere the release page opens.
class Updater : public QObject {
    Q_OBJECT
    public:
        struct Release {
            QString version;
            QUrl page;
            QUrl download;
            QString digest;
        };

        explicit Updater(QWidget *window);
        // A quiet check only speaks up when there is a new version.
        void check(bool quiet);

        static bool isNewer(const QString &candidate, const QString &current);
        // The newer release described by GitHub's "latest release" answer, or an empty version.
        static Release parse(const QByteArray &json, const QString &current);
        // Swaps the application folder at target for the one at fresh; the old one survives a failure.
        static bool replaceBundle(const QString &fresh, const QString &target, QString *error);

    private:
        void offer(const Release &release);
        void download(const Release &release);
        void install(const QString &image);
        // The running .app folder, empty when not running from one.
        static QString bundlePath();

        QWidget *_window;
        QNetworkAccessManager _network;
};

#endif // UPDATER_H
