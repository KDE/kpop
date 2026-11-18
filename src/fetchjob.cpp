/*
   SPDX-FileCopyrightText: 2009 Thomas McGuire <mcguire@kde.org>
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: LGPL-2.0-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
*/

#include "fetchjob.h"

#include "basejob_p.h"
#include "kpop_debug.h"
#include "messageinfo.h"
#include "pop3protocol_p.h"
#include "session_p.h"

namespace KPOP
{
class FetchJobPrivate : public BaseJobPrivate
{
    Q_DECLARE_PUBLIC(FetchJob)
public:
    FetchJobPrivate(FetchJob *q, Session *session)
        : BaseJobPrivate(q, session)
    {
    }

    void slotData(const QByteArray &data) override
    {
        Q_Q(FetchJob);
        mCurrentMessage += data;
        mBytesDownloaded += data.size();
        mDataCounter++;
        if (mDataCounter % 5 == 0) {
            q->setProcessedAmount(KJob::Bytes, mBytesDownloaded);
        }
    }

    void handleJobDone(const Result &result) override
    {
        Q_Q(FetchJob);
        QObject::disconnect(sessionInternal()->getProtocol(), &POP3Protocol::messageComplete, q, &FetchJob::slotMessageComplete);
        BaseJobPrivate::handleJobDone(result);
    }

    QList<int> mIdsPendingDownload;
    QByteArray mCurrentMessage;
    int mBytesDownloaded = 0;
    int mTotalBytesToDownload = 0;
    uint mDataCounter = 0;
};
}

using namespace KPOP;

FetchJob::FetchJob(Session *session)
    : BaseJob(std::make_unique<FetchJobPrivate>(this, session))
{
}

void FetchJob::setFetchMessages(const QList<MessageInfo> &messages)
{
    Q_D(FetchJob);

    d->mIdsPendingDownload.clear();
    for (const auto &message : std::as_const(messages)) {
        d->mIdsPendingDownload.append(message.id());
        d->mTotalBytesToDownload += message.size();
    }
}

void FetchJob::start()
{
    Q_D(FetchJob);

    setTotalAmount(KJob::Bytes, d->mTotalBytesToDownload);
    connect(d->sessionInternal()->getProtocol(), &POP3Protocol::messageComplete, this, &FetchJob::slotMessageComplete);
    d->startJob(QLatin1StringView("/download/") + BaseJobPrivate::intListToString(d->mIdsPendingDownload));
}

void FetchJob::slotMessageComplete()
{
    Q_D(FetchJob);

    std::shared_ptr<KMime::Message> msg(new KMime::Message);
    msg->setContent(KMime::CRLFtoLF(d->mCurrentMessage));
    msg->parse();

    d->mCurrentMessage.clear();
    const int idOfCurrentMessage = d->mIdsPendingDownload.takeFirst();
    Q_EMIT messageFinished(idOfCurrentMessage, msg);
}
