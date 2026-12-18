/*
 * SPDX-FileCopyrightText: 1999-2001 Alex Zepeda <zipzippy@sonic.net>
 * SPDX-FileCopyrightText: 2001-2002 Michael Haeckel <haeckel@kde.org>
 * SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-2-Clause
 *
 */

#pragma once

#include <KJob>

namespace KPOP
{
/*!
 * \enum KPOP::Error
 * \inmodule KPOP
 *
 * \brief Error codes returned by KJob::error() for POP3 jobs.
 *
 * \value ConnectionError The connection could not be established, timed out or was lost.
 * \value SslError The SSL/TLS handshake failed or STARTTLS was refused.
 * \value SaslError An error occurred in the SASL library.
 * \value LoginError The server rejected the credentials or the authentication method.
 * \value MailboxInUseError The mailbox is locked by another session (RFC 2449 \c{[IN-USE]}).
 * \value LoginDelayError The user logged in too recently (RFC 2449 \c{[LOGIN-DELAY]}).
 * \value TemporaryServerError The server reported a temporary failure (RFC 2449 \c{[SYS/TEMP]}).
 * \value ProtocolError The server answered with an error or an invalid response.
 * \value InternalError An internal error occurred in the library.
 */
enum Error {
    ConnectionError = KJob::UserDefinedError + 1,
    SslError,
    SaslError,
    LoginError,
    MailboxInUseError,
    LoginDelayError,
    TemporaryServerError,
    ProtocolError,
    InternalError,
};
}
