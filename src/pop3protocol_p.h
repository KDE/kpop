/*
 * SPDX-FileCopyrightText: 1999, 2000 Alex Zepeda <zipzippy@sonic.net>
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-2-Clause
 *
 */

#pragma once

#include "pop3settings.h"
#include "result_p.h"
#include <KJob>

class KSslErrorUiData;
class QSslSocket;
#define MAX_PACKET_LEN 4096

class Pop3Settings;

class POP3Protocol : public QObject
{
    Q_OBJECT
public:
    POP3Protocol(Pop3Settings settings);
    ~POP3Protocol() override;

    static bool initSASL();

    /**
     * Attempt to initiate a POP3 connection via a TCP socket.
     */
    [[nodiscard]] Result openConnection(const QString &password);

    /**
     *  Attempt to properly shut down the POP3 connection by sending
     *  "QUIT\r\n" before closing the socket.
     */
    void closeConnection();

    /**
     * Entry point for all features
     * TODO: this could be split up!
     */
    [[nodiscard]] Result get(const QString &command);

    /**
     * Sets whether to continue or abort after a SSL error
     */
    void setContinueAfterSslError(bool b);

Q_SIGNALS:
    void sslError(const QSslSocket *socket);
    void data(const QByteArray &data);
    void messageComplete();

private:
    qint64 myRead(void *data, qint64 len);
    qint64 myReadLine(char *data, qint64 len);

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
    [[nodiscard]] Result loginAPOP(const char *challenge, const QString &password);

    bool saslInteract(void *in, const QString &password);
    /**
     * Authenticate via SASL
     */
    [[nodiscard]] Result loginSASL(const QString &password);
    /**
     * Authenticate via traditional USER/PASS
     */
    [[nodiscard]] Result loginPASS(const QString &password);

    [[nodiscard]] Result startSsl();

    const Pop3Settings mSettings;
    QSslSocket *const mSocket;
    unsigned short int m_iPort;
    QString m_sServer, m_sUser;
    bool m_try_apop, m_try_sasl, supports_apop;
    bool mConnected = false;
    bool mContinueAfterSslError = false;
    QString m_sError;
    char readBuffer[MAX_PACKET_LEN];
    qint64 readBufferLen;
};
