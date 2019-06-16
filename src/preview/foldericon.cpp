#include <math.h>
#include <QPainter>
#include <QDebug>

#include "foldericon.h"
#include "gridwidget.h"
#include "preview.h"

int FolderIcon::FOLDER_SIZE[6] = {72, 72, 50, 38, 30, 26};
int FolderIcon::FOLDER_OFFSET[6] = {6, 6, 3, 1, 2, 0};
int FolderIcon::FOLDER_FONTSIZE[6] = {20, 20, 15, 12, 10, 10};

const QString FolderIcon::DEFAULT_OPEN_ICON = ":/resources/defaults/folderopen.png";
const QString FolderIcon::DEFAULT_CLOSE_ICON = ":/resources/defaults/folderclose.png";

FolderIcon::FolderIcon(QWidget *parent) : QWidget(parent) {
    _index = 1;
    _state = State::CLOSE;
    
    int zoomlevel = static_cast<GridWidget*>(parent)->zoomLevel();
    int iconheight = zoomlevel == 0 ? GridWidget::ICON_1X_HEIGHT : GridWidget::ICON_SIZE[zoomlevel].y();
    setFixedSize(GridWidget::SPACING[zoomlevel] + GridWidget::ICON_SIZE[zoomlevel].x(), iconheight + GridWidget::SPACING[zoomlevel]);

    _closetexture = QPixmap(DEFAULT_CLOSE_ICON);
    _opentexture = QPixmap(DEFAULT_OPEN_ICON);
}

FolderIcon::~FolderIcon() {

}

FolderIcon::State FolderIcon::state() {
    return _state;
}

void FolderIcon::setState(State value) {
    _state = value;
}

int FolderIcon::index() {
    return _index;
}

void FolderIcon::setIndex(int value) {
    _index = value;
}

void FolderIcon::setFolderOpen(QPixmap image) {
    _opentexture = image.isNull() ? QPixmap(DEFAULT_OPEN_ICON) : image;
    update();
}

void FolderIcon::setFolderClose(QPixmap image) {
    _closetexture = image.isNull() ? QPixmap(DEFAULT_CLOSE_ICON) : image;
    update();
}

void FolderIcon::mousePressEvent(QMouseEvent *event) {
    event->ignore();
}

