#include <QMap>
#include <QVariant>

#include "sourcefile.h"

namespace SourceFile {
    const QStringList LANGUAGES = QList<QString>() << ""
        << "japanese"
        << "english"
        << "french"
        << "german"
        << "italian"
        << "spanish"
        << "simplifiedchinese"
        << "korean"
        << "dutch"
        << "portuguese"
        << "russian"
        << "traditionalchinese";

    const QStringList RATINGS = QList<QString>() << "cero"
        << "esrb"
        << "usk"
        << "pegigen"
        << "pegiptr"
        << "pegibbfc"
        << "cob"
        << "grb"
        << "cgsrr";

    const QStringList REGION = QList<QString>() << "japan"
        << "northamerica"
        << "europe"
        << "australia"
        << "china"
        << "korea"
        << "taiwan";

    const QStringList FLAGS = QList<QString>() << "visible"
        << "autoboot"
        << "allow3d"
        << "requireeula"
        << "autosave"
        << "extendedbanner"
        << "ratingrequired"
        << "savedata"
        << "recordusage"
        << "nosavebackups"
        << "new3ds";

    QString shorttitle[13] = {""};
    QString longtitle[13] = {""};
    QString publisher[13] = {""};

    QString smdhIconPath = "";

    QMap<QString, QVariant> ratings[9] = {QMap<QString, QVariant>()};
    bool isRegionFree = false;
    QStringList regions = QList<QString>();

    QString matchmakerid = "";
    QString matchmakerbitid = "";

    QStringList flags = QList<QString>();
    QString eulaversion = "";
    float optimalbannerframe = 0.0;

    QString streetpassid = "";
}
