/*
   SPDX-FileCopyrightText: 2009 Thomas McGuire <mcguire@kde.org>
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: LGPL-2.0-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
*/

#pragma once

#include "basejob.h"

namespace KPOP
{
class LoginJobPrivate;
class KPOP_EXPORT LoginJob : public BaseJob
{
    Q_OBJECT
    Q_DECLARE_PRIVATE(LoginJob)
public:
    explicit LoginJob(Session *session);
    void setPassword(const QString &password);
    void start() override;
};
}
