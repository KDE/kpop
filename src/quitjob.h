/*
   SPDX-FileCopyrightText: 2009 Thomas McGuire <mcguire@kde.org>
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: LGPL-2.0-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
*/

#pragma once

#include "basejob.h"

namespace KPOP
{
/*!
 * \class KPOP::QuitJob
 * \inmodule KPOP
 * \inheaderfile KPOP/QuitJob
 *
 * \brief Job to terminate a POP3 session.
 *
 * QuitJob sends the QUIT command to the POP3 server, committing any pending
 * deletions and closing the connection cleanly.
 */
class KPOP_EXPORT QuitJob : public BaseJob
{
    Q_OBJECT
public:
    explicit QuitJob(Session *session);
    void start() override;
};
}
