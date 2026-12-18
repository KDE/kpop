/*
   SPDX-FileCopyrightText: 2009 Thomas McGuire <mcguire@kde.org>
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: LGPL-2.0-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
*/

#include "deletejob.h"

#include "basejob_p.h"
#include "kpop_debug.h"

namespace KPOP
{
class DeleteJobPrivate : public BaseJobPrivate
{
public:
    DeleteJobPrivate(DeleteJob *q, Session *session)
        : BaseJobPrivate(q, session)
    {
    }

    QList<int> mIdsToDelete;
};
}

using namespace KPOP;

DeleteJob::DeleteJob(Session *session)
    : BaseJob(std::make_unique<DeleteJobPrivate>(this, session))
{
}

void DeleteJob::setDeleteIds(const QList<int> &ids)
{
    Q_D(DeleteJob);
    d->mIdsToDelete = ids;
}

void DeleteJob::start()
{
    Q_D(DeleteJob);

    qCDebug(KPOP_LOG) << "================= DeleteJob::start. =============================";
    d->startJob(QLatin1StringView("/remove/") + BaseJobPrivate::intListToString(d->mIdsToDelete));
}

QList<int> DeleteJob::deletedIds() const
{
    Q_D(const DeleteJob);

    // FIXME : The protocol class doesn't tell us which of the IDs were actually deleted, we
    //         just assume all of them here
    return d->mIdsToDelete;
}
