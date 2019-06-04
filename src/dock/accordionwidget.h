#ifndef ACCORDIONWIDGET_H
#define ACCORDIONWIDGET_H

#include <QObject>

#include "kameaccordion/kameaccordion.h"
#include "kamedockwidget.h"

class AccordionWidget : public QObject {
    public:
        explicit AccordionWidget(QWidget *parent = 0);
        ~AccordionWidget();

        KameAccordion *contents();
        void setDockWidget(KameDockWidget *widget);

    public slots:
        void onAvailabilityChanged(bool isEnabled);

    protected:
        int createGroup(KameAccordion *accordion, QString title, QString tooltip, bool visibilityIcon);
        QFrame *getContent(KameAccordion *accordion, int index);
        KameAccordion *_accordion;

    private:
        KameDockWidget *_dockWidget;
};

#endif // ACCORDIONWIDGET_H
