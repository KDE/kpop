/*
   SPDX-FileCopyrightText: 2009 Thomas McGuire <mcguire@kde.org>
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: LGPL-2.0-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
*/

#pragma once

#include "kpop_export.h"
#include "sessionuiproxy.h"

#include <QObject>

#include <memory>

namespace KPOP
{
class SessionPrivate;
class BaseJob;
class BaseJobPrivate;

/*!
 * \class KPOP::Session
 * \inmodule KPOP
 * \inheaderfile KPOP/Session
 *
 * \brief Represents an active POP3 session.
 *
 * Session manages the underlying connection and thread for communicating with a POP3 server.
 * Jobs such as \l LoginJob, \l ListJob, \l FetchJob, \l DeleteJob, \l UidListJob, and \l QuitJob
 * operate within a Session.
 */
class KPOP_EXPORT Session : public QObject
{
    Q_OBJECT
    friend class BaseJob;
    friend class BaseJobPrivate;

public:
    /*!
     */
    explicit Session(const QString &hostName, quint16 port, QObject *parent = nullptr);
    ~Session() override;

    /*!
     * Returns the host name used for this session
     */
    [[nodiscard]] QString hostName() const;

    /*!
     * Returns the port used for this session
     */
    [[nodiscard]] quint16 port() const;

    /*!
     * Returns \c true if POP3 command pipelining is enabled.
     */
    [[nodiscard]] bool pipelining() const;

    /*!
     * Enables or disables command pipelining according to \a value.
     */
    void setPipelining(bool value);

    /*!
     * Aborts the currently executing job if one is active.
     */
    void abortCurrentJob();

    /*!
     * Closes the active POP3 connection.
     */
    void closeSession();

    /*!
     * Sets the UI proxy used for handling user interaction such as SSL errors to \a proxy.
     */
    void setUiProxy(const SessionUiProxy::Ptr &proxy);

private:
    std::unique_ptr<SessionPrivate> d;
};
}
