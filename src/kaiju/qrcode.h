// This file is part of Kaiju Editor, a fork of Kame Editor.
// Kaiju Editor is free software under the GNU GPL v3 or later.

#ifndef QRCODE_H
#define QRCODE_H

#include <QByteArray>
#include <QImage>

// A small QR code generator (byte mode, error correction level M).
namespace QrCode {
    // One pixel per module, without the quiet zone. Null if the data is too long.
    QImage modules(const QByteArray &data);
    // Scaled up with the white border scanners need.
    QImage image(const QByteArray &data, int scale = 6);
}

#endif // QRCODE_H
