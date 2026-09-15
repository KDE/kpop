/*
   SPDX-FileCopyrightText: 2009 Thomas McGuire <mcguire@kde.org>
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: LGPL-2.0-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
*/

#pragma once

#include "session.h"

namespace KPOP
{
class KPOP_EXPORT BaseJob : public KJob
{
    Q_OBJECT
public:
    explicit BaseJob(Session *session);
    ~BaseJob() override;

Q_SIGNALS:
    // internal signal
    void jobDone(const Result &result);

protected:
    virtual void slotData(const QByteArray &data);
    virtual void handleJobDone(const Result &result);
    void startJob(const QString &path);

    static QByteArray cleanupListResponse(const QByteArray &response);
    static QString intListToString(const QList<int> &intList);

    Session *const mSession;
};
}