void FolderIcon::paintEvent(QPaintEvent *) {
    int zoomlevel = static_cast<GridWidget*>(parentWidget())->zoomLevel();
    QPainter p(this);

    p.setRenderHints(QPainter::Antialiasing);

    int spacing = (GridWidget::SPACING[zoomlevel] + GridWidget::ICON_SIZE[zoomlevel].x() - FOLDER_SIZE[zoomlevel] ) / 2.0;
    float scale = float(FOLDER_SIZE[zoomlevel]) / FOLDER_SIZE[0];

    int folderopen = 0;
    int folderOffsetX = 1;
    QPixmap foldertexture = _state == State::OPEN ? _opentexture : _closetexture;
    if (_state == State::OPEN) {
        folderopen = 1;
        folderOffsetX = 4;
    }
    int offsety = (GridWidget::SPACING[zoomlevel] / 2.0) + FOLDER_OFFSET[zoomlevel] + folderopen;

    if (zoomlevel == 0) {
        offsety = GridWidget::ICON_1X_HEIGHT - GridWidget::ICON_SIZE[zoomlevel].y() + FOLDER_OFFSET[zoomlevel] + folderopen;
    }

    Preview::drawRoundedRectShadow(p, QColor("#55000000"), QRect(spacing - spacing / 2.0, offsety + 1,  FOLDER_SIZE[zoomlevel] + spacing, 60 * scale + spacing), 3 * scale, GridWidget::SPACING[zoomlevel] / 2.0);

    QPainterPath path;

    path.moveTo(3 * scale + spacing, offsety);
    path.arcTo(spacing, offsety, 6 * scale, 6 * scale, 90, 90);

    if (_state == State::OPEN) {
        path.lineTo(spacing, 19 * scale + offsety); 
        path.lineTo(-2 * scale + spacing, 19 * scale + offsety);
        path.arcTo(-4 * scale + spacing, 19 * scale + offsety, 4 * scale, 4 * scale, 90, 90);
        path.lineTo(1 * scale + spacing, 59 * scale + offsety);
        path.arcTo(1 * scale + spacing, 56 * scale + offsety, 6 * scale, 6 * scale, 180, 90);
        path.lineTo(69 * scale + spacing, 62 * scale + offsety);
        path.arcTo(66 * scale + spacing, 56 * scale + offsety, 6 * scale, 6 * scale, -90, 90);
        path.lineTo(76 * scale + spacing, 21 * scale + offsety);
        path.arcTo(72 * scale + spacing, 19 * scale + offsety, 4 * scale, 4 * scale, 0, 90);
        path.lineTo(72 * scale + spacing, 19 * scale + offsety);
    } else {
        path.lineTo(spacing, 59 * scale + offsety);
        path.arcTo(spacing, 56 * scale + offsety, 6 * scale, 6 * scale, 180, 90);
        path.lineTo(69 * scale + spacing, 62 * scale + offsety);
        path.arcTo(66 * scale + spacing, 56 * scale + offsety, 6 * scale, 6 * scale, -90, 90);
    }

    path.lineTo(72 * scale + spacing, 8 * scale + offsety);
    path.arcTo(64 * scale + spacing, 4 * scale + offsety, 8 * scale, 8 * scale, 0, 90);
    path.lineTo(30 * scale + spacing, 4 * scale + offsety);
    path.lineTo(28 * scale + spacing, offsety);
    path.lineTo(3 * scale + spacing, offsety);

    p.setClipPath(path);
    p.drawPixmap(QRectF(spacing, offsety, 74 * scale, 64 * scale), foldertexture, QRectF(folderOffsetX, 1, 72, 62));

    p.setClipping(false);

    QPainterPath file;
    file.moveTo(8 * scale + spacing, 20 * scale + offsety);
    file.arcTo(7 * scale + spacing, 11 * scale + offsety, 22 * scale, 22 * scale, 200, -90);
    file.lineTo(44 * scale + spacing, -1.5 * scale + offsety);
    file.arcTo(36 * scale + spacing, -2 * scale + offsety, 22 * scale, 22 * scale, 110, -90);
    file.lineTo(64 * scale + spacing, 20 * scale + offsety);
    file.lineTo(8 * scale + spacing, 20 * scale + offsety);

    QLinearGradient gradient = QLinearGradient(QPointF(0, -2 * scale + offsety), QPointF(0, 8 * scale + offsety));
    if (_state == State::CLOSE) {
        gradient.setColorAt(7.0 / 10, QColor("#FBFBFB"));
    } else {
        gradient.setFinalStop(QPointF(0, 20 * scale + offsety));
        gradient.setColorAt(17.0 / 20, QColor("#FBFBFB"));
    }

    gradient.setColorAt(0, QColor("#FBFBFB"));
    gradient.setColorAt(1, QColor("#CACACA"));

    p.setPen(QColor(Qt::transparent));
    p.setBrush(gradient);
    p.drawPath(file);

    if (_state == State::OPEN) {
        p.setClipPath(path);
        p.drawPixmap(QRectF(-4 * scale + spacing, 19 * scale + offsety, 80 * scale, 43 * scale), _opentexture, QRectF(1, 20, 80, 43));
    } else {
        p.setClipPath(path);
        p.drawPixmap(QRectF(spacing, 8 * scale + offsety, 72 * scale, 54 * scale), _closetexture, QRectF(1, 9, 72, 54));
    }

    QFont font = QFont("Nimbus Sans", FOLDER_FONTSIZE[zoomlevel]);
    QFontMetrics metrics = QFontMetrics(font);

    QPen pen(QColor("#FBFBFB"));
    pen.setWidth(std::max(2.0f, ceil(4 * scale)));
    QBrush brush(QColor("#5D676A"));

    QString letter = QString::number(_index);

    path = QPainterPath();
    if (_state == State::CLOSE) {
        path.addText(spacing + (72 * scale - metrics.width(letter)) / 2.0, 8 * scale + offsety + (54 * scale + metrics.height() / 2.0) / 2.0, font, letter);
    } else {
        pen.setColor(QColor("#C0C3C7"));
        brush.setColor(QColor("#535D66"));
        path.addText(-4 * scale + spacing + (80 * scale - metrics.width(letter)) / 2.0, (1 / 0.75) * (19 * scale + offsety + (43 * scale + metrics.height() / 2.0) / 2.0), font, letter);
        p.scale(1.0, 0.75);
    }

    p.strokePath(path, pen);
    p.fillPath(path, brush);
}
