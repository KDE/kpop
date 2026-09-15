/*
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: LGPL-2.0-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
*/

#pragma once

#include "kpop_export.h"
#include <QString>

class KPOP_EXPORT Pop3Settings
{
public:
    [[nodiscard]] QString login() const;
    void setLogin(const QString &value);

    [[nodiscard]] QString host() const;
    void setHost(const QString &value);

    [[nodiscard]] uint port() const;
    void setPort(uint value);

    [[nodiscard]] int authenticationMethod() const;
    void setAuthenticationMethod(int value);

    [[nodiscard]] bool useSSL() const;
    void setUseSSL(bool value);

    [[nodiscard]] bool useTLS() const;
    void setUseTLS(bool value);

    [[nodiscard]] bool pipelining() const;
    void setPipelining(bool value);

    [[nodiscard]] bool useProxy() const;
    void setUseProxy(bool value);

private:
    QString mLogin;
    QString mHost;
    uint mPort = 110;
    int mAuthenticationMethod = 0;
    bool mUseSSL = false;
    bool mUseTLS = false;
    bool mPipelining = false;
    bool mUseProxy = false;
};
