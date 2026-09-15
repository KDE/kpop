/*
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: LGPL-2.0-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
*/

#include "pop3settings.h"

QString Pop3Settings::login() const
{
    return mLogin;
}

void Pop3Settings::setLogin(const QString &value)
{
    mLogin = value;
}

QString Pop3Settings::host() const
{
    return mHost;
}

void Pop3Settings::setHost(const QString &value)
{
    mHost = value;
}

uint Pop3Settings::port() const
{
    return mPort;
}

void Pop3Settings::setPort(const uint value)
{
    mPort = value;
}

int Pop3Settings::authenticationMethod() const
{
    return mAuthenticationMethod;
}

void Pop3Settings::setAuthenticationMethod(int value)
{
    mAuthenticationMethod = value;
}

bool Pop3Settings::useSSL() const
{
    return mUseSSL;
}

void Pop3Settings::setUseSSL(const bool value)
{
    mUseSSL = value;
}

bool Pop3Settings::useTLS() const
{
    return mUseTLS;
}

void Pop3Settings::setUseTLS(const bool value)
{
    mUseTLS = value;
}

bool Pop3Settings::pipelining() const
{
    return mPipelining;
}

void Pop3Settings::setPipelining(const bool value)
{
    mPipelining = value;
}

bool Pop3Settings::useProxy() const
{
    return mUseProxy;
}

void Pop3Settings::setUseProxy(const bool value)
{
    mUseProxy = value;
}
