// This file is part of Kaiju Editor, a fork of Kame Editor.
// Kaiju Editor is free software under the GNU GPL v3 or later.

#ifndef WEBTHEMES_H
#define WEBTHEMES_H

#include <QDialog>
#include <QLineEdit>
#include <QLabel>
#include <QPushButton>
#include <QNetworkAccessManager>
#include <QUrl>
#include <QListWidget>

class KameWidget;

// "Open from the Web": downloads a theme ZIP and imports it.
class WebThemes : public QDialog {
    Q_OBJECT
    public:
        explicit WebThemes(KameWidget *window);
        // Download addresses for what the user typed, most likely first. Empty if not understood.
        static QList<QUrl> sources(const QString &input);
        // A theme known to the archives: "3dst" (3DSThem.es), "tp" (Theme Plaza) or "off" (official).
        struct Entry {
            QString source;
            QString id;
            QString title;
        };
        static QList<Entry> search(const QString &query, int perSource = 40);
        static QList<QUrl> archiveSources(const QString &source, const QString &id);

    private:
        void start();
        void fetch(QList<QUrl> urls);

        KameWidget *_window;
        QLineEdit *_input;
        QLabel *_status;
        QPushButton *_open;
        QListWidget *_matches;
        QNetworkAccessManager _network;
};

#endif // WEBTHEMES_H
