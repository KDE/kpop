/*
   SPDX-FileCopyrightText: 2009 Thomas McGuire <mcguire@kde.org>
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: LGPL-2.0-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
*/

#include <KLocalizedString>
#include <QCoreApplication>
#include <QThread>

#include "loginjob.h"

#include "basejob_p.h"
#include "error.h"
#include "pop3protocol_p.h"
#include "session_p.h"

namespace KPOP
{
class LoginJobPrivate : public BaseJobPrivate
{
public:
    explicit LoginJobPrivate(LoginJob *q, Session *session)
        : BaseJobPrivate(q, session)
    {
    }

    QString mUserName;
    QString mPassword;
    QString mHost;
    quint16 mPort = 110;
    LoginJob::AuthenticationMethod mAuthenticationMethod = LoginJob::Clear;
    LoginJob::EncryptionMode mEncryptionMode = LoginJob::Unencrypted;
    bool mUseProxy = false;
};
}

using namespace KPOP;

LoginJob::LoginJob(Session *session)
    : BaseJob(std::make_unique<LoginJobPrivate>(this, session))
{
}

void LoginJob::setUserName(const QString &userName)
{
    Q_D(LoginJob);
    d->mUserName = userName;
}

void LoginJob::setPassword(const QString &password)
{
    Q_D(LoginJob);
    d->mPassword = password;
}

void LoginJob::setHost(const QString &value)
{
    Q_D(LoginJob);
    d->mHost = value;
}

void LoginJob::setPort(const quint16 value)
{
    Q_D(LoginJob);
    d->mPort = value;
}

void LoginJob::setAuthenticationMethod(const AuthenticationMethod value)
{
    Q_D(LoginJob);
    d->mAuthenticationMethod = value;
}

void LoginJob::setEncryptionMode(const EncryptionMode mode)
{
    Q_D(LoginJob);
    d->mEncryptionMode = mode;
}

void LoginJob::setUseProxy(const bool value)
{
    Q_D(LoginJob);
    d->mUseProxy = value;
}

void LoginJob::start()
{
    Q_D(LoginJob);
    if (!POP3Protocol::initSASL()) {
        setError(SaslError);
        setErrorText(i18n("Unable to initialize SASL, aborting mail check."));
        emitResult();
        return;
    }

    Q_ASSERT(QThread::currentThread() == qApp->thread());

    POP3Protocol *protocol = d->sessionInternal()->getProtocol();
    QMetaObject::invokeMethod(protocol, [this, d, protocol] {
        Q_ASSERT(QThread::currentThread() != qApp->thread());
        const Result result =
            protocol->openConnection(d->mUserName, d->mPassword, d->mHost, d->mPort, d->mAuthenticationMethod, d->mEncryptionMode, d->mUseProxy);
        QMetaObject::invokeMethod(
            this,
            [d, result] {
                d->handleJobDone(result);
            },
            Qt::QueuedConnection);
    });
}
