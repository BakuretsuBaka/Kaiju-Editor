// This file is part of Kaiju Editor, a fork of Kame Editor.
// Copyright (C) 2019 beelzy
//
// Kaiju Editor is free software under the GNU GPL v3 or later.

#ifndef KAMEWIDGET_H
#define KAMEWIDGET_H

#include <QMainWindow>
#include <QElapsedTimer>
#include <QLabel>
#include <QListWidget>
#include <QStackedWidget>
#include <functional>

#include "consolewidget.h"
#include "dock/audiowidget.h"
#include "dock/colorwidget.h"
#include "dock/smdhwidget.h"
#include "dock/texturewidget.h"
#include "dock/editorpage.h"
#include "dock/aboutwidget.h"
#include "dock/settingswidget.h"

class LibraryPage;
class PreviewPanel;
class Updater;
class DiscordPresence;

// The single application window: page sidebar, editor page and console preview.
class KameWidget : public QMainWindow {
    Q_OBJECT
    public:
        enum Page { INFO, TEXTURES, COLORS, AUDIO, LIBRARY, SETTINGS, HELP, ABOUT };

        explicit KameWidget(QWidget * parent);
        ~KameWidget();

        void handleFocus(Qt::ApplicationState state);
        ConsoleWidget* consolewidget();

        void saveWindowState();
        void showPage(int page);
        // Makes an undoable change to the theme model and refreshes every page.
        void applyEdit(const std::function<void()> &edit);
        // Opens a theme source or archive, or applies an image to a screen.
        void openAny(const QString &path);
        void checkForUpdates(bool quiet);
        // When the console preview does not fit, the window first grows (up to the screen's height).
        // If it still cannot fit, offers to make the whole interface smaller (it applies after a
        // restart): once at start, and again after a change of console skin unless it was
        // declined for that skin.
        // skin: the skin just chosen, or empty for the check at start.
        void offerSmallerInterface(const QString &skin = QString());
        // Starts Kaiju again with the same arguments and quits this copy.
        void restart();

        bool isValid;

    signals:
        void windowActive();
        void windowInactive();

    protected:
        void closeEvent(QCloseEvent *event) override;
        void mousePressEvent(QMouseEvent *event) override;
        void paintEvent(QPaintEvent *event) override;
        void keyPressEvent(QKeyEvent *event) override;
        void dragEnterEvent(QDragEnterEvent *event) override;
        void dropEvent(QDropEvent *event) override;

    private slots:
        void trackHistory();
        void resetHistory();
        void onThemeFileChanged();
        void undo();
        void redo();

    private:
        void createPages();
        // Panels layout (like Kame Editor): every page in a dock around the console preview.
        void placeDocks();
        // A console button opens its page; in the panels layout it closes the panel again.
        void togglePage(int page);
        void keepTabTitles();
        void createActions();
        EditorPage *addPage(const QString &title, QWidget *contents);
        QWidget *createHelpPage();
        QWidget *createColorsPage();
        void reloadFromModel();
        PreviewPanel *createPreviewPanel(QWidget *preview);
        void updateStatus();
        void updateRecentMenu();
        void showInFileManager();
        void savePreviewImage();

        void connectColorWidget(ColorWidget* colorwidget);
        void connectTextureWidget(TextureWidget* texturewidget);
        void connectAudioWidget(AudioWidget* audiowidget);

        ConsoleWidget *_consoleWidget;
        QListWidget *_nav;
        QStackedWidget *_pages;
        bool _docked = false;
        QList<QDockWidget*> _docks;

        AboutWidget *_aboutWidget;
        SettingsWidget *_settingsWidget;
        ColorWidget *_colorWidget;
        SMDHWidget *_smdhWidget;
        TextureWidget *_textureWidget;
        AudioWidget *_audioWidget;
        LibraryPage *_libraryPage;
        Updater *_updater;
        DiscordPresence *_presence = nullptr;

        QAction *_undoAction;
        QAction *_redoAction;
        QAction *_muteAction = nullptr;
        QAction *_lidAction = nullptr;
        PreviewPanel *_previewPanel = nullptr;
        QMenu *_recentMenu;
        QLabel *_pathStatus;
        QLabel *_sizeStatus;

        QList<QByteArray> _undoStack;
        QList<QByteArray> _redoStack;
        QByteArray _current;
        QByteArray _saved;
        QElapsedTimer _settle;
};

#endif // KAMEWIDGET_H
