/*
   SPDX-FileCopyrightText: 2009 Thomas McGuire <mcguire@kde.org>
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: LGPL-2.0-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
*/

#pragma once

#include "basejob.h"

namespace KPOP
{
class KPOP_EXPORT ListJob : public BaseJob
{
    Q_OBJECT
public:
    explicit ListJob(Session *session);
    QMap<int, int> idList() const;
    void start() override;

private:
    void slotData(const QByteArray &data) override;

    QMap<int, int> mIdList;
};
}
