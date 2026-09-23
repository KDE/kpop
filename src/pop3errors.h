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
