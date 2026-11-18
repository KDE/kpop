/*
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: LGPL-2.0-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
*/

#pragma once
#include "kpop_export.h"

namespace KPOP
{
class Pop3MessagePrivate;

/*!
 * \class KPOP::Pop3Message
 * \inmodule KPOP
 * \inheaderfile KPOP/Pop3Message
 *
 * \brief Represents metadata for a message on a POP3 server.
 *
 * Pop3Message encapsulates a message's server-assigned sequential ID and its size in bytes.
 */
class KPOP_EXPORT Pop3Message
{
public:
    /*!
     * Constructs a default Pop3Message with ID 0 and size 0.
     */
    explicit Pop3Message();

    /*!
     * Constructs a Pop3Message with the given \a id and \a size in bytes.
     */
    explicit Pop3Message(int id, int size);

    /*!
     * Destroys the Pop3Message.
     */
    ~Pop3Message();

    /*!
     * Returns \c true if this message has the same ID and size as \a other.
     */
    bool operator==(const Pop3Message &other) const;

    /*!
     * Returns the message ID on the POP3 server.
     */
    [[nodiscard]] int id() const;

    /*!
     * Returns the message size in bytes.
     */
    [[nodiscard]] int size() const;

    /*!
     * Returns whether the id of the message is valid, i.e. "at least 1"
     */
    [[nodiscard]] bool isValid() const;

private:
    Pop3MessagePrivate *d;
};
}
