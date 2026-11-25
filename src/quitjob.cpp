/*
   SPDX-FileCopyrightText: 2009 Thomas McGuire <mcguire@kde.org>
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: LGPL-2.0-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
*/

#include "quitjob.h"

#include "basejob_p.h"
#include "session_p.h"

using namespace KPOP;

QuitJob::QuitJob(Session *session)
    : BaseJob(std::make_unique<BaseJobPrivate>(this, session))
{
}

void QuitJob::start()
{
    d_ptr->mSession->closeSession();
    QMetaObject::invokeMethod(
        this,
        [this] {
            d_ptr->handleJobDone(Result::pass());
        },
        Qt::QueuedConnection);
}
