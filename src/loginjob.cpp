/*
   SPDX-FileCopyrightText: 2009 Thomas McGuire <mcguire@kde.org>
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: LGPL-2.0-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
*/

#include <KLocalizedString>
#include <QThread>

#include "kpop_debug.h"
#include "loginjob.h"

#include "basejob_p.h"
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

    QString mPassword;
};
}

using namespace KPOP;

LoginJob::LoginJob(Session *session)
    : BaseJob(new LoginJobPrivate(this, session))
{
}

void LoginJob::setPassword(const QString &password)
{
    Q_D(LoginJob);
    d->mPassword = password;
}

void LoginJob::start()
{
    Q_D(LoginJob);
    if (!POP3Protocol::initSASL()) {
        setError(KJob::UserDefinedError);
        setErrorText(i18n("Unable to initialize SASL, aborting mail check."));
        emitResult();
    }

    Q_ASSERT(QThread::currentThread() == qApp->thread());

    POP3Protocol *protocol = d->sessionInternal()->getProtocol();
    QMetaObject::invokeMethod(protocol, [d, protocol]() {
        Q_ASSERT(QThread::currentThread() != qApp->thread());
        const Result result = protocol->openConnection(d->mPassword);
        QMetaObject::invokeMethod(d, &BaseJobPrivate::handleJobDone, Qt::QueuedConnection, result);
    });
}
