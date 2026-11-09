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
 * \enum KPOP::Pop3Errors
 * \inmodule KPOP
 * \inheaderfile KPOP/Pop3Errors
 *
 * \brief Error codes for POP3 operations.
 *
 * \value ERR_LOGIN_FAILED_TRY_FALLBACKS Login failed with the current authentication method; fallback mechanisms should be attempted.
 * \value ERR_SASL_FAILURE An error occurred during SASL authentication negotiation.
 * \value ERR_SSL_FAILURE An SSL/TLS handshake or certificate error occurred.
 * \value ERR_CANNOT_LOGIN Authentication failed and no further fallbacks are available.
 * \value ERR_USER_CANCELED The operation was canceled by the user.
 * \value ERR_INTERNAL An internal error occurred in the client library.
 * \value ERR_PROTOCOL A POP3 protocol violation or unexpected response was encountered.
 * \value ERR_DISCONNECTED The connection to the POP3 server was lost or closed unexpectedly.
 */
enum Pop3Errors {
    ERR_LOGIN_FAILED_TRY_FALLBACKS = KJob::UserDefinedError + 1,
    ERR_SASL_FAILURE,
    ERR_SSL_FAILURE,
    ERR_CANNOT_LOGIN,
    ERR_USER_CANCELED,
    ERR_INTERNAL,
    ERR_PROTOCOL,
    ERR_DISCONNECTED,
};
}
