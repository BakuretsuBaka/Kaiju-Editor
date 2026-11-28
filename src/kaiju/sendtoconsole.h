// This file is part of Kaiju Editor, a fork of Kame Editor.
// Kaiju Editor is free software under the GNU GPL v3 or later.

#ifndef SENDTOCONSOLE_H
#define SENDTOCONSOLE_H

#include <QDialog>
#include <QLineEdit>
#include <QLabel>
#include <QPushButton>
#include <QTcpSocket>
#include <QTemporaryDir>
#include <QTimer>

class KameWidget;

// Sends the theme to CHMM2 on a console on the same network (TCP port 5000).
class SendToConsole : public QDialog {
    Q_OBJECT
    public:
        explicit SendToConsole(KameWidget *window);
        // Rewrites a theme archive so everything sits in one folder, as CHMM2 expects.
        static QByteArray repackage(const QString &archive, const QString &folder);

    private:
        void start();
        void built(bool success);
        void readReply();
        void fail(const QString &message);

        KameWidget *_window;
        QLineEdit *_address;
        QLabel *_status;
        QPushButton *_send;
        QTcpSocket _socket;
        QTimer _timeout;
        QTemporaryDir _temp;
        QByteArray _data;
        QByteArray _reply;
        bool _sent;
};

#endif // SENDTOCONSOLE_H
