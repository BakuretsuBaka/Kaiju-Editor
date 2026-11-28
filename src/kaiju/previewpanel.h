// This file is part of Kaiju Editor, a fork of Kame Editor.
// Kaiju Editor is free software under the GNU GPL v3 or later.

#ifndef PREVIEWPANEL_H
#define PREVIEWPANEL_H

#include <QToolButton>
#include <QWidget>
#include <functional>

class QAction;
class AudioPicker;
class ConsoleWidget;

// A texture slot above the console: shows what is in it, and takes a click or a dropped image.
class DropTile : public QToolButton {
    Q_OBJECT
    public:
        // What an empty slot looks like.
        enum Symbol { TOP, BOTTOM, BOTH, LARGE_ICON, SMALL_ICON, FOLDER, OPEN_FOLDER };
        DropTile(Symbol symbol, const QString &label, std::function<QString()> current, std::function<void(const QString &)> use);
        // Updates the thumbnail when the slot's file has changed.
        void refresh();

    protected:
        void dragEnterEvent(QDragEnterEvent *event) override;
        void dropEvent(QDropEvent *event) override;

    private:
        std::function<QString()> _current;
        std::function<void(const QString &)> _use;
        QString _shown;
        Symbol _symbol;
};

// The console preview with its drop targets above and its switches below.
class PreviewPanel : public QWidget {
    Q_OBJECT
    public:
        PreviewPanel(QWidget *preview, ConsoleWidget *console, AudioPicker *music, QAction *mute, QAction *lid);
        void addTile(DropTile *tile);
        void refresh();

    private:
        class QHBoxLayout *_tiles;
        QList<DropTile*> _slots;
};

#endif // PREVIEWPANEL_H
