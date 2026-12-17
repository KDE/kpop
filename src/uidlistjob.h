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
class UIDListJobPrivate;

/*!
 * \class KPOP::UIDListJob
 * \inmodule KPOP
 * \inheaderfile KPOP/UidListJob
 *
 * \brief Job to retrieve unique message identifiers (UIDLs) from a POP3 server.
 *
 * UIDListJob executes the UIDL command on the POP3 server and maps message IDs
 * to their unique identifier strings and vice versa.
 */
class KPOP_EXPORT UIDListJob : public BaseJob
{
    Q_OBJECT
    Q_DECLARE_PRIVATE(UIDListJob)
public:
    explicit UIDListJob(Session *session);

    /*!
     * Returns a map of message IDs to their unique identifier strings (UIDs).
     */
    QMap<int, QString> uidList() const;

    /*!
     * Returns a map of unique identifier strings (UIDs) to their message IDs.
     */
    QMap<QString, int> idList() const;

    void start() override;
};
}
