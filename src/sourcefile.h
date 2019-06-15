#ifndef SOURCEFILE_H
#define SOURCEFILE_H

#include <QObject>

namespace SourceFile {
    extern const QStringList LANGUAGES;
    extern const QStringList RATINGS;
    extern const QStringList REGION;
    extern const QStringList FLAGS;

    extern QString shorttitle[13];
    extern QString longtitle[13];
    extern QString publisher[13];

    extern QString smdhIconPath;

    extern QMap<QString, QVariant> ratings[9];
    extern bool isRegionFree;
    extern QStringList regions;

    extern QString matchmakerid;
    extern QString matchmakerbitid;

    extern QStringList flags;

    extern QString eulaversion;

    extern float optimalbannerframe;
    extern QString streetpassid;
}

#endif //SOURCEFILE_H
