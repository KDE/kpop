/*
   SPDX-FileCopyrightText: 2009 Thomas McGuire <mcguire@kde.org>
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: LGPL-2.0-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
*/

#pragma once

#include "basejob.h"
#include "result_p.h"
#include <QCoreApplication>

namespace KPOP
{
class BaseJobPrivate : public QObject
{
    Q_OBJECT
    friend class BaseJob;

public:
    explicit BaseJobPrivate(BaseJob *q, Session *session);
    ~BaseJobPrivate() override;

    [[nodiscard]] SessionPrivate *sessionInternal() const;
    virtual void slotData(const QByteArray &data);
    virtual void handleJobDone(const Result &result);
    void startJob(const QString &path);

    static QByteArray cleanupListResponse(const QByteArray &response);
    static QString intListToString(const QList<int> &intList);

    BaseJob *const q_ptr;
    Session *const mSession;
};
}
