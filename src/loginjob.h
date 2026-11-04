/*
   SPDX-FileCopyrightText: 2009 Thomas McGuire <mcguire@kde.org>
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: LGPL-2.0-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
*/

#pragma once

#include "basejob.h"

namespace KPOP
{
class LoginJobPrivate;
class KPOP_EXPORT LoginJob : public BaseJob
{
    Q_OBJECT
    Q_DECLARE_PRIVATE(LoginJob)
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

    explicit LoginJob(Session *session);

    void setLogin(const QString &value);
    void setPassword(const QString &password);
    void setHost(const QString &value);
    void setPort(uint value);
    void setAuthenticationMethod(AuthenticationMethod value);
    void setUseSSL(bool value);
    void setUseTLS(bool value);
    void setUseProxy(bool value);

    void start() override;
};
}
