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

    QString mLogin;
    QString mPassword;
    QString mHost;
    uint mPort = 110;
    LoginJob::AuthenticationMethod mAuthenticationMethod = LoginJob::Clear;
    bool mUseSSL = false;
    bool mUseTLS = false;
    bool mUseProxy = false;
};
}

using namespace KPOP;

LoginJob::LoginJob(Session *session)
    : BaseJob(std::make_unique<LoginJobPrivate>(this, session))
{
}

void LoginJob::setLogin(const QString &value)
{
    Q_D(LoginJob);
    d->mLogin = value;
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

void LoginJob::setPort(const uint value)
{
    Q_D(LoginJob);
    d->mPort = value;
}

void LoginJob::setAuthenticationMethod(const AuthenticationMethod value)
{
    Q_D(LoginJob);
    d->mAuthenticationMethod = value;
}

void LoginJob::setUseSSL(const bool value)
{
    Q_D(LoginJob);
    d->mUseSSL = value;
}

void LoginJob::setUseTLS(const bool value)
{
    Q_D(LoginJob);
    d->mUseTLS = value;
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
            protocol->openConnection(d->mLogin, d->mPassword, d->mHost, d->mPort, d->mAuthenticationMethod, d->mUseSSL, d->mUseTLS, d->mUseProxy);
        QMetaObject::invokeMethod(
            this,
            [d, result] {
                d->handleJobDone(result);
            },
            Qt::QueuedConnection);
    });
}
