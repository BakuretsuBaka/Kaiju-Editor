// This file is part of Kaiju Editor, a fork of Kame Editor.
// Kaiju Editor is free software under the GNU GPL v3 or later.

#ifndef LIBRARYPAGE_H
#define LIBRARYPAGE_H

#include <QWidget>
#include <QListWidget>
#include <QComboBox>
#include <QSlider>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QImage>
#include <QTabBar>
#include <QAction>
#include <QPointer>

class KameWidget;
class AdpcmPlayer;
class KameTools;

// A personal collection of textures and sounds that can be applied to the open theme in one click.
class LibraryPage : public QWidget {
    Q_OBJECT
    public:
        explicit LibraryPage(KameWidget *window);

        // Large and small file icons share one category, like closed and open folders.
        enum Category { WALLPAPER_TOP_OR_BOTTOM, FOLDER, FILE_ICON, MUSIC, SOUND, SOUND_SET, CATEGORIES };
        static QString root();
        // Which category a file belongs to, or -1 if the library cannot use it.
        static int categoryOf(const QString &path);
        // Hue shift in degrees, saturation and brightness in percent.
        static QImage recolor(const QImage &image, int hue, int saturation, int brightness, int onlyHue = -1);
        // Copies one file in, skipping duplicates. Returns true if something new was stored.
        static bool store(const QString &path, QString *stored = nullptr);

    private:
        void refresh();
        void updateCounts();
        void addFiles();
        void addFolder();
        void addTheme();
        void exportItem();
        void removeItem();
        void importPack();
        void managePack();
        void freeUpSpace();
        void listen(int slot, QPushButton *button);
        void stopListening();
        // Leaving the page ends whatever was being listened to.
        void hideEvent(QHideEvent *event) override;
        class QTimer *_playback;
        void importThemes(QStringList themes, int added);
        // The button that stops what is playing.
        QPointer<QPushButton> _playing;
        AdpcmPlayer *_player;
        KameTools *_tools;
        void applyVariation(const QColor &color);
        bool eventFilter(QObject *object, QEvent *event) override;
        QComboBox *_show;
        int _targetHue;
        QStringList filesOf(const QListWidgetItem *item) const;
        // target: the screen, folder state or sound slot, depending on the category.
        void apply(int target);
        // The buttons that use or play the chosen entry.
        void showActions();
        void updatePreview();
        QString selected() const;

        KameWidget *_window;
        QTabBar *_category;
        QLabel *_title;
        QLabel *_second;
        QList<QPushButton*> _variations;
        QLineEdit *_search;
        QListWidget *_list;
        QWidget *_actions;
        QLabel *_preview;
        QWidget *_recolor;
        QSlider *_hue;
        QSlider *_saturation;
        QSlider *_brightness;
        QAction *_export;
        QAction *_remove;
};

#endif // LIBRARYPAGE_H
