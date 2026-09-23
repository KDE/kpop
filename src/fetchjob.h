/*
   SPDX-FileCopyrightText: 2009 Thomas McGuire <mcguire@kde.org>
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: LGPL-2.0-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
*/

#pragma once

#include "basejob.h"

namespace KPOP
{
class FetchJobPrivate;
class KPOP_EXPORT FetchJob : public BaseJob
{
    Q_OBJECT
    Q_DECLARE_PRIVATE(FetchJob)
public:
    explicit FetchJob(Session *session);
    void setFetchIds(const QList<int> &ids, const QList<int> &sizes);
    void start() override;

Q_SIGNALS:
    void messageFinished(int id, std::shared_ptr<KMime::Message> message);

private:
    void slotMessageComplete();
};
}
