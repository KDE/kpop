/*
   SPDX-FileCopyrightText: 2009 Thomas McGuire <mcguire@kde.org>
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: LGPL-2.0-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
*/

#pragma once

#include "basejob.h"
#include "pop3message.h"

namespace KPOP
{
class FetchJobPrivate;
class KPOP_EXPORT FetchJob : public BaseJob
{
    Q_OBJECT
    Q_DECLARE_PRIVATE(FetchJob)
public:
    explicit FetchJob(Session *session);
    void setFetchMessages(const QList<Pop3Message> &messages);
    void start() override;

Q_SIGNALS:
    void messageFinished(int id, std::shared_ptr<KMime::Message> message);

private:
    void slotMessageComplete();
};
}
