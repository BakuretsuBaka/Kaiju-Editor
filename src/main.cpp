#include <QApplication>

#include "kamewidget.h"

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);

    KameWidget k(NULL);
    k.show();

    return a.exec();
}
