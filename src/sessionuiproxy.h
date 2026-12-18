/*
    SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

    SPDX-License-Identifier: LGPL-2.0-or-later
*/

#pragma once

#include "kpop_export.h"
#include <QSharedPointer>

class QSslSocket;

namespace KPOP
{
/*!
 * \class KPOP::SessionUiProxy
 * \inmodule KPOP
 * \inheaderfile KPOP/SessionUiProxy
 *
 * \brief Interface to display communication errors and wait for user feedback.
 */
class KPOP_EXPORT SessionUiProxy
{
public:
    /*!
     * \typealias KPOP::SessionUiProxy::Ptr
     */
    using Ptr = QSharedPointer<SessionUiProxy>;

    virtual ~SessionUiProxy() = default;
    /*!
     * Show an SSL error and ask the user whether it should be ignored or not.
     * The recommended KDE UI is the following:
     * \code
     * #include <KSslErrorUiData>
     * #include <KIO/SslUi>
     * class SessionUiProxy: public KPOP::SessionUiProxy {
     * public:
     *     bool ignoreSslError(const QSslSocket *socket) override
     *     {
     *         const KSslErrorUiData errorData(socket);
     *         if (KIO::SslUi::askIgnoreSslErrors(errorData)) {
     *             return true;
     *         } else {
     *             return false;
     *         }
     *     }
     * };
     * [...]
     * auto proxy = std::make_unique<UiProxy>();
     * DavSslUiProxy::setDefaultProxy(std::move(proxy));
     * \endcode
     *
     * \a socket is the socket in which encountered errors
     *
     * Returns \c true if the error can be ignored.
     */
    virtual bool ignoreSslError(const QSslSocket *socket) = 0;
};

}
