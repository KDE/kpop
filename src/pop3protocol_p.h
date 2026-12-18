/*
 * SPDX-FileCopyrightText: 1999, 2000 Alex Zepeda <zipzippy@sonic.net>
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-2-Clause
 *
 */

#pragma once

#include "loginjob.h"
#include "result_p.h"

class QSslSocket;
#define MAX_PACKET_LEN 4096

class POP3Protocol : public QObject
{
    Q_OBJECT
public:
    POP3Protocol();
    ~POP3Protocol() override;

    static bool initSASL();

    /**
     * Attempt to initiate a POP3 connection via a TCP socket.
     */
    [[nodiscard]] Result openConnection(const QString &login,
                                        const QString &password,
                                        const QString &host,
                                        const uint &port,
                                        KPOP::LoginJob::AuthenticationMethod authenticationMethod,
                                        bool useSSL,
                                        bool useTLS,
                                        bool useProxy);

    /**
     *  Attempt to properly shut down the POP3 connection by sending
     *  "QUIT\r\n" before closing the socket.
     */
    void closeConnection();

    /**
     * Entry point for all features
     * TODO: this could be split up!
     */
    [[nodiscard]] Result get(const QString &command, const bool &pipelining);

    /**
     * Sets whether to continue or abort after a SSL error
     */
    void setContinueAfterSslError(bool b);

Q_SIGNALS:
    void sslError(const QSslSocket *socket);
    void data(const QByteArray &data);
    void messageComplete();

private:
    qint64 myRead(void *buffer, qint64 len);
    qint64 myReadLine(char *buffer, qint64 len);

    /**
     * This returns the size of a message as a long integer.
     * This is useful as an internal member, because the "other"
     * getSize command will emit a signal, which would be harder
     * to trap when doing something like listing a directory.
     */
    size_t realGetSize(unsigned int msg_num);

    /**
     *  Send a command to the server. Using this function, getResponse
     *  has to be called separately.
     */
    bool sendCommand(const QByteArray &cmd);

    enum Resp {
        Err,
        Ok,
        Cont,
        Invalid,
    };

    /**
     *  Send a command to the server, and wait for the  one-line-status
     *  reply via getResponse.  Similar rules apply.  If no buffer is
     *  specified, no data is passed back.
     */
    Resp command(const QByteArray &buf, char *r_buf = nullptr, unsigned int r_len = 0);

    /**
     *  All POP3 commands will generate a response.  Each response will
     *  either be prefixed with a "+OK " or a "-ERR ".  The getResponse
     *  function will wait until there's data to be read, and then read in
     *  the first line (the response), and copy the response sans +OK/-ERR
     *  into a buffer (up to len bytes) if one was passed to it.
     */
    Resp getResponse(char *buf, unsigned int len);

    /**
     * Authenticate via APOP
     */
    [[nodiscard]] Result loginAPOP(const char *challenge, const QString &login, const QString &password, const QString &host);

    bool saslInteract(void *in, const QByteArray &login, const QByteArray &password);

    /**
     * Authenticate via SASL
     */
    [[nodiscard]] Result
    loginSASL(const QString &login, const QString &password, const QString &host, KPOP::LoginJob::AuthenticationMethod authenticationMethod);
    /**
     * Authenticate via traditional USER/PASS
     */
    [[nodiscard]] Result loginPASS(const QString &login, const QString &password, const QString &host);

    [[nodiscard]] Result startSsl();

    // Maps the RFC 2449 response code of the last -ERR to a KPOP::Error, or \a fallback.
    [[nodiscard]] int errorFromResponseCode(int fallback) const;

    QSslSocket *const mSocket;
    bool m_try_apop = true;
    bool m_try_sasl = true;
    bool supports_apop = false;
    bool mConnected = false;
    bool mContinueAfterSslError = false;
    QString m_sError;
    QByteArray mResponseCode;
    char readBuffer[MAX_PACKET_LEN] = {};
    qint64 readBufferLen = 0;
};
