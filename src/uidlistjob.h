/*
   SPDX-FileCopyrightText: 2009 Thomas McGuire <mcguire@kde.org>
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: LGPL-2.0-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
*/

#pragma once

#include "basejob.h"

#include <QMap>
#include <QString>

namespace KPOP
{
class UidListJobPrivate;

/*!
 * \class KPOP::UidListJob
 * \inmodule KPOP
 * \inheaderfile KPOP/UidListJob
 *
 * \brief Job to retrieve unique message identifiers (UIDLs) from a POP3 server.
 *
 * UidListJob executes the UIDL command on the POP3 server and maps message IDs
 * to their unique identifier strings and vice versa.
 *
 * Unlike message IDs, UIDs stay the same across sessions and can be used to
 * remember which messages were already downloaded.
 *
 * \sa MessageInfo::id()
 */
class KPOP_EXPORT UidListJob : public BaseJob
{
    Q_OBJECT
    Q_DECLARE_PRIVATE(UidListJob)
public:
    explicit UidListJob(Session *session);

    /*!
     * Returns the unique identifier (UID) of each message, keyed by message ID.
     */
    [[nodiscard]] QMap<int, QString> uidById() const;

    /*!
     * Returns the message ID of each message, keyed by unique identifier (UID).
     */
    [[nodiscard]] QMap<QString, int> idByUid() const;

    void start() override;
};
}
