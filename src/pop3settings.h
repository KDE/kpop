/*
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: LGPL-2.0-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
*/

#pragma once

#include "kpop_export.h"
#include <QString>

class Pop3SettingsPrivate;

class KPOP_EXPORT Pop3Settings
{
public:
    enum AuthenticationMethod {
        Clear = 0,
        Login,
        Plain,
        CramMD5,
        DigestMD5,
        GSSAPI,
        NTLM,
        APOP,
        Anonymous,
        XOAuth2,
    };

    explicit Pop3Settings();

    [[nodiscard]] QString login() const;
    void setLogin(const QString &value);

    [[nodiscard]] QString host() const;
    void setHost(const QString &value);

    [[nodiscard]] uint port() const;
    void setPort(uint value);

    [[nodiscard]] AuthenticationMethod authenticationMethod() const;
    void setAuthenticationMethod(AuthenticationMethod value);

    [[nodiscard]] bool useSSL() const;
    void setUseSSL(bool value);

    [[nodiscard]] bool useTLS() const;
    void setUseTLS(bool value);

    [[nodiscard]] bool pipelining() const;
    void setPipelining(bool value);

    [[nodiscard]] bool useProxy() const;
    void setUseProxy(bool value);

private:
    Pop3SettingsPrivate *const d;
};
