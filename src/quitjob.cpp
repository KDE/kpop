/*
   SPDX-FileCopyrightText: 2009 Thomas McGuire <mcguire@kde.org>
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: LGPL-2.0-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
*/

#include "quitjob.h"

using namespace KPOP;

QuitJob::QuitJob(Session *session)
    : BaseJob(session)
{
}

void QuitJob::start()
{
    mSession->closeSession();
    Q_EMIT jobDone(Result::pass());
}
