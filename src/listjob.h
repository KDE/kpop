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

/*!
 * \class KPOP::ListJob
 * \inmodule KPOP
 * \inheaderfile KPOP/ListJob
 *
 * \brief Job to retrieve the list of messages and their sizes from a POP3 server.
 *
 * ListJob executes the LIST command on the POP3 server and returns a list of \l Pop3Message
 * objects containing message IDs and their corresponding sizes in bytes.
 */
class KPOP_EXPORT ListJob : public BaseJob
{
    Q_OBJECT
    Q_DECLARE_PRIVATE(ListJob)
public:
    explicit ListJob(Session *session);

    /*!
     * Returns the list of messages retrieved from the POP3 server.
     */
    [[nodiscard]] QList<Pop3Message> messageList() const;

    void start() override;
};
}
