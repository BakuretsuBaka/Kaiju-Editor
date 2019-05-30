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
    setTabPosition(Qt::AllDockWidgetAreas, QTabWidget::North);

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
    setMinimumSize(0, 0);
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
    pen.setColor(QColor("#4A9A5A"));
    QVector<qreal> dashes;
    qreal space = 2;
    dashes << 4 << space;
    pen.setDashPattern(dashes);
    p.setPen(pen);
    p.setBrush(QColor(Qt::transparent));
    p.fillRect(0, 0, width() - 1, height() - 1, QColor("#C01C2023"));
    p.drawRect(0, 0, width() - 1, height() - 1);

    dashes = QVector<qreal>();

    dashes << 1 << 3;
    pen.setDashPattern(dashes);
    pen.setColor(QColor("#F04A9A5A"));
    p.setPen(pen);
    p.drawRect(80, 80, width() - 1 - 160, height() - 1 - 160);
}
