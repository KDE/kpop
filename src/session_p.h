/*
   SPDX-FileCopyrightText: 2009 Thomas McGuire <mcguire@kde.org>
   SPDX-FileCopyrightText: 2026 Alan Thouvenin <ath@enioka.com>

   SPDX-License-Identifier: LGPL-2.0-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
*/

#pragma once

#include "pop3protocol_p.h"
#include "session.h"

namespace KPOP
{

class SessionPrivate : public QObject
{
    Q_OBJECT
    friend class Session;

public:
    explicit SessionPrivate(const Pop3Settings &settings, const QString &password);
    ~SessionPrivate() override;

    // Warning: this object lives in a different thread
    // Do not make direct method calls to it
    POP3Protocol *getProtocol() const;

    // Sets the current BaseJob that is using the session.
    void setCurrentJob(KJob *job);

private:
    void handleSslError(const QSslSocket *socket);

    std::unique_ptr<POP3Protocol> mProtocol;
    KJob *mCurrentJob = nullptr;
    std::unique_ptr<QThread> mThread;
    SessionUiProxy::Ptr uiProxy;
};
}
