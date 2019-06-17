#include <QMap>
#include <QVariant>
#include <QColor>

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

    const QStringList TOPDRAW = QList<QString>() << "none"
        << "color"
        << "colortexture"
        << "texture";

    const QStringList TOPFRAME = QList<QString>() << "single"
        << "fastscroll"
        << "slowscroll";

    const QStringList BOTTOMDRAW = QList<QString>() << "none"
        << "color"
        << "texture";

    const QStringList BOTTOMFRAME = QList<QString>() << "single"
        << "fastscroll"
        << "slowscroll"
        << "pagescroll"
        << "bouncescroll";

    bool recentlyModified = false;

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

    int topdraw = 0;
    int topframe = 0;
    int bottomdraw = 0;
    int bottomframe = 0;

    QStringList toptexture = QList<QString>() << "" << "" << "";
    QString topexttexture = "";

    QMap<QString, QVariant> topcolors = QMap<QString, QVariant>();

    QStringList bottomtexture = QList<QString>() << "" << "";

    QMap<QString, QColor> bottomoutercolors = QMap<QString, QColor>();
    QMap<QString, QColor> bottominnercolors = QMap<QString, QColor>();

    QStringList foldericons = QList<QString>() << "" << "";
    QStringList fileicons = QList<QString>() << "" << "";

    QMap<QString, QColor> cursorcolors = QMap<QString, QColor>();

    bool cursorcolorEnabled = false;

    QString colorToHex(QColor color, QColor::NameFormat format) {
        return color.name(format).replace(0, 1, "0x");
    }

    QColor hexToColor(QString hex) {
        return QColor(hex.replace(0, 2, "#"));
    }

    void reset() {
        for (int i = 0; i < 13; i++) {
            shorttitle[i] = "";
            longtitle[i] = "";
            publisher[i] = "";
        }

        smdhIconPath = "";

        for (int i = 0; i < 9; i++) {
            QMap<QString, QVariant> rating;
            rating["age"] = 0;
            rating["active"] = false;
            rating["pending"] = false;
            rating["noage"] = false;
            ratings[i] = rating;
        }
        isRegionFree = false;
        regions = QList<QString>();

        matchmakerid = "";
        matchmakerbitid = "";

        flags = QList<QString>();
        eulaversion = "";
        optimalbannerframe = 0.0;

        streetpassid = "";

        topdraw = 0;
        topframe = 0;
        bottomdraw = 0;
        bottomframe = 0;

        toptexture = QList<QString>() << "" << "" << "";
        topexttexture = "";

        topcolors = QMap<QString, QVariant>();

        bottomtexture = QList<QString>() << "" << "";

        bottomoutercolors = QMap<QString, QColor>();
        bottominnercolors = QMap<QString, QColor>();

        foldericons = QList<QString>() << "" << "";
        fileicons = QList<QString>() << "" << "";

        cursorcolorEnabled = false;

        cursorcolors = QMap<QString, QColor>();
        cursorcolors["dark"] = QColor();
        cursorcolors["main"] = QColor();
        cursorcolors["light"] = QColor();
        cursorcolors["glow"] = QColor();
    }
}
