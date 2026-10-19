/*
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: LGPL-2.0-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
*/

#include "pop3settings.h"

class Pop3SettingsPrivate
{
    friend class Pop3Settings;

private:
    QString mLogin;
    QString mHost;
    uint mPort = 110;
    Pop3Settings::AuthenticationMethod mAuthenticationMethod = Pop3Settings::Clear;
    bool mUseSSL = false;
    bool mUseTLS = false;
    bool mPipelining = false;
    bool mUseProxy = false;
};

Pop3Settings::Pop3Settings()
    : d(new Pop3SettingsPrivate())
{
}

QString Pop3Settings::login() const
{
    return d->mLogin;
}

void Pop3Settings::setLogin(const QString &value)
{
    d->mLogin = value;
}

QString Pop3Settings::host() const
{
    return d->mHost;
}

void Pop3Settings::setHost(const QString &value)
{
    d->mHost = value;
}

uint Pop3Settings::port() const
{
    return d->mPort;
}

void Pop3Settings::setPort(const uint value)
{
    d->mPort = value;
}

Pop3Settings::AuthenticationMethod Pop3Settings::authenticationMethod() const
{
    return d->mAuthenticationMethod;
}

void Pop3Settings::setAuthenticationMethod(AuthenticationMethod value)
{
    d->mAuthenticationMethod = value;
}

bool Pop3Settings::useSSL() const
{
    return d->mUseSSL;
}

void Pop3Settings::setUseSSL(const bool value)
{
    d->mUseSSL = value;
}

bool Pop3Settings::useTLS() const
{
    return d->mUseTLS;
}

void Pop3Settings::setUseTLS(const bool value)
{
    d->mUseTLS = value;
}

bool Pop3Settings::pipelining() const
{
    return d->mPipelining;
}

void Pop3Settings::setPipelining(const bool value)
{
    d->mPipelining = value;
}

bool Pop3Settings::useProxy() const
{
    return d->mUseProxy;
}

void Pop3Settings::setUseProxy(const bool value)
{
    d->mUseProxy = value;
}
