/*
   SPDX-FileCopyrightText: 2009 Thomas McGuire <mcguire@kde.org>
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: LGPL-2.0-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
*/

#pragma once

#include "basejob.h"
#include "messageinfo.h"

#include <KMime/Message>

#include <memory>

namespace KPOP
{
class FetchJobPrivate;

/*!
 * \class KPOP::FetchJob
 * \inmodule KPOP
 * \inheaderfile KPOP/FetchJob
 *
 * \brief Job to download messages from a POP3 server.
 *
 * FetchJob retrieves the content of the specified POP3 messages. As each message
 * is downloaded, the \l messageFinished() signal is emitted with the parsed \l KMime::Message.
 */
class KPOP_EXPORT FetchJob : public BaseJob
{
    Q_OBJECT
    Q_DECLARE_PRIVATE(FetchJob)
public:
    explicit FetchJob(Session *session);

    /*!
     * Sets the list of \a messages to be fetched.
     */
    void setFetchMessages(const QList<MessageInfo> &messages);

    void start() override;

Q_SIGNALS:
    /*!
     * Emitted when a message with the given \a id has been downloaded and parsed into \a message.
     */
    void messageFinished(int id, std::shared_ptr<KMime::Message> message);

private:
    void slotMessageComplete();
};
}
