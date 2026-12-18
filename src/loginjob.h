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

/*!
 * \class KPOP::LoginJob
 * \inmodule KPOP
 * \inheaderfile KPOP/LoginJob
 *
 * \brief Job to establish a connection and authenticate with a POP3 server.
 *
 * LoginJob configures connection parameters (host, port, SSL/TLS, proxy) and performs
 * authentication using the configured \l AuthenticationMethod.
 */
class KPOP_EXPORT LoginJob : public BaseJob
{
    Q_OBJECT
    Q_DECLARE_PRIVATE(LoginJob)
public:
    /*!
     * \enum KPOP::LoginJob::AuthenticationMethod
     *
     * Describes the authentication method used to log in to the POP3 server.
     *
     * \value Clear Plain text authentication using USER and PASS commands.
     * \value Login SASL LOGIN authentication mechanism.
     * \value Plain SASL PLAIN authentication mechanism.
     * \value CramMD5 SASL CRAM-MD5 authentication mechanism.
     * \value DigestMD5 SASL DIGEST-MD5 authentication mechanism.
     * \value GSSAPI SASL GSSAPI (Kerberos) authentication mechanism.
     * \value NTLM SASL NTLM authentication mechanism.
     * \value APOP APOP authentication mechanism.
     * \value Anonymous SASL ANONYMOUS authentication mechanism.
     * \value XOAuth2 OAuth 2.0 token authentication (XOAUTH2).
     */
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
    Q_ENUM(AuthenticationMethod)

    /*!
     * \enum KPOP::LoginJob::EncryptionMode
     *
     * Describes how the connection to the POP3 server is encrypted.
     *
     * \value Unencrypted No encryption.
     * \value TLS Implicit TLS from the start of the connection, usually on port 995.
     * \value STARTTLS Upgrade a plain connection to TLS with the STLS command.
     */
    enum EncryptionMode {
        Unencrypted = 0,
        TLS,
        STARTTLS,
    };
    Q_ENUM(EncryptionMode)

    explicit LoginJob(Session *session);

    /*!
     * Sets the user name to \a userName.
     */
    void setUserName(const QString &userName);

    /*!
     * Sets the user \a password.
     */
    void setPassword(const QString &password);

    /*!
     * Sets the POP3 server host name or IP address to \a value.
     */
    void setHost(const QString &value);

    /*!
     * Sets the POP3 server port number to \a value.
     */
    void setPort(quint16 value);

    /*!
     * Sets the authentication method to \a value.
     */
    void setAuthenticationMethod(AuthenticationMethod value);

    /*!
     * Sets the encryption \a mode of the connection. Defaults to Unencrypted.
     */
    void setEncryptionMode(EncryptionMode mode);

    /*!
     * Sets whether to use proxy settings to \a value.
     */
    void setUseProxy(bool value);

    void start() override;
};
}
