// This file is part of Kaiju Editor, a fork of Kame Editor.
// Kaiju Editor is free software under the GNU GPL v3 or later.

#ifndef EDITORPAGE_H
#define EDITORPAGE_H

#include <QScrollArea>

// One scrollable page of the editor sidebar (replaces the old floating dock widgets).
class EditorPage : public QScrollArea {
    Q_OBJECT

    public:
        explicit EditorPage(QWidget *contents, QWidget *parent = nullptr);

        // As a panel the page is never narrower than its contents, so nothing is cut off.
        void setFitsContents(bool value);
        QSize minimumSizeHint() const override;

    public slots:
        // Panels ask to be locked while a picker dialog or a conversion is open.
        void setEnabled(bool value);

    private:
        bool _fitscontents = false;
};

#endif // EDITORPAGE_H
