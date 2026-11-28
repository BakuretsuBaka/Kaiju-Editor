// This file is part of Kaiju Editor, a fork of Kame Editor.
// Kaiju Editor is free software under the GNU GPL v3 or later.

#ifndef CREDENTIALS_H
#define CREDENTIALS_H

#include <QString>

// Keeps the Themezer token in the system's password store (never in a plain file).
namespace Credentials {
    bool available();
    QString load();
    bool save(const QString &secret);
    void remove();
}

#endif // CREDENTIALS_H
