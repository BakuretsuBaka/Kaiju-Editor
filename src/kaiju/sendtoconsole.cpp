// This file is part of Kaiju Editor, a fork of Kame Editor.
// Kaiju Editor is free software under the GNU GPL v3 or later.

#include <QtWidgets>
#include <QHostAddress>

#include "sendtoconsole.h"
#include "../kamewidget.h"
#include "../sourcefile.h"
#include "../miniz.h"

QByteArray SendToConsole::repackage(const QString &archive, const QString &folder) {
    QFile file(archive);
    if (!file.open(QIODevice::ReadOnly)) {
        return QByteArray();
    }
    QByteArray input = file.readAll();
    mz_zip_archive in = {};
    mz_zip_archive out = {};
    if (!mz_zip_reader_init_mem(&in, input.constData(), input.size(), 0)) {
        return QByteArray();
    }
    mz_zip_writer_init_heap(&out, 0, 0);
    bool ok = true;
    for (mz_uint i = 0; ok && i < mz_zip_reader_get_num_files(&in); i++) {
        mz_zip_archive_file_stat stat;
        size_t size = 0;
        void *data = nullptr;
        ok = mz_zip_reader_file_stat(&in, i, &stat);
        if (ok && !mz_zip_reader_is_file_a_directory(&in, i)) {
            data = mz_zip_reader_extract_to_heap(&in, i, &size, 0);
            QByteArray name = (folder + "/" + QFileInfo(QString::fromUtf8(stat.m_filename)).fileName()).toUtf8();
            ok = data != nullptr && mz_zip_writer_add_mem(&out, name.constData(), data, size, MZ_DEFAULT_COMPRESSION);
        }
        mz_free(data);
    }
    void *buffer = nullptr;
    size_t length = 0;
    QByteArray result;
    if (ok && mz_zip_writer_finalize_heap_archive(&out, &buffer, &length)) {
        result = QByteArray(static_cast<const char*>(buffer), length);
    }
    mz_free(buffer);
    mz_zip_writer_end(&out);
    mz_zip_reader_end(&in);
    return result;
}

SendToConsole::SendToConsole(KameWidget *window) : QDialog(window), _window(window), _sent(false) {
    setWindowTitle(tr("Send to 3DS"));
    setMinimumWidth(420);
    QLabel *hint = new QLabel(tr("On the 3DS, start CHMM2's theme receiver, then enter the console's IP address. "
                                 "The theme is built (and saved) with kame-tools first."));
    hint->setWordWrap(true);
    _address = new QLineEdit(QSettings().value("send/address").toString());
    _address->setPlaceholderText("192.168.1.23");
    _status = new QLabel();
    _status->setWordWrap(true);
    QDialogButtonBox *buttons = new QDialogButtonBox(QDialogButtonBox::Close);
    _send = buttons->addButton(tr("Send"), QDialogButtonBox::ActionRole);
    _send->setDefault(true);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    connect(_send, &QPushButton::clicked, this, &SendToConsole::start);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(hint);
    layout->addWidget(_address);
    layout->addWidget(_status);
    layout->addWidget(buttons);

    _timeout.setSingleShot(true);
    connect(&_timeout, &QTimer::timeout, this, [this]() { fail(tr("The console did not answer in time.")); });
    connect(&_socket, &QTcpSocket::readyRead, this, &SendToConsole::readReply);
    connect(&_socket, &QTcpSocket::errorOccurred, this, [this]() {
        if (!_sent) {
            fail(_socket.errorString());
        }
    });
    connect(&_socket, &QTcpSocket::bytesWritten, this, [this]() { _timeout.start(15000); });
    connect(window->consolewidget()->consoleMenu(), &ConsoleMenu::archiveBuilt, this, &SendToConsole::built);
}

void SendToConsole::start() {
    if (QHostAddress(_address->text().trimmed()).isNull()) {
        _status->setText(tr("Enter an IP address such as 192.168.1.23."));
        return;
    }
    QSettings().setValue("send/address", _address->text().trimmed());
    _send->setEnabled(false);
    _sent = false;
    _status->setText(tr("Building theme..."));
    if (!_window->consolewidget()->consoleMenu()->buildArchive(_temp.filePath("theme.zip"))) {
        fail(tr("The theme could not be built. Check that kame-tools is installed."));
    }
}

void SendToConsole::built(bool success) {
    QString name = SourceFile::shorttitle[2].isEmpty() ? SourceFile::shorttitle[0] : SourceFile::shorttitle[2];
    name.replace(QRegularExpression("[^A-Za-z0-9 _-]+"), "_");
    if (name.trimmed().isEmpty()) {
        name = "KaijuTheme";
    }
    _data = success ? repackage(_temp.filePath("theme.zip"), name.trimmed()) : QByteArray();
    if (_data.isEmpty()) {
        fail(tr("The theme could not be built."));
        return;
    }
    _reply.clear();
    _status->setText(tr("Connecting..."));
    _socket.abort();
    _socket.connectToHost(_address->text().trimmed(), 5000);
    _timeout.start(10000);
}

// Protocol: the console greets with "YATA SENDER", receives the ZIP and answers "YATA TERM".
void SendToConsole::readReply() {
    _reply += _socket.readAll();
    if (!_sent) {
        if (_reply.size() < 11) {
            return;
        }
        if (!_reply.startsWith("YATA SENDER")) {
            fail(tr("Unexpected answer from the console."));
            return;
        }
        _reply.remove(0, 11);
        _sent = true;
        _status->setText(tr("Sending %1 KB...").arg(_data.size() / 1024));
        _socket.write(_data);
        _timeout.start(15000);
    }
    if (_reply.size() >= 9) {
        if (_reply.startsWith("YATA TERM")) {
            _timeout.stop();
            _socket.disconnectFromHost();
            _status->setText(tr("Theme sent."));
            _send->setEnabled(true);
        } else {
            fail(tr("Unexpected answer from the console."));
        }
    }
}

void SendToConsole::fail(const QString &message) {
    _timeout.stop();
    _sent = true;
    _socket.abort();
    _status->setText(tr("Sending failed: %1").arg(message));
    _send->setEnabled(true);
}
