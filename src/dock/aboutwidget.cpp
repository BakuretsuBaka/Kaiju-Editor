#include <QLabel>
#include <QVBoxLayout>

#include "aboutwidget.h"
#include "kameaccordion/kameaccordion.h"
#include "../config.h"

AboutWidget::AboutWidget(QWidget * parent) : QFrame(parent) {
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Maximum);
    QFont titleFont = QFont("Nimbus Sans", 36);
    QFont small = QFont("Nimbus Sans", 8);

    QLabel *title = new QLabel("Kame Editor");
    title->setFont(titleFont);

    QLabel *version = new QLabel("v" + QString(VERSION) + " GPLv3+");
    version->setFont(small);

    QLabel *hash = new QLabel("git hash: " + QString(GIT_VERSION));
    hash->setFont(small);

    QLabel *creditsContent = new QLabel(
            "Programming and graphics: beelzy\n"
            "Made with Qt5.\n"
            "Special Thanks:\n"
            "Steveice10, usagirei, exelix11, libertyernie, jackoalan, Theme Plaza, Nintendo Homebrew Discord"
            );
    creditsContent->setWordWrap(true); 

    KameAccordion *credits = new KameAccordion(this);

    ContentPane *header = new ContentPane("Credits");
    int index = credits->addContentPane(header);

    if (index != -1) {
        QFrame *contentFrame = credits->getContentPane(index)->getContentFrame();
        contentFrame->setLayout(new QVBoxLayout());
        contentFrame->layout()->addWidget(creditsContent);
    }

    QVBoxLayout *vlayout = new QVBoxLayout();
    vlayout->setAlignment(Qt::AlignTop);

    vlayout->addWidget(title, 1, Qt::AlignHCenter);
    vlayout->addWidget(version, 1, Qt::AlignHCenter);
    vlayout->addWidget(hash, 1, Qt::AlignHCenter);
    vlayout->addWidget(credits);

    setLayout(vlayout);
}
