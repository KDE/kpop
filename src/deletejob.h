/*
   SPDX-FileCopyrightText: 2009 Thomas McGuire <mcguire@kde.org>
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: LGPL-2.0-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
*/

#pragma once

#include "basejob.h"

namespace KPOP
{
class DeleteJobPrivate;
class KPOP_EXPORT DeleteJob : public BaseJob
{
    Q_OBJECT
    Q_DECLARE_PRIVATE(DeleteJob)
public:
    explicit DeleteJob(Session *session);
    void setDeleteIds(const QList<int> &ids);
    void start() override;
    QList<int> deletedIDs() const;
};
}
