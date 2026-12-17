/*
   SPDX-FileCopyrightText: 2009 Thomas McGuire <mcguire@kde.org>
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: LGPL-2.0-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
*/

#include <QCoreApplication>
#include <QThread>

#include "basejob_p.h"
#include "kpop_debug.h"
#include "pop3protocol_p.h"
#include "session_p.h"

using namespace KPOP;

BaseJobPrivate::BaseJobPrivate(BaseJob *q, Session *session)
    : q_ptr(q)
    , mSession(session)
{
}

SessionPrivate *BaseJobPrivate::sessionInternal() const
{
    return mSession->d.get();
}

BaseJob::BaseJob(std::unique_ptr<BaseJobPrivate> d)
    : d_ptr(std::move(d))
{
    d_ptr->sessionInternal()->setCurrentJob(this);
}

BaseJobPrivate::~BaseJobPrivate() = default;

BaseJob::~BaseJob()
{
    // Don't do that here, the job might be destroyed after another one was started
    // and therefore overwrite the current job
    // mSession->setCurrentJob(nullptr);
}

Session *BaseJob::session() const
{
    return d_ptr->mSession;
}

void BaseJobPrivate::startJob(const QString &path)
{
    Q_ASSERT(QThread::currentThread() == qApp->thread());
    POP3Protocol *protocol = sessionInternal()->getProtocol();
    QObject::connect(protocol, &POP3Protocol::data, q_ptr, [this](const QByteArray &data) {
        slotData(data);
    });
    // Important: copy the arguments into the lambda, it'll crash if you capture by reference
    QMetaObject::invokeMethod(protocol, [this, path, protocol]() {
        Q_ASSERT(QThread::currentThread() != qApp->thread());
        const Result result = protocol->get(path, mSession->pipelining());
        QObject::disconnect(protocol, &POP3Protocol::data, q_ptr, nullptr);
        QMetaObject::invokeMethod(
            q_ptr,
            [this, result] {
                handleJobDone(result);
            },
            Qt::QueuedConnection);
    });
}

void BaseJobPrivate::handleJobDone(const Result &result)
{
    Q_ASSERT(QThread::currentThread() == qApp->thread());
    sessionInternal()->setCurrentJob(nullptr);
    if (!result.success) {
        q_ptr->setError(result.error != 0 ? result.error : KJob::UserDefinedError);
        q_ptr->setErrorText(result.errorString);
    }
    q_ptr->emitResult();
}

void BaseJobPrivate::slotData(const QByteArray &data)
{
    qCWarning(KPOP_LOG) << "Got unexpected job data:" << data.data();
}

QByteArray BaseJobPrivate::cleanupListResponse(const QByteArray &response)
{
    QByteArray ret = response.simplified(); // Workaround for Maillennium POP3/UNIBOX

    // Get rid of the null terminating character, if it exists
    const int retSize = ret.size();
    if (retSize > 0 && ret.at(retSize - 1) == 0) {
        ret.chop(1);
    }
    return ret;
}

QString BaseJobPrivate::intListToString(const QList<int> &intList)
{
    QString idList;
    for (const int id : intList) {
        idList += QString::number(id) + u',';
    }
    idList.chop(1);
    return idList;
}
