#include "accordionwidget.h"

AccordionWidget::AccordionWidget(QWidget * parent) : QObject() {
    _accordion = new KameAccordion(parent);
    _accordion->setMultiActive(true);
}

AccordionWidget::~AccordionWidget() {
    delete _accordion;
    delete _dockWidget;
}

KameAccordion *AccordionWidget::contents() {
    return _accordion;
}

int AccordionWidget::createGroup(KameAccordion *accordion, QString title, QString tooltip, bool visibilityIcon) {
    ContentPane *header = new ContentPane(title);
    header->setHeaderTooltip(tooltip);
    header->setVisibleIconVisibility(visibilityIcon);
    int index = accordion->addContentPane(header);

    if (index != -1) {
        QFrame *contentFrame = accordion->getContentPane(index)->getContentFrame();
        contentFrame->setLayout(new QVBoxLayout());
    }
    return index;
}

QFrame *AccordionWidget::getContent(KameAccordion *accordion, int index) {
    if (index != -1) {
        return accordion->getContentPane(index)->getContentFrame();
    }
    return 0;
}

void AccordionWidget::setDockWidget(KameDockWidget *widget) {
    _dockWidget = widget;
}

void AccordionWidget::onAvailabilityChanged(bool isEnabled) {
    _dockWidget->setEnabled(isEnabled);
}
