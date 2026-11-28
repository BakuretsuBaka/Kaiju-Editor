// This file is part of Kaiju Editor, a fork of Kame Editor.
// Kaiju Editor is free software under the GNU GPL v3 or later.

#include <QtGlobal>
#include <QProcess>
#include <QStandardPaths>

#include "credentials.h"

#ifdef Q_OS_MACOS
#include <Security/Security.h>
#endif
#ifdef Q_OS_WIN
#include <windows.h>
#include <wincred.h>
#endif

namespace Credentials {

#ifdef Q_OS_MACOS

static CFMutableDictionaryRef query() {
    CFMutableDictionaryRef q = CFDictionaryCreateMutable(nullptr, 0, &kCFTypeDictionaryKeyCallBacks, &kCFTypeDictionaryValueCallBacks);
    CFDictionarySetValue(q, kSecClass, kSecClassGenericPassword);
    CFDictionarySetValue(q, kSecAttrService, CFSTR("Kaiju Editor Themezer"));
    CFDictionarySetValue(q, kSecAttrAccount, CFSTR("token"));
    return q;
}

bool available() {
    return true;
}

QString load() {
    CFMutableDictionaryRef q = query();
    CFDictionarySetValue(q, kSecReturnData, kCFBooleanTrue);
    CFTypeRef result = nullptr;
    QString secret;
    if (SecItemCopyMatching(q, &result) == errSecSuccess && result != nullptr) {
        CFDataRef data = static_cast<CFDataRef>(result);
        secret = QString::fromUtf8(reinterpret_cast<const char*>(CFDataGetBytePtr(data)), CFDataGetLength(data));
        CFRelease(result);
    }
    CFRelease(q);
    return secret;
}

void remove() {
    CFMutableDictionaryRef q = query();
    SecItemDelete(q);
    CFRelease(q);
}

bool save(const QString &secret) {
    remove();
    QByteArray bytes = secret.toUtf8();
    CFMutableDictionaryRef q = query();
    CFDataRef data = CFDataCreate(nullptr, reinterpret_cast<const UInt8*>(bytes.constData()), bytes.size());
    CFDictionarySetValue(q, kSecValueData, data);
    bool ok = SecItemAdd(q, nullptr) == errSecSuccess;
    CFRelease(data);
    CFRelease(q);
    return ok;
}

#elif defined(Q_OS_WIN)

static const wchar_t *TARGET = L"Kaiju Editor Themezer";

bool available() {
    return true;
}

QString load() {
    PCREDENTIALW credential = nullptr;
    if (!CredReadW(TARGET, CRED_TYPE_GENERIC, 0, &credential)) {
        return QString();
    }
    QString secret = QString::fromUtf8(reinterpret_cast<const char*>(credential->CredentialBlob), credential->CredentialBlobSize);
    CredFree(credential);
    return secret;
}

bool save(const QString &secret) {
    QByteArray bytes = secret.toUtf8();
    CREDENTIALW credential = {};
    credential.Type = CRED_TYPE_GENERIC;
    credential.TargetName = const_cast<wchar_t*>(TARGET);
    credential.CredentialBlobSize = bytes.size();
    credential.CredentialBlob = reinterpret_cast<LPBYTE>(bytes.data());
    credential.Persist = CRED_PERSIST_LOCAL_MACHINE;
    return CredWriteW(&credential, 0);
}

void remove() {
    CredDeleteW(TARGET, CRED_TYPE_GENERIC, 0);
}

#else

// Linux: the Secret Service through secret-tool; the token travels over standard input.
static QString run(const QStringList &arguments, const QByteArray &input, bool *ok) {
    QProcess process;
    process.start("secret-tool", arguments);
    if (!input.isEmpty()) {
        process.write(input);
    }
    process.closeWriteChannel();
    bool finished = process.waitForFinished(10000);
    *ok = finished && process.exitCode() == 0;
    return QString::fromUtf8(process.readAllStandardOutput());
}

bool available() {
    return !QStandardPaths::findExecutable("secret-tool").isEmpty();
}

QString load() {
    bool ok = false;
    QString secret = run({"lookup", "application", "kaiju-editor"}, QByteArray(), &ok);
    return ok ? secret.trimmed() : QString();
}

bool save(const QString &secret) {
    bool ok = false;
    run({"store", "--label=Kaiju Editor Themezer", "application", "kaiju-editor"}, secret.toUtf8(), &ok);
    return ok;
}

void remove() {
    bool ok = false;
    run({"clear", "application", "kaiju-editor"}, QByteArray(), &ok);
}

#endif

}
