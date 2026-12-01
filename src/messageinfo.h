/*
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: LGPL-2.0-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
*/

#pragma once
#include <QSharedDataPointer>

#include "kpop_export.h"

namespace KPOP
{
class MessageInfoPrivate;

/*!
 * \class KPOP::MessageInfo
 * \inmodule KPOP
 * \inheaderfile KPOP/MessageInfo
 *
 * \brief Represents metadata for a message on a POP3 server.
 *
 * MessageInfo encapsulates a message's server-assigned sequential ID and its size in bytes.
 */
class KPOP_EXPORT MessageInfo
{
public:
    /*!
     * Constructs a default MessageInfo with ID 0 and size 0.
     */
    explicit MessageInfo();

    /*!
     * Constructs a MessageInfo with the given \a id and \a size in bytes.
     */
    explicit MessageInfo(int id, int size);

    /*!
     * Destroys the MessageInfo.
     */
    ~MessageInfo();

    /*!
     * Copy constructor
     */
    MessageInfo(const MessageInfo &other);

    /*!
     * Copy assignment operator from \a other
     */
    MessageInfo &operator=(const MessageInfo &other);

    /*!
     * Move constructor
     */
    MessageInfo(MessageInfo &&other) noexcept;

    /*!
     * Move assignment operator from \a other
     */
    MessageInfo &operator=(MessageInfo &&other) noexcept;

    /*!
     * Returns \c true if this message has the same ID and size as \a other.
     */
    bool operator==(const MessageInfo &other) const;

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
    QSharedDataPointer<MessageInfoPrivate> d;
};
}
