/*
   SPDX-FileCopyrightText: 2009 Thomas McGuire <mcguire@kde.org>
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: LGPL-2.0-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
*/

#pragma once

#include "session.h"

#include <memory>

class KJob;
class POP3Protocol;
class QSslSocket;
class QThread;

namespace KPOP
{

class SessionPrivate
{
    friend class Session;

    Q_DECLARE_PUBLIC(Session)
public:
    explicit SessionPrivate(const QString &hostName, quint16 port, Session *q);
    ~SessionPrivate();

    // Warning: this object lives in a different thread
    // Do not make direct method calls to it
    POP3Protocol *getProtocol() const;

    // Sets the current BaseJob that is using the session.
    void setCurrentJob(KJob *job);

    Session *const q_ptr;

private:
    void handleSslError(const QSslSocket *socket);

    const QString mHost;
    const quint16 mPort;
    bool mPipelining = false;
    std::unique_ptr<POP3Protocol> mProtocol;
    KJob *mCurrentJob = nullptr;
    std::unique_ptr<QThread> mThread;
    SessionUiProxy::Ptr uiProxy;
};
}
