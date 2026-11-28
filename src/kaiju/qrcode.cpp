// This file is part of Kaiju Editor, a fork of Kame Editor.
// Kaiju Editor is free software under the GNU GPL v3 or later.

#include <QPainter>
#include <QVector>
#include <algorithm>
#include <cstdlib>

#include "qrcode.h"

namespace QrCode {

// Per version (1-40) for level M: error correction bytes per block, and number of blocks.
static const int ECC_PER_BLOCK[41] = {0, 10, 16, 26, 18, 24, 16, 18, 22, 22, 26, 30, 22, 22, 24, 24, 28, 28, 26, 26, 26,
    26, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28};
static const int BLOCKS[41] = {0, 1, 1, 1, 2, 2, 4, 4, 4, 5, 5, 5, 8, 9, 9, 10, 10, 11, 13, 14, 16,
    17, 17, 18, 20, 21, 23, 25, 26, 28, 29, 31, 33, 35, 37, 38, 40, 43, 45, 47, 49};

static int rawModules(int version) {
    int result = (16 * version + 128) * version + 64;
    if (version >= 2) {
        int align = version / 7 + 2;
        result -= (25 * align - 10) * align - 55;
        if (version >= 7) {
            result -= 36;
        }
    }
    return result;
}

// Multiplication in GF(256) with the QR polynomial.
static quint8 multiply(quint8 x, quint8 y) {
    int z = 0;
    for (int i = 7; i >= 0; i--) {
        z = (z << 1) ^ ((z >> 7) * 0x11D);
        z ^= ((y >> i) & 1) * x;
    }
    return static_cast<quint8>(z);
}

static QByteArray remainder(const QByteArray &data, int degree) {
    QVector<quint8> divisor(degree, 0);
    divisor[degree - 1] = 1;
    quint8 root = 1;
    for (int i = 0; i < degree; i++) {
        for (int j = 0; j < degree; j++) {
            divisor[j] = multiply(divisor[j], root);
            if (j + 1 < degree) {
                divisor[j] ^= divisor[j + 1];
            }
        }
        root = multiply(root, 2);
    }
    QVector<quint8> result(degree, 0);
    for (char byte : data) {
        quint8 factor = static_cast<quint8>(byte) ^ result[0];
        result.removeFirst();
        result.append(0);
        for (int i = 0; i < degree; i++) {
            result[i] ^= multiply(divisor[i], factor);
        }
    }
    return QByteArray(reinterpret_cast<const char*>(result.constData()), degree);
}

struct Grid {
    int size;
    QVector<char> dark;
    QVector<char> fixed;
    explicit Grid(int s) : size(s), dark(s * s, 0), fixed(s * s, 0) {}
    void set(int x, int y, bool value) {
        if (x >= 0 && y >= 0 && x < size && y < size) {
            dark[y * size + x] = value;
            fixed[y * size + x] = 1;
        }
    }
    bool get(int x, int y) const { return dark[y * size + x]; }
};

static void drawFormat(Grid &grid, int mask) {
    int data = mask;
    int rem = data;
    for (int i = 0; i < 10; i++) {
        rem = (rem << 1) ^ ((rem >> 9) * 0x537);
    }
    int bits = ((data << 10) | rem) ^ 0x5412;
    auto bit = [bits](int i) { return ((bits >> i) & 1) != 0; };
    for (int i = 0; i <= 5; i++) {
        grid.set(8, i, bit(i));
    }
    grid.set(8, 7, bit(6));
    grid.set(8, 8, bit(7));
    grid.set(7, 8, bit(8));
    for (int i = 9; i < 15; i++) {
        grid.set(14 - i, 8, bit(i));
    }
    for (int i = 0; i < 8; i++) {
        grid.set(grid.size - 1 - i, 8, bit(i));
    }
    for (int i = 8; i < 15; i++) {
        grid.set(8, grid.size - 15 + i, bit(i));
    }
    grid.set(8, grid.size - 8, true);
}

static int penalty(const Grid &grid) {
    int result = 0, darkCount = 0;
    const int size = grid.size;
    for (int direction = 0; direction < 2; direction++) {
        for (int a = 0; a < size; a++) {
            int run = 0;
            bool previous = false;
            int window = 0;
            for (int b = 0; b < size; b++) {
                bool module = direction == 0 ? grid.get(b, a) : grid.get(a, b);
                run = (b > 0 && module == previous) ? run + 1 : 1;
                if (run == 5) {
                    result += 3;
                } else if (run > 5) {
                    result++;
                }
                previous = module;
                // Patterns that look like a finder.
                window = ((window << 1) | (module ? 1 : 0)) & 0x7FF;
                if (b >= 10 && (window == 0x5D0 || window == 0x05D)) {
                    result += 40;
                }
            }
        }
    }
    for (int y = 0; y < size; y++) {
        for (int x = 0; x < size; x++) {
            bool module = grid.get(x, y);
            darkCount += module;
            if (x + 1 < size && y + 1 < size && module == grid.get(x + 1, y) && module == grid.get(x, y + 1) && module == grid.get(x + 1, y + 1)) {
                result += 3;
            }
        }
    }
    result += std::abs(darkCount * 100 / (size * size) - 50) / 5 * 10;
    return result;
}

QImage modules(const QByteArray &input) {
    int version = 1;
    int capacity = 0;
    for (; version <= 40; version++) {
        capacity = rawModules(version) / 8 - ECC_PER_BLOCK[version] * BLOCKS[version];
        if (4 + (version < 10 ? 8 : 16) + input.size() * 8 <= capacity * 8) {
            break;
        }
    }
    if (version > 40 || input.size() > 65535) {
        return QImage();
    }

    QVector<bool> bits;
    auto append = [&bits](quint32 value, int length) {
        for (int i = length - 1; i >= 0; i--) {
            bits.append((value >> i) & 1);
        }
    };
    append(4, 4);
    append(input.size(), version < 10 ? 8 : 16);
    for (char c : input) {
        append(static_cast<quint8>(c), 8);
    }
    append(0, std::min<int>(4, capacity * 8 - bits.size()));
    append(0, (8 - bits.size() % 8) % 8);
    for (int pad = 0xEC; bits.size() < capacity * 8; pad ^= 0xEC ^ 0x11) {
        append(pad, 8);
    }
    QByteArray data(capacity, 0);
    for (int i = 0; i < bits.size(); i++) {
        data[i / 8] = static_cast<char>(data[i / 8] | (bits[i] << (7 - i % 8)));
    }

    // Split into blocks, add error correction and interleave.
    const int blocks = BLOCKS[version], ecc = ECC_PER_BLOCK[version];
    const int total = rawModules(version) / 8;
    const int shortBlocks = blocks - total % blocks;
    const int shortData = total / blocks - ecc;
    QVector<QByteArray> parts, checks;
    for (int i = 0, offset = 0; i < blocks; i++) {
        int length = shortData + (i < shortBlocks ? 0 : 1);
        parts.append(data.mid(offset, length));
        checks.append(remainder(parts.last(), ecc));
        offset += length;
    }
    QByteArray codewords;
    for (int i = 0; i <= shortData; i++) {
        for (const QByteArray &part : std::as_const(parts)) {
            if (i < part.size()) {
                codewords.append(part[i]);
            }
        }
    }
    for (int i = 0; i < ecc; i++) {
        for (const QByteArray &check : std::as_const(checks)) {
            codewords.append(check[i]);
        }
    }

    const int size = version * 4 + 17;
    Grid grid(size);
    for (int i = 0; i < size; i++) {
        grid.set(6, i, i % 2 == 0);
        grid.set(i, 6, i % 2 == 0);
    }
    for (QPoint centre : {QPoint(3, 3), QPoint(size - 4, 3), QPoint(3, size - 4)}) {
        for (int dy = -4; dy <= 4; dy++) {
            for (int dx = -4; dx <= 4; dx++) {
                int distance = std::max(std::abs(dx), std::abs(dy));
                grid.set(centre.x() + dx, centre.y() + dy, distance != 2 && distance != 4);
            }
        }
    }
    if (version > 1) {
        const int count = version / 7 + 2;
        const int step = version == 32 ? 26 : (version * 4 + count * 2 + 1) / (count * 2 - 2) * 2;
        QVector<int> positions(count);
        positions[0] = 6;
        for (int i = count - 1, p = size - 7; i >= 1; i--, p -= step) {
            positions[i] = p;
        }
        for (int i = 0; i < count; i++) {
            for (int j = 0; j < count; j++) {
                if ((i == 0 && j == 0) || (i == 0 && j == count - 1) || (i == count - 1 && j == 0)) {
                    continue;
                }
                for (int dy = -2; dy <= 2; dy++) {
                    for (int dx = -2; dx <= 2; dx++) {
                        grid.set(positions[i] + dx, positions[j] + dy, std::max(std::abs(dx), std::abs(dy)) != 1);
                    }
                }
            }
        }
    }
    drawFormat(grid, 0);
    if (version >= 7) {
        int rem = version;
        for (int i = 0; i < 12; i++) {
            rem = (rem << 1) ^ ((rem >> 11) * 0x1F25);
        }
        int value = (version << 12) | rem;
        for (int i = 0; i < 18; i++) {
            bool module = (value >> i) & 1;
            grid.set(size - 11 + i % 3, i / 3, module);
            grid.set(i / 3, size - 11 + i % 3, module);
        }
    }

    // Zigzag the code words into the free modules.
    int index = 0;
    for (int right = size - 1; right >= 1; right -= 2) {
        if (right == 6) {
            right = 5;
        }
        for (int vertical = 0; vertical < size; vertical++) {
            for (int j = 0; j < 2; j++) {
                int x = right - j;
                bool upward = ((right + 1) & 2) == 0;
                int y = upward ? size - 1 - vertical : vertical;
                if (!grid.fixed[y * size + x] && index < codewords.size() * 8) {
                    grid.dark[y * size + x] = (static_cast<quint8>(codewords[index / 8]) >> (7 - index % 8)) & 1;
                    index++;
                }
            }
        }
    }

    Grid best = grid;
    int bestPenalty = -1;
    for (int mask = 0; mask < 8; mask++) {
        Grid candidate = grid;
        for (int y = 0; y < size; y++) {
            for (int x = 0; x < size; x++) {
                if (candidate.fixed[y * size + x]) {
                    continue;
                }
                bool invert = false;
                switch (mask) {
                    case 0: invert = (x + y) % 2 == 0; break;
                    case 1: invert = y % 2 == 0; break;
                    case 2: invert = x % 3 == 0; break;
                    case 3: invert = (x + y) % 3 == 0; break;
                    case 4: invert = (x / 3 + y / 2) % 2 == 0; break;
                    case 5: invert = x * y % 2 + x * y % 3 == 0; break;
                    case 6: invert = (x * y % 2 + x * y % 3) % 2 == 0; break;
                    default: invert = ((x + y) % 2 + x * y % 3) % 2 == 0; break;
                }
                candidate.dark[y * size + x] ^= invert;
            }
        }
        drawFormat(candidate, mask);
        int score = penalty(candidate);
        if (bestPenalty < 0 || score < bestPenalty) {
            best = candidate;
            bestPenalty = score;
        }
    }

    QImage image(size, size, QImage::Format_RGB32);
    for (int y = 0; y < size; y++) {
        for (int x = 0; x < size; x++) {
            image.setPixel(x, y, best.get(x, y) ? qRgb(0, 0, 0) : qRgb(255, 255, 255));
        }
    }
    return image;
}

QImage image(const QByteArray &data, int scale) {
    QImage code = modules(data);
    if (code.isNull()) {
        return code;
    }
    QImage result((code.width() + 8) * scale, (code.height() + 8) * scale, QImage::Format_RGB32);
    result.fill(Qt::white);
    QPainter p(&result);
    p.drawImage(QRect(4 * scale, 4 * scale, code.width() * scale, code.height() * scale), code);
    return result;
}

}
