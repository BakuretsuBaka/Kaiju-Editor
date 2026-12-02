// This file is part of Kaiju Editor, a fork of Kame Editor.
// Kaiju Editor is free software under the GNU GPL v3 or later.

#ifndef THEMEZERDIALOG_H
#define THEMEZERDIALOG_H

#include <QCheckBox>
#include <QComboBox>
#include <QDialog>
#include <QHash>
#include <QPixmap>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QTabWidget>
#include <QTemporaryDir>
#include <QTimer>

#include "themezer.h"

class KameWidget;
class AdpcmPlayer;
class KameTools;

// Search, download, upload and QR install through Themezer.
class ThemezerDialog : public QDialog {
    Q_OBJECT
    public:
        enum Tab { SEARCH, UPLOAD, INSTALL };
        ThemezerDialog(KameWidget *window, Tab tab = SEARCH, Themezer::Search kind = Themezer::ALL);

    private:
        QWidget *createSearch(Themezer::Search kind);
        QWidget *createUpload();
        QWidget *createInstall();
        void updateAccount(const QString &error = QString());
        void signInOrOut();
        void search();
        void updateButtons();
        void showPictures();
        void downloadSelected(bool toLibrary);
        // Puts only the searched part (music, folders, icons or sounds) into the open theme.
        void applySelected();
        void applyFiles(const Themezer::Theme &theme, Themezer::Search kind, const QString &unpacked);
        void listen();
        void stopListening();
        void listenToPreview(const Themezer::Theme &theme);
        void play(const QString &path);
        // A sound search plays the sounds of the chosen theme itself, slot by slot.
        void loadSounds();
        void showSounds(const QString &folder);
        void playSound(int slot);
        void upload();
        void send(const QString &replaceId);
        void install();
        void buildTheme(std::function<void(const QString &archive)> done);
        void built(bool success);
        void busy(bool value);

        KameWidget *_window;
        Themezer *_themezer;
        QTabWidget *_tabs;
        QLabel *_account;
        QPushButton *_signIn;
        QLabel *_status;
        bool _waiting;

        QLineEdit *_query;
        QComboBox *_kind;
        QListWidget *_results;
        QPushButton *_open;
        QPushButton *_add;
        QPushButton *_apply;
        QPushButton *_listen;
        QPushButton *_page;
        QLabel *_pictures[2];
        QWidget *_pictureColumn;
        QWidget *_soundColumn;
        QPushButton *_sounds[8];
        // Unpacked themes by Themezer ID, so going back to a result plays at once.
        QHash<QString, QString> _soundFolders;
        int _soundRequest = 0;
        int _playingSlot = -1;
        KameTools *_soundTools = nullptr;
        Themezer::Search _shownKind = Themezer::ALL;
        QHash<QString, QPixmap> _cache;
        QList<Themezer::Theme> _themes;
        AdpcmPlayer *_player;
        // Set from the click on Listen until the music ends or is stopped.
        QTimer *_playback;
        int _request = 0;
        // Counts searches, so that only the latest one fills the list.
        int _search = 0;
        bool _listening = false;
        bool _started = false;
        KameTools *_tools;

        QLineEdit *_name;
        QPlainTextEdit *_description;
        QLineEdit *_tags;
        QLineEdit *_bgmInfo;
        QCheckBox *_private;
        QCheckBox *_nsfw;
        QCheckBox *_ai;
        QPushButton *_upload;
        Themezer::Upload _pending;

        QLabel *_code;
        QLineEdit *_link;
        QPushButton *_install;

        QTemporaryDir _temp;
        std::function<void(const QString &)> _built;
};

#endif // THEMEZERDIALOG_H
