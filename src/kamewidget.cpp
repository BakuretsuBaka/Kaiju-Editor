#include <QMouseEvent>
#include <QPainter>
#include <QVBoxLayout>
#include <QFontDatabase>
#include <QListWidget>

#include "kamewidget.h"

KameWidget::KameWidget(QWidget * parent) : QMainWindow(parent, Qt::FramelessWindowHint|Qt::WindowSystemMenuHint) {
    Q_INIT_RESOURCE(kameeditor);
    QFontDatabase::addApplicationFont(":/resources/fonts/NimbusSans-Regular.otf");

    setAttribute(Qt::WA_TranslucentBackground);
    setAttribute(Qt::WA_StyledBackground);

    setWindowTitle(tr("Kame Editor"));

    _consoleWidget = new ConsoleWidget;
    setCentralWidget(_consoleWidget);

    setDockNestingEnabled(true);

    createDockWidgets();
}

KameWidget::~KameWidget() {
    delete _consoleWidget;
    delete _dockWidget;
}

void KameWidget::createDockWidgets() {
    //TODO - add dock widgets
    QListWidget *about = new QListWidget();
    about->addItems(QStringList()
            << "Kame Editor 0.2"
            << "GPL 3+"
            << "by beelzy");

    _dockWidget = new KameDockWidget(about, tr("Info"), this);
    addDockWidget(Qt::RightDockWidgetArea, _dockWidget);
}

void KameWidget::resizeEvent(QResizeEvent *) {
    setMinimumSize(726, 737);
    setMaximumSize(QWIDGETSIZE_MAX, QWIDGETSIZE_MAX);
}

void KameWidget::mouseMoveEvent(QMouseEvent *event) {
    if (event->buttons() & Qt::LeftButton) {
        move(event->globalPos() - _dragPosition);
        event->accept();
    }
}

void KameWidget::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        _dragPosition = event->globalPos() - frameGeometry().topLeft();
        event->accept();
    }
}

void KameWidget::paintEvent(QPaintEvent *) {
    // Draw the dockable areas
    QPainter p(this);
    QPen pen;
    pen.setColor(Qt::white);
    QVector<qreal> dashes;
    qreal space = 2;
    dashes << 4 << space;
    pen.setDashPattern(dashes);
    p.setPen(pen);
    p.fillRect(0, 0, width() - 1, height() - 1, QColor(0, 0, 0, 128));
    p.drawRect(0, 0, width() - 1, height() - 1);
}
