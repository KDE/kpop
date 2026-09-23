/*
   SPDX-FileCopyrightText: 2009 Thomas McGuire <mcguire@kde.org>
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: LGPL-2.0-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
*/

#pragma once

#include "result.h"
#include "session.h"

namespace KPOP
{
class BaseJobPrivate;
class KPOP_EXPORT BaseJob : public KJob
{
    Q_OBJECT
    Q_DECLARE_PRIVATE(BaseJob)
public:
    ~BaseJob() override;
    [[nodiscard]] Session *session() const;

Q_SIGNALS:
    // internal signal
    void jobDone(const Result &result);

protected:
    explicit BaseJob(BaseJobPrivate *d);

    BaseJobPrivate *const d_ptr;
};
}
