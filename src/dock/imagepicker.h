#ifndef IMAGEPICKER_H
#define IMAGEPICKER_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QFileDialog>

#include "thumbnailwidget.h"
#include "accordionwidget.h"

class ImagePicker : public QWidget {
    Q_OBJECT
    public:
        explicit ImagePicker(QWidget *parent = 0);
        ~ImagePicker();

        void setAccordionWidget(AccordionWidget *widget);
        void setTitle(QString value);
        void setTooltip(QString value);
        void setDimensions(QSize size);
        void setImage(QString path);
        void setClearable(bool value);
        QString filepath();
        void reset();

        public slots:
            void clearImage();

    signals:
        void stateChanged(bool value);

    protected slots:
        void onSelectClicked();

    private:
        ThumbnailWidget *_thumbnail;
        QLabel *_title;
        QLabel *_caption;
        QPushButton *_select;
        QLabel *_fileinput;
        InfoIcon *_infoicon;
        QString _filepath;
        QFileDialog *_filedialog;
        QPushButton *_reset;
};

#endif // IMAGEPICKER_H
