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

/*!
 * \class KPOP::DeleteJob
 * \inmodule KPOP
 * \inheaderfile KPOP/DeleteJob
 *
 * \brief Job to delete messages from a POP3 server.
 *
 * DeleteJob sends the DELE command for each specified message ID to mark
 * them for deletion on the POP3 server upon session termination.
 */
class KPOP_EXPORT DeleteJob : public BaseJob
{
    Q_OBJECT
    Q_DECLARE_PRIVATE(DeleteJob)
public:
    explicit DeleteJob(Session *session);

    /*!
     * Sets the list of message \a ids to be deleted on the server.
     */
    void setDeleteIds(const QList<int> &ids);

    void start() override;

    /*!
     * Returns the list of message IDs that were requested to be deleted.
     */
    [[nodiscard]] QList<int> deletedIds() const;
};
}
