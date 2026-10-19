/*
   SPDX-FileCopyrightText: 2009 Thomas McGuire <mcguire@kde.org>
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: LGPL-2.0-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
*/

#include <KLocalizedString>
#include <MailTransport/Transport>
#include <QThread>

#include "kpop_debug.h"
#include "loginjob.h"

#include "basejob_p.h"
#include "pop3protocol_p.h"
#include "session_p.h"

using namespace KPOP;

LoginJob::LoginJob(Session *session)
    : BaseJob(new BaseJobPrivate(this, session))
{
}

void LoginJob::start()
{
    if (!POP3Protocol::initSASL()) {
        setError(KJob::UserDefinedError);
        setErrorText(i18n("Unable to initialize SASL, aborting mail check."));
        emitResult();
    }

    Q_ASSERT(QThread::currentThread() == qApp->thread());

    POP3Protocol *protocol = d_ptr->sessionInternal()->getProtocol();
    QMetaObject::invokeMethod(protocol, [this, protocol]() {
        Q_ASSERT(QThread::currentThread() != qApp->thread());
        const Result result = protocol->openConnection();
        QMetaObject::invokeMethod(d_ptr, &BaseJobPrivate::handleJobDone, Qt::QueuedConnection, result);
    });
}
