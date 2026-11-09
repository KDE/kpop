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
class ListJobPrivate;
class KPOP_EXPORT ListJob : public BaseJob
{
    Q_OBJECT
    Q_DECLARE_PRIVATE(ListJob)
public:
    explicit ListJob(Session *session);
    [[nodiscard]] QList<Pop3Message> messageList() const;
    void start() override;
};
}
