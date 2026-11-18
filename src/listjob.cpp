/*
   SPDX-FileCopyrightText: 2009 Thomas McGuire <mcguire@kde.org>
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: LGPL-2.0-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
*/

#include "listjob.h"

#include "basejob_p.h"
#include "kpop_debug.h"
#include "messageinfo.h"

namespace KPOP
{
class ListJobPrivate : public BaseJobPrivate
{
public:
    explicit ListJobPrivate(ListJob *q, Session *session)
        : BaseJobPrivate(q, session)
    {
    }

    void slotData(const QByteArray &data) override
    {
        Q_ASSERT(!data.isEmpty());

        const QByteArray cleanData = BaseJobPrivate::cleanupListResponse(data);
        const int space = cleanData.indexOf(' ');

        if (space > 0) {
            QByteArray lengthString = cleanData.mid(space + 1);
            const int spaceInLengthPos = lengthString.indexOf(' ');
            if (spaceInLengthPos != -1) {
                lengthString.truncate(spaceInLengthPos);
            }
            const int length = lengthString.toInt();

            QByteArray idString = cleanData.left(space);

            bool idIsNumber;
            const int id = QString::fromLatin1(idString).toInt(&idIsNumber);
            if (idIsNumber) {
                mMessageList.append(MessageInfo(id, length));
            } else {
                qCWarning(KPOP_LOG) << "Got non-integer ID as part of the LIST response, ignoring" << idString.data();
            }
        } else {
            qCWarning(KPOP_LOG) << "Got invalid LIST response:" << data.data();
        }
    }

    QList<MessageInfo> mMessageList;
};
}

using namespace KPOP;

ListJob::ListJob(Session *session)
    : BaseJob(std::make_unique<ListJobPrivate>(this, session))
{
}

void ListJob::start()
{
    Q_D(ListJob);
    d->startJob(QStringLiteral("/index"));
}

QList<MessageInfo> ListJob::messageList() const
{
    Q_D(const ListJob);

    return d->mMessageList;
}
