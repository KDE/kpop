/*
   SPDX-FileCopyrightText: 2009 Thomas McGuire <mcguire@kde.org>
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: LGPL-2.0-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
*/

#include "uidlistjob.h"

#include "basejob_p.h"
#include "kpop_debug.h"

namespace KPOP
{
class UIDListJobPrivate : public BaseJobPrivate
{
public:
    explicit UIDListJobPrivate(UIDListJob *q, Session *session)
        : BaseJobPrivate(q, session)
    {
    }

    void slotData(const QByteArray &data) override
    {
        Q_ASSERT(!data.isEmpty());

        QByteArray cleanData = BaseJobPrivate::cleanupListResponse(data);
        const int space = cleanData.indexOf(' ');

        if (space <= 0) {
            qCWarning(KPOP_LOG) << "Invalid response to the UIDL command:" << data.data();
            qCWarning(KPOP_LOG) << "Ignoring this entry.";
        } else {
            const QByteArray idString = cleanData.left(space);
            const QByteArray uidString = cleanData.mid(space + 1);
            bool idIsNumber;
            const int id = QString::fromLatin1(idString).toInt(&idIsNumber);
            if (idIsNumber) {
                const QString uidQString = QString::fromLatin1(uidString);
                if (!uidQString.isEmpty()) {
                    mUidList.insert(id, uidQString);
                    mIdList.insert(uidQString, id);
                } else {
                    qCWarning(KPOP_LOG) << "Got invalid/empty UID from the UIDL command:" << uidString.data();
                    qCWarning(KPOP_LOG) << "The whole response was:" << data.data();
                }
            } else {
                qCWarning(KPOP_LOG) << "Got invalid ID from the UIDL command:" << idString.data();
                qCWarning(KPOP_LOG) << "The whole response was:" << data.data();
            }
        }
    }

    QMap<int, QString> mUidList;
    QMap<QString, int> mIdList;
};
}

using namespace KPOP;

UIDListJob::UIDListJob(Session *session)
    : BaseJob(std::make_unique<UIDListJobPrivate>(this, session))
{
}

void UIDListJob::start()
{
    Q_D(UIDListJob);
    d->startJob(QStringLiteral("/uidl"));
}

QMap<int, QString> UIDListJob::uidList() const
{
    Q_D(const UIDListJob);

    return d->mUidList;
}

QMap<QString, int> UIDListJob::idList() const
{
    Q_D(const UIDListJob);

    return d->mIdList;
}
